// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from pseudo_rgbd_slam:msg/OdometryWithQuality.idl
// generated code does not contain a copyright notice

#ifndef PSEUDO_RGBD_SLAM__MSG__DETAIL__ODOMETRY_WITH_QUALITY__STRUCT_H_
#define PSEUDO_RGBD_SLAM__MSG__DETAIL__ODOMETRY_WITH_QUALITY__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"
// Member 'odometry'
#include "nav_msgs/msg/detail/odometry__struct.h"

/// Struct defined in msg/OdometryWithQuality in the package pseudo_rgbd_slam.
typedef struct pseudo_rgbd_slam__msg__OdometryWithQuality
{
  std_msgs__msg__Header header;
  /// Standard odometry message
  nav_msgs__msg__Odometry odometry;
  /// SLAM-specific quality metrics
  /// 0.0 = lost, 1.0 = excellent tracking
  float tracking_quality;
  /// Number of features currently being tracked
  uint32_t num_tracked_features;
  /// Number of keyframes in memory
  uint32_t num_keyframes;
  /// IMU fusion state
  /// Whether IMU data is currently fused
  bool imu_available;
  /// Bias estimates
  float imu_gyro_bias_x;
  float imu_gyro_bias_y;
  float imu_gyro_bias_z;
  /// Scale estimation
  /// Whether metric scale has been estimated
  bool scale_initialized;
  /// Estimated scale if monocular
  float scale_factor;
} pseudo_rgbd_slam__msg__OdometryWithQuality;

// Struct for a sequence of pseudo_rgbd_slam__msg__OdometryWithQuality.
typedef struct pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence
{
  pseudo_rgbd_slam__msg__OdometryWithQuality * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // PSEUDO_RGBD_SLAM__MSG__DETAIL__ODOMETRY_WITH_QUALITY__STRUCT_H_
