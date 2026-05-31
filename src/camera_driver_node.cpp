#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"
#include "sensor_msgs/msg/camera_info.hpp"
#include "std_msgs/msg/header.hpp"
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

    camera_index_ = this->get_parameter("camera_index").as_int();
    frame_width_ = this->get_parameter("frame_width").as_int();
    frame_height_ = this->get_parameter("frame_height").as_int();
    fps_ = this->get_parameter("fps").as_int();

    // Publishers
    image_pub_ = this->create_publisher<sensor_msgs::msg::Image>(
        "/camera/image_raw", rclcpp::SensorDataQoS());
    preview_pub_ = this->create_publisher<sensor_msgs::msg::Image>(
        "/camera/image_preview", rclcpp::SensorDataQoS());
    depth_pub_ = this->create_publisher<sensor_msgs::msg::Image>(
        "/camera/depth/image_raw", rclcpp::SensorDataQoS());
    depth_preview_pub_ = this->create_publisher<sensor_msgs::msg::Image>(
        "/camera/depth/image_preview", rclcpp::SensorDataQoS());
    info_pub_ = this->create_publisher<sensor_msgs::msg::CameraInfo>(
        "/camera/info", rclcpp::SensorDataQoS());

    if (TryOpenCamera()) {
      PublishCameraInfo(frame_width_, frame_height_);
    }

    capture_timer_ = this->create_wall_timer(
        std::chrono::milliseconds(1000 / std::max(1, fps_)),
        std::bind(&CameraDriverNode::CaptureAndPublish, this));

    retry_timer_ = this->create_wall_timer(
        std::chrono::seconds(1),
        std::bind(&CameraDriverNode::RetryOpenCamera, this));

    RCLCPP_INFO(this->get_logger(),
                "Camera driver node initialized for camera index %d",
                camera_index_);
  }

 private:
  cv::VideoCapture cap_;
  int camera_index_ = 0;
  int frame_width_ = 640;
  int frame_height_ = 480;
  int fps_ = 30;
  bool camera_ready_ = false;
  rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr image_pub_;
  rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr preview_pub_;
  rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr depth_pub_;
  rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr depth_preview_pub_;
  rclcpp::Publisher<sensor_msgs::msg::CameraInfo>::SharedPtr info_pub_;
  rclcpp::TimerBase::SharedPtr capture_timer_;
  rclcpp::TimerBase::SharedPtr retry_timer_;

  bool TryOpenCamera() {
    if (cap_.isOpened()) {
      camera_ready_ = true;
      return true;
    }

    cap_.open(camera_index_);
    if (!cap_.isOpened()) {
      camera_ready_ = false;
      RCLCPP_ERROR_THROTTLE(this->get_logger(), *this->get_clock(), 5000,
                            "Failed to open camera at index %d",
                            camera_index_);
      return false;
    }

    cap_.set(cv::CAP_PROP_FRAME_WIDTH, frame_width_);
    cap_.set(cv::CAP_PROP_FRAME_HEIGHT, frame_height_);
    cap_.set(cv::CAP_PROP_FPS, fps_);
    camera_ready_ = true;

    RCLCPP_INFO(this->get_logger(),
                "Opened camera at index %d (%dx%d @ %d FPS)",
                camera_index_, frame_width_, frame_height_, fps_);
    return true;
  }

  void RetryOpenCamera() {
    if (!camera_ready_) {
      TryOpenCamera();
    }
  }

  void CaptureAndPublish() {
    if (!camera_ready_) {
      return;
    }

    cv::Mat frame;
    if (!cap_.read(frame)) {
      camera_ready_ = false;
      cap_.release();
      RCLCPP_WARN(this->get_logger(),
                  "Failed to read frame from camera, will retry");
      return;
    }

    // Convert to grayscale
    cv::Mat gray;
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);

    // Generate a pseudo depth map from brightness and local contrast.
    cv::Mat blurred;
    cv::GaussianBlur(gray, blurred, cv::Size(9, 9), 0.0);
    cv::Mat laplacian;
    cv::Laplacian(blurred, laplacian, CV_32F, 3);
    cv::Mat depth_float(gray.size(), CV_32F);

    for (int y = 0; y < gray.rows; ++y) {
      for (int x = 0; x < gray.cols; ++x) {
        const float intensity = static_cast<float>(gray.at<uint8_t>(y, x)) / 255.0f;
        const float texture = std::min(1.0f, std::abs(laplacian.at<float>(y, x)) / 32.0f);
        depth_float.at<float>(y, x) = 0.4f + (1.0f - intensity) * 3.5f + texture * 1.2f;
      }
    }

    cv::Mat rgb_frame;
    cv::cvtColor(frame, rgb_frame, cv::COLOR_BGR2RGB);

    cv::Mat depth_normalized;
    depth_float.convertTo(depth_normalized, CV_8U, 255.0 / 5.1);
    cv::Mat depth_preview;
    cv::applyColorMap(255 - depth_normalized, depth_preview, cv::COLORMAP_TURBO);

    std_msgs::msg::Header header;
    header.frame_id = "camera_link";
    header.stamp = this->now();

    try {
      auto gray_msg = cv_bridge::CvImage(header, "mono8", gray).toImageMsg();
      image_pub_->publish(*gray_msg);

      auto preview_msg = cv_bridge::CvImage(header, "rgb8", rgb_frame).toImageMsg();
      preview_pub_->publish(*preview_msg);

      auto depth_msg = cv_bridge::CvImage(header, "32FC1", depth_float).toImageMsg();
      depth_pub_->publish(*depth_msg);

      auto depth_preview_msg =
          cv_bridge::CvImage(header, "bgr8", depth_preview).toImageMsg();
      depth_preview_pub_->publish(*depth_preview_msg);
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
