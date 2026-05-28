// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from pseudo_rgbd_slam:msg/OdometryWithQuality.idl
// generated code does not contain a copyright notice

#ifndef PSEUDO_RGBD_SLAM__MSG__DETAIL__ODOMETRY_WITH_QUALITY__BUILDER_HPP_
#define PSEUDO_RGBD_SLAM__MSG__DETAIL__ODOMETRY_WITH_QUALITY__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "pseudo_rgbd_slam/msg/detail/odometry_with_quality__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace pseudo_rgbd_slam
{

namespace msg
{

namespace builder
{

class Init_OdometryWithQuality_scale_factor
{
public:
  explicit Init_OdometryWithQuality_scale_factor(::pseudo_rgbd_slam::msg::OdometryWithQuality & msg)
  : msg_(msg)
  {}
  ::pseudo_rgbd_slam::msg::OdometryWithQuality scale_factor(::pseudo_rgbd_slam::msg::OdometryWithQuality::_scale_factor_type arg)
  {
    msg_.scale_factor = std::move(arg);
    return std::move(msg_);
  }

private:
  ::pseudo_rgbd_slam::msg::OdometryWithQuality msg_;
};

class Init_OdometryWithQuality_scale_initialized
{
public:
  explicit Init_OdometryWithQuality_scale_initialized(::pseudo_rgbd_slam::msg::OdometryWithQuality & msg)
  : msg_(msg)
  {}
  Init_OdometryWithQuality_scale_factor scale_initialized(::pseudo_rgbd_slam::msg::OdometryWithQuality::_scale_initialized_type arg)
  {
    msg_.scale_initialized = std::move(arg);
    return Init_OdometryWithQuality_scale_factor(msg_);
  }

private:
  ::pseudo_rgbd_slam::msg::OdometryWithQuality msg_;
};

class Init_OdometryWithQuality_imu_gyro_bias_z
{
public:
  explicit Init_OdometryWithQuality_imu_gyro_bias_z(::pseudo_rgbd_slam::msg::OdometryWithQuality & msg)
  : msg_(msg)
  {}
  Init_OdometryWithQuality_scale_initialized imu_gyro_bias_z(::pseudo_rgbd_slam::msg::OdometryWithQuality::_imu_gyro_bias_z_type arg)
  {
    msg_.imu_gyro_bias_z = std::move(arg);
    return Init_OdometryWithQuality_scale_initialized(msg_);
  }

private:
  ::pseudo_rgbd_slam::msg::OdometryWithQuality msg_;
};

class Init_OdometryWithQuality_imu_gyro_bias_y
{
public:
  explicit Init_OdometryWithQuality_imu_gyro_bias_y(::pseudo_rgbd_slam::msg::OdometryWithQuality & msg)
  : msg_(msg)
  {}
  Init_OdometryWithQuality_imu_gyro_bias_z imu_gyro_bias_y(::pseudo_rgbd_slam::msg::OdometryWithQuality::_imu_gyro_bias_y_type arg)
  {
    msg_.imu_gyro_bias_y = std::move(arg);
    return Init_OdometryWithQuality_imu_gyro_bias_z(msg_);
  }

private:
  ::pseudo_rgbd_slam::msg::OdometryWithQuality msg_;
};

class Init_OdometryWithQuality_imu_gyro_bias_x
{
public:
  explicit Init_OdometryWithQuality_imu_gyro_bias_x(::pseudo_rgbd_slam::msg::OdometryWithQuality & msg)
  : msg_(msg)
  {}
  Init_OdometryWithQuality_imu_gyro_bias_y imu_gyro_bias_x(::pseudo_rgbd_slam::msg::OdometryWithQuality::_imu_gyro_bias_x_type arg)
  {
    msg_.imu_gyro_bias_x = std::move(arg);
    return Init_OdometryWithQuality_imu_gyro_bias_y(msg_);
  }

private:
  ::pseudo_rgbd_slam::msg::OdometryWithQuality msg_;
};

class Init_OdometryWithQuality_imu_available
{
public:
  explicit Init_OdometryWithQuality_imu_available(::pseudo_rgbd_slam::msg::OdometryWithQuality & msg)
  : msg_(msg)
  {}
  Init_OdometryWithQuality_imu_gyro_bias_x imu_available(::pseudo_rgbd_slam::msg::OdometryWithQuality::_imu_available_type arg)
  {
    msg_.imu_available = std::move(arg);
    return Init_OdometryWithQuality_imu_gyro_bias_x(msg_);
  }

private:
  ::pseudo_rgbd_slam::msg::OdometryWithQuality msg_;
};

class Init_OdometryWithQuality_num_keyframes
{
public:
  explicit Init_OdometryWithQuality_num_keyframes(::pseudo_rgbd_slam::msg::OdometryWithQuality & msg)
  : msg_(msg)
  {}
  Init_OdometryWithQuality_imu_available num_keyframes(::pseudo_rgbd_slam::msg::OdometryWithQuality::_num_keyframes_type arg)
  {
    msg_.num_keyframes = std::move(arg);
    return Init_OdometryWithQuality_imu_available(msg_);
  }

private:
  ::pseudo_rgbd_slam::msg::OdometryWithQuality msg_;
};

class Init_OdometryWithQuality_num_tracked_features
{
public:
  explicit Init_OdometryWithQuality_num_tracked_features(::pseudo_rgbd_slam::msg::OdometryWithQuality & msg)
  : msg_(msg)
  {}
  Init_OdometryWithQuality_num_keyframes num_tracked_features(::pseudo_rgbd_slam::msg::OdometryWithQuality::_num_tracked_features_type arg)
  {
    msg_.num_tracked_features = std::move(arg);
    return Init_OdometryWithQuality_num_keyframes(msg_);
  }

private:
  ::pseudo_rgbd_slam::msg::OdometryWithQuality msg_;
};

class Init_OdometryWithQuality_tracking_quality
{
public:
  explicit Init_OdometryWithQuality_tracking_quality(::pseudo_rgbd_slam::msg::OdometryWithQuality & msg)
  : msg_(msg)
  {}
  Init_OdometryWithQuality_num_tracked_features tracking_quality(::pseudo_rgbd_slam::msg::OdometryWithQuality::_tracking_quality_type arg)
  {
    msg_.tracking_quality = std::move(arg);
    return Init_OdometryWithQuality_num_tracked_features(msg_);
  }

private:
  ::pseudo_rgbd_slam::msg::OdometryWithQuality msg_;
};

class Init_OdometryWithQuality_odometry
{
public:
  explicit Init_OdometryWithQuality_odometry(::pseudo_rgbd_slam::msg::OdometryWithQuality & msg)
  : msg_(msg)
  {}
  Init_OdometryWithQuality_tracking_quality odometry(::pseudo_rgbd_slam::msg::OdometryWithQuality::_odometry_type arg)
  {
    msg_.odometry = std::move(arg);
    return Init_OdometryWithQuality_tracking_quality(msg_);
  }

private:
  ::pseudo_rgbd_slam::msg::OdometryWithQuality msg_;
};

class Init_OdometryWithQuality_header
{
public:
  Init_OdometryWithQuality_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_OdometryWithQuality_odometry header(::pseudo_rgbd_slam::msg::OdometryWithQuality::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_OdometryWithQuality_odometry(msg_);
  }

private:
  ::pseudo_rgbd_slam::msg::OdometryWithQuality msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::pseudo_rgbd_slam::msg::OdometryWithQuality>()
{
  return pseudo_rgbd_slam::msg::builder::Init_OdometryWithQuality_header();
}

}  // namespace pseudo_rgbd_slam

#endif  // PSEUDO_RGBD_SLAM__MSG__DETAIL__ODOMETRY_WITH_QUALITY__BUILDER_HPP_
