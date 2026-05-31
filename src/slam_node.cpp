#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"
#include "sensor_msgs/msg/imu.hpp"
#include "sensor_msgs/msg/point_cloud2.hpp"
#include "sensor_msgs/msg/point_field.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "geometry_msgs/msg/transform_stamped.hpp"
#include "tf2_ros/transform_broadcaster.h"
#include "cv_bridge/cv_bridge.h"
#include <opencv2/opencv.hpp>
#include <Eigen/Dense>
#include <cstring>

#include "pseudo_rgbd_slam/slam_manager.h"
#include "pseudo_rgbd_slam/imu_fusion.h"

class SLAMNode : public rclcpp::Node {
 public:
  SLAMNode() : Node("slam_node") {
    // Load parameters
    this->declare_parameter("camera_fx", 616.0);
    this->declare_parameter("camera_fy", 616.0);
    this->declare_parameter("camera_cx", 320.0);
    this->declare_parameter("camera_cy", 240.0);
    this->declare_parameter("image_width", 640);
    this->declare_parameter("image_height", 480);
    this->declare_parameter("max_features", 1000);
    this->declare_parameter("use_imu", true);
    this->declare_parameter("publish_rate_hz", 30);
    this->declare_parameter("odom_frame", "odom");
    this->declare_parameter("camera_frame", "camera_link");

    auto fx = this->get_parameter("camera_fx").as_double();
    auto fy = this->get_parameter("camera_fy").as_double();
    auto cx = this->get_parameter("camera_cx").as_double();
    auto cy = this->get_parameter("camera_cy").as_double();
    auto width = this->get_parameter("image_width").as_int();
    auto height = this->get_parameter("image_height").as_int();
    auto max_features = this->get_parameter("max_features").as_int();
    use_imu_ = this->get_parameter("use_imu").as_bool();
    publish_rate_hz_ = this->get_parameter("publish_rate_hz").as_int();
    odom_frame_ = this->get_parameter("odom_frame").as_string();
    camera_frame_ = this->get_parameter("camera_frame").as_string();

    // Initialize SLAM manager
    pseudo_rgbd_slam::SLAMManager::Config slam_config;
    slam_config.fx = fx;
    slam_config.fy = fy;
    slam_config.cx = cx;
    slam_config.cy = cy;
    slam_config.image_width = width;
    slam_config.image_height = height;
    slam_config.max_features = max_features;
    slam_config.use_imu = use_imu_;

    slam_manager_ = std::make_unique<pseudo_rgbd_slam::SLAMManager>(slam_config);
    imu_fusion_ = std::make_unique<pseudo_rgbd_slam::IMUFusion>();

    // Subscriptions
    image_sub_ = this->create_subscription<sensor_msgs::msg::Image>(
        "/camera/image_raw", rclcpp::SensorDataQoS(),
        std::bind(&SLAMNode::ImageCallback, this, std::placeholders::_1));

    if (use_imu_) {
      imu_sub_ = this->create_subscription<sensor_msgs::msg::Imu>(
          "/imu/data", rclcpp::SensorDataQoS(),
          std::bind(&SLAMNode::IMUCallback, this, std::placeholders::_1));
    }

    // Publications
    odom_pub_ = this->create_publisher<nav_msgs::msg::Odometry>(
        "/odometry/filtered", rclcpp::QoS(10));

    map_pub_ = this->create_publisher<sensor_msgs::msg::PointCloud2>(
        "/slam/keyframe_map", rclcpp::QoS(10));

    // TF broadcaster
    tf_broadcaster_ = std::make_unique<tf2_ros::TransformBroadcaster>(this);

    // Publishing timer
    timer_ = this->create_wall_timer(
        std::chrono::milliseconds(1000 / publish_rate_hz_),
        std::bind(&SLAMNode::PublishOdometry, this));

    RCLCPP_INFO(this->get_logger(), "SLAM node initialized");
  }

 private:
  std::unique_ptr<pseudo_rgbd_slam::SLAMManager> slam_manager_;
  std::unique_ptr<pseudo_rgbd_slam::IMUFusion> imu_fusion_;

  rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr image_sub_;
  rclcpp::Subscription<sensor_msgs::msg::Imu>::SharedPtr imu_sub_;
  rclcpp::Publisher<nav_msgs::msg::Odometry>::SharedPtr odom_pub_;
  rclcpp::Publisher<sensor_msgs::msg::PointCloud2>::SharedPtr map_pub_;
  std::unique_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;
  rclcpp::TimerBase::SharedPtr timer_;

  bool use_imu_ = true;
  int publish_rate_hz_ = 30;
  std::string odom_frame_ = "odom";
  std::string camera_frame_ = "camera_link";

