// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from pseudo_rgbd_slam:msg/OdometryWithQuality.idl
// generated code does not contain a copyright notice

#ifndef PSEUDO_RGBD_SLAM__MSG__DETAIL__ODOMETRY_WITH_QUALITY__TRAITS_HPP_
#define PSEUDO_RGBD_SLAM__MSG__DETAIL__ODOMETRY_WITH_QUALITY__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "pseudo_rgbd_slam/msg/detail/odometry_with_quality__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"
// Member 'odometry'
#include "nav_msgs/msg/detail/odometry__traits.hpp"

namespace pseudo_rgbd_slam
{

namespace msg
{

inline void to_flow_style_yaml(
  const OdometryWithQuality & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: odometry
  {
    out << "odometry: ";
    to_flow_style_yaml(msg.odometry, out);
    out << ", ";
  }

  // member: tracking_quality
  {
    out << "tracking_quality: ";
    rosidl_generator_traits::value_to_yaml(msg.tracking_quality, out);
    out << ", ";
  }

  // member: num_tracked_features
  {
    out << "num_tracked_features: ";
    rosidl_generator_traits::value_to_yaml(msg.num_tracked_features, out);
    out << ", ";
  }

  // member: num_keyframes
  {
    out << "num_keyframes: ";
    rosidl_generator_traits::value_to_yaml(msg.num_keyframes, out);
    out << ", ";
  }

  // member: imu_available
  {
    out << "imu_available: ";
    rosidl_generator_traits::value_to_yaml(msg.imu_available, out);
    out << ", ";
  }

  // member: imu_gyro_bias_x
  {
    out << "imu_gyro_bias_x: ";
    rosidl_generator_traits::value_to_yaml(msg.imu_gyro_bias_x, out);
    out << ", ";
  }

  // member: imu_gyro_bias_y
  {
    out << "imu_gyro_bias_y: ";
    rosidl_generator_traits::value_to_yaml(msg.imu_gyro_bias_y, out);
    out << ", ";
  }

  // member: imu_gyro_bias_z
  {
    out << "imu_gyro_bias_z: ";
    rosidl_generator_traits::value_to_yaml(msg.imu_gyro_bias_z, out);
    out << ", ";
  }

  // member: scale_initialized
  {
    out << "scale_initialized: ";
    rosidl_generator_traits::value_to_yaml(msg.scale_initialized, out);
    out << ", ";
  }

  // member: scale_factor
  {
    out << "scale_factor: ";
    rosidl_generator_traits::value_to_yaml(msg.scale_factor, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const OdometryWithQuality & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: header
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header:\n";
    to_block_style_yaml(msg.header, out, indentation + 2);
  }

  // member: odometry
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "odometry:\n";
    to_block_style_yaml(msg.odometry, out, indentation + 2);
  }

  // member: tracking_quality
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "tracking_quality: ";
    rosidl_generator_traits::value_to_yaml(msg.tracking_quality, out);
    out << "\n";
  }

  // member: num_tracked_features
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "num_tracked_features: ";
    rosidl_generator_traits::value_to_yaml(msg.num_tracked_features, out);
    out << "\n";
  }

  // member: num_keyframes
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "num_keyframes: ";
    rosidl_generator_traits::value_to_yaml(msg.num_keyframes, out);
    out << "\n";
  }

  // member: imu_available
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "imu_available: ";
    rosidl_generator_traits::value_to_yaml(msg.imu_available, out);
    out << "\n";
  }

  // member: imu_gyro_bias_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "imu_gyro_bias_x: ";
    rosidl_generator_traits::value_to_yaml(msg.imu_gyro_bias_x, out);
    out << "\n";
  }

  // member: imu_gyro_bias_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "imu_gyro_bias_y: ";
    rosidl_generator_traits::value_to_yaml(msg.imu_gyro_bias_y, out);
    out << "\n";
  }

  // member: imu_gyro_bias_z
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "imu_gyro_bias_z: ";
    rosidl_generator_traits::value_to_yaml(msg.imu_gyro_bias_z, out);
    out << "\n";
  }

  // member: scale_initialized
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "scale_initialized: ";
    rosidl_generator_traits::value_to_yaml(msg.scale_initialized, out);
    out << "\n";
  }

  // member: scale_factor
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "scale_factor: ";
    rosidl_generator_traits::value_to_yaml(msg.scale_factor, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const OdometryWithQuality & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace pseudo_rgbd_slam

namespace rosidl_generator_traits
{

[[deprecated("use pseudo_rgbd_slam::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const pseudo_rgbd_slam::msg::OdometryWithQuality & msg,
  std::ostream & out, size_t indentation = 0)
{
  pseudo_rgbd_slam::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use pseudo_rgbd_slam::msg::to_yaml() instead")]]
inline std::string to_yaml(const pseudo_rgbd_slam::msg::OdometryWithQuality & msg)
{
  return pseudo_rgbd_slam::msg::to_yaml(msg);
}

template<>
inline const char * data_type<pseudo_rgbd_slam::msg::OdometryWithQuality>()
{
  return "pseudo_rgbd_slam::msg::OdometryWithQuality";
}

template<>
inline const char * name<pseudo_rgbd_slam::msg::OdometryWithQuality>()
{
  return "pseudo_rgbd_slam/msg/OdometryWithQuality";
}

template<>
struct has_fixed_size<pseudo_rgbd_slam::msg::OdometryWithQuality>
  : std::integral_constant<bool, has_fixed_size<nav_msgs::msg::Odometry>::value && has_fixed_size<std_msgs::msg::Header>::value> {};

template<>
struct has_bounded_size<pseudo_rgbd_slam::msg::OdometryWithQuality>
  : std::integral_constant<bool, has_bounded_size<nav_msgs::msg::Odometry>::value && has_bounded_size<std_msgs::msg::Header>::value> {};

template<>
struct is_message<pseudo_rgbd_slam::msg::OdometryWithQuality>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // PSEUDO_RGBD_SLAM__MSG__DETAIL__ODOMETRY_WITH_QUALITY__TRAITS_HPP_
