// generated from rosidl_typesupport_fastrtps_cpp/resource/idl__rosidl_typesupport_fastrtps_cpp.hpp.em
// with input from pseudo_rgbd_slam:msg/OdometryWithQuality.idl
// generated code does not contain a copyright notice

#ifndef PSEUDO_RGBD_SLAM__MSG__DETAIL__ODOMETRY_WITH_QUALITY__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
#define PSEUDO_RGBD_SLAM__MSG__DETAIL__ODOMETRY_WITH_QUALITY__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_

#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_interface/macros.h"
#include "pseudo_rgbd_slam/msg/rosidl_typesupport_fastrtps_cpp__visibility_control.h"
#include "pseudo_rgbd_slam/msg/detail/odometry_with_quality__struct.hpp"

#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-parameter"
# ifdef __clang__
#  pragma clang diagnostic ignored "-Wdeprecated-register"
#  pragma clang diagnostic ignored "-Wreturn-type-c-linkage"
# endif
#endif
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif

#include "fastcdr/Cdr.h"

namespace pseudo_rgbd_slam
{

namespace msg
{

namespace typesupport_fastrtps_cpp
{

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_pseudo_rgbd_slam
cdr_serialize(
  const pseudo_rgbd_slam::msg::OdometryWithQuality & ros_message,
  eprosima::fastcdr::Cdr & cdr);

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_pseudo_rgbd_slam
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  pseudo_rgbd_slam::msg::OdometryWithQuality & ros_message);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_pseudo_rgbd_slam
get_serialized_size(
  const pseudo_rgbd_slam::msg::OdometryWithQuality & ros_message,
  size_t current_alignment);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_pseudo_rgbd_slam
max_serialized_size_OdometryWithQuality(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

}  // namespace typesupport_fastrtps_cpp

}  // namespace msg

}  // namespace pseudo_rgbd_slam

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_pseudo_rgbd_slam
const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, pseudo_rgbd_slam, msg, OdometryWithQuality)();

#ifdef __cplusplus
}
#endif

#endif  // PSEUDO_RGBD_SLAM__MSG__DETAIL__ODOMETRY_WITH_QUALITY__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