  void ImageCallback(const sensor_msgs::msg::Image::SharedPtr msg) {
    try {
      cv::Mat image = cv_bridge::toCvShare(msg, "mono8")->image;
      double timestamp = msg->header.stamp.sec +
                        msg->header.stamp.nanosec * 1e-9;

      // Debug: log image info
      static int frame_count = 0;
      frame_count++;
      if (frame_count % 30 == 0) {  // Log every 30 frames
        RCLCPP_INFO(this->get_logger(),
                   "Image received: %dx%d, dtype=%d, timestamp=%.3f",
                   image.cols, image.rows, image.type(), timestamp);
      }

      // Process frame
      auto state = slam_manager_->ProcessFrame(image, timestamp);
      const auto& curr_state = slam_manager_->GetCurrentState();

      // Log tracking status
      if (state == pseudo_rgbd_slam::SLAMManager::State::TRACKING) {
        RCLCPP_INFO(this->get_logger(),
                   "Tracking: %d features, quality: %.2f, keyframes: %d",
                   curr_state.num_tracked_features,
                   curr_state.tracking_quality,
                   curr_state.num_keyframes);
      } else if (state == pseudo_rgbd_slam::SLAMManager::State::INITIALIZING) {
        if (frame_count % 30 == 0) {
          RCLCPP_INFO(this->get_logger(),
                     "Tracking: NOT_INITIALIZED (waiting for first 2 frames)");
        }
      } else if (state == pseudo_rgbd_slam::SLAMManager::State::LOST) {
        if (frame_count % 30 == 0) {
          RCLCPP_WARN(this->get_logger(),
                     "Tracking LOST - features: %d (need >20)",
                     curr_state.num_tracked_features);
        }
      }
    } catch (const cv_bridge::Exception& e) {
      RCLCPP_ERROR(this->get_logger(), "cv_bridge exception: %s", e.what());
    }
  }

  void IMUCallback(const sensor_msgs::msg::Imu::SharedPtr msg) {
    Eigen::Vector3f gyro(msg->angular_velocity.x, msg->angular_velocity.y,
                        msg->angular_velocity.z);
    Eigen::Vector3f accel(msg->linear_acceleration.x, msg->linear_acceleration.y,
                         msg->linear_acceleration.z);
    double timestamp = msg->header.stamp.sec + msg->header.stamp.nanosec * 1e-9;

    slam_manager_->ProcessIMU(gyro, accel, timestamp);
    imu_fusion_->AddMeasurement({timestamp, gyro, accel});
  }

  void PublishOdometry() {
    const auto& state = slam_manager_->GetCurrentState();

    // Publish odometry
    auto odom_msg = std::make_shared<nav_msgs::msg::Odometry>();
    odom_msg->header.frame_id = odom_frame_;
    odom_msg->header.stamp = this->now();
    odom_msg->child_frame_id = camera_frame_;

    // Position
    odom_msg->pose.pose.position.x = state.position.x();
    odom_msg->pose.pose.position.y = state.position.y();
    odom_msg->pose.pose.position.z = state.position.z();

    // Orientation (no orientation estimation yet, so identity)
    odom_msg->pose.pose.orientation.w = 1.0;
    odom_msg->pose.pose.orientation.x = 0.0;
    odom_msg->pose.pose.orientation.y = 0.0;
    odom_msg->pose.pose.orientation.z = 0.0;

    // Velocity
    odom_msg->twist.twist.linear.x = state.velocity.x();
    odom_msg->twist.twist.linear.y = state.velocity.y();
    odom_msg->twist.twist.linear.z = state.velocity.z();

    // Covariance
    for (int i = 0; i < 6; i++) {
      odom_msg->pose.covariance[i * 7] = state.covariance(i, i);
    }

    odom_pub_->publish(*odom_msg);

    // Publish TF
    geometry_msgs::msg::TransformStamped tf;
    tf.header.frame_id = odom_frame_;
    tf.header.stamp = this->now();
    tf.child_frame_id = camera_frame_;
    tf.transform.translation.x = state.position.x();
    tf.transform.translation.y = state.position.y();
    tf.transform.translation.z = state.position.z();
    tf.transform.rotation.w = 1.0;
    tf_broadcaster_->sendTransform(tf);

    // Publish sparse map (placeholder)
    auto map = slam_manager_->GetSparseMap();
    if (!map.empty()) {
      sensor_msgs::msg::PointCloud2 cloud_msg;
      cloud_msg.header.stamp = odom_msg->header.stamp;
      cloud_msg.header.frame_id = odom_frame_;
      cloud_msg.height = 1;
      cloud_msg.width = static_cast<uint32_t>(map.size());
      cloud_msg.is_dense = false;
      cloud_msg.is_bigendian = false;

      // Define point fields: x, y, z (float32)
      cloud_msg.fields.resize(3);
      cloud_msg.fields[0].name = "x";
      cloud_msg.fields[0].offset = 0;
      cloud_msg.fields[0].datatype = sensor_msgs::msg::PointField::FLOAT32;
      cloud_msg.fields[0].count = 1;

      cloud_msg.fields[1].name = "y";
      cloud_msg.fields[1].offset = sizeof(float);
      cloud_msg.fields[1].datatype = sensor_msgs::msg::PointField::FLOAT32;
      cloud_msg.fields[1].count = 1;

      cloud_msg.fields[2].name = "z";
      cloud_msg.fields[2].offset = 2 * sizeof(float);
      cloud_msg.fields[2].datatype = sensor_msgs::msg::PointField::FLOAT32;
      cloud_msg.fields[2].count = 1;

      cloud_msg.point_step = 3 * sizeof(float);
      cloud_msg.row_step = cloud_msg.point_step * cloud_msg.width;
      cloud_msg.data.resize(cloud_msg.row_step * cloud_msg.height);

      for (size_t i = 0; i < map.size(); ++i) {
        float px = map[i].x();
        float py = map[i].y();
        float pz = map[i].z();
        uint8_t* dst = &cloud_msg.data[i * cloud_msg.point_step];
        std::memcpy(dst + 0, &px, sizeof(float));
        std::memcpy(dst + sizeof(float), &py, sizeof(float));
        std::memcpy(dst + 2 * sizeof(float), &pz, sizeof(float));
      }

      map_pub_->publish(cloud_msg);
    }
  }
};

int main(int argc, char** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<SLAMNode>());
  rclcpp::shutdown();
  return 0;
}
