#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"
#include "sensor_msgs/msg/camera_info.hpp"
#include "cv_bridge/cv_bridge.h"
#include <opencv2/opencv.hpp>

class CameraDriverNode : public rclcpp::Node {
 public:
  CameraDriverNode() : Node("camera_driver_node") {
    // Parameters
    this->declare_parameter("camera_index", 0);
    this->declare_parameter("frame_width", 640);
    this->declare_parameter("frame_height", 480);
    this->declare_parameter("fps", 30);

    int camera_index = this->get_parameter("camera_index").as_int();
    int width = this->get_parameter("frame_width").as_int();
    int height = this->get_parameter("frame_height").as_int();
    int fps = this->get_parameter("fps").as_int();

    // Publishers
    image_pub_ = this->create_publisher<sensor_msgs::msg::Image>(
        "/camera/image_raw", rclcpp::SensorDataQoS());
    info_pub_ = this->create_publisher<sensor_msgs::msg::CameraInfo>(
        "/camera/info", rclcpp::SensorDataQoS());

    // Open camera
    cap_.open(camera_index);
    if (!cap_.isOpened()) {
      RCLCPP_ERROR(this->get_logger(),
                  "Failed to open camera at index %d", camera_index);
      return;
    }

    cap_.set(cv::CAP_PROP_FRAME_WIDTH, width);
    cap_.set(cv::CAP_PROP_FRAME_HEIGHT, height);
    cap_.set(cv::CAP_PROP_FPS, fps);

    // Publishing timer
    timer_ = this->create_wall_timer(
        std::chrono::milliseconds(1000 / fps),
        std::bind(&CameraDriverNode::CaptureAndPublish, this));

    // Publish camera info
    PublishCameraInfo(width, height);

    RCLCPP_INFO(this->get_logger(), "Camera driver node initialized");
  }

 private:
  cv::VideoCapture cap_;
  rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr image_pub_;
  rclcpp::Publisher<sensor_msgs::msg::CameraInfo>::SharedPtr info_pub_;
  rclcpp::TimerBase::SharedPtr timer_;

  void CaptureAndPublish() {
    cv::Mat frame;
    if (!cap_.read(frame)) {
      RCLCPP_WARN(this->get_logger(), "Failed to read frame from camera");
      return;
    }

    // Convert to grayscale
    cv::Mat gray;
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);

    // Publish image
    auto image_msg = std::make_shared<sensor_msgs::msg::Image>();
    image_msg->header.frame_id = "camera_link";
    image_msg->header.stamp = this->now();

    try {
      auto cv_image = cv_bridge::CvImage(image_msg->header, "mono8", gray);
      *image_msg = *cv_image.toImageMsg();
      image_pub_->publish(*image_msg);
    } catch (const cv_bridge::Exception& e) {
      RCLCPP_ERROR(this->get_logger(), "cv_bridge exception: %s", e.what());
    }
  }

  void PublishCameraInfo(int width, int height) {
    auto info = std::make_shared<sensor_msgs::msg::CameraInfo>();
    info->header.frame_id = "camera_link";
    info->width = width;
    info->height = height;

    // Default calibration (will be overridden with actual calibration)
    info->k[0] = 616.0;  // fx
    info->k[2] = width / 2.0;  // cx
    info->k[4] = 616.0;  // fy
    info->k[5] = height / 2.0;  // cy
    info->k[8] = 1.0;

    // Simple distortion model
    info->d = {0.0, 0.0, 0.0, 0.0, 0.0};

    info_pub_->publish(*info);
  }
};

int main(int argc, char** argv) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<CameraDriverNode>());
  rclcpp::shutdown();
  return 0;
}
