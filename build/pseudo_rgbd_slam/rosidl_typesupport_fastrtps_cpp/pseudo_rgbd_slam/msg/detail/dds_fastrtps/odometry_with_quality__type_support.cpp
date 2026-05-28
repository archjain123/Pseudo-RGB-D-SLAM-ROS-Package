// generated from rosidl_typesupport_fastrtps_cpp/resource/idl__type_support.cpp.em
// with input from pseudo_rgbd_slam:msg/OdometryWithQuality.idl
// generated code does not contain a copyright notice
#include "pseudo_rgbd_slam/msg/detail/odometry_with_quality__rosidl_typesupport_fastrtps_cpp.hpp"
#include "pseudo_rgbd_slam/msg/detail/odometry_with_quality__struct.hpp"

#include <limits>
#include <stdexcept>
#include <string>
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_fastrtps_cpp/identifier.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_fastrtps_cpp/wstring_conversion.hpp"
#include "fastcdr/Cdr.h"


// forward declaration of message dependencies and their conversion functions
namespace std_msgs
{
namespace msg
{
namespace typesupport_fastrtps_cpp
{
bool cdr_serialize(
  const std_msgs::msg::Header &,
  eprosima::fastcdr::Cdr &);
bool cdr_deserialize(
  eprosima::fastcdr::Cdr &,
  std_msgs::msg::Header &);
size_t get_serialized_size(
  const std_msgs::msg::Header &,
  size_t current_alignment);
size_t
max_serialized_size_Header(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);
}  // namespace typesupport_fastrtps_cpp
}  // namespace msg
}  // namespace std_msgs

namespace nav_msgs
{
namespace msg
{
namespace typesupport_fastrtps_cpp
{
bool cdr_serialize(
  const nav_msgs::msg::Odometry &,
  eprosima::fastcdr::Cdr &);
bool cdr_deserialize(
  eprosima::fastcdr::Cdr &,
  nav_msgs::msg::Odometry &);
size_t get_serialized_size(
  const nav_msgs::msg::Odometry &,
  size_t current_alignment);
size_t
max_serialized_size_Odometry(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);
}  // namespace typesupport_fastrtps_cpp
}  // namespace msg
}  // namespace nav_msgs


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
  eprosima::fastcdr::Cdr & cdr)
{
  // Member: header
  std_msgs::msg::typesupport_fastrtps_cpp::cdr_serialize(
    ros_message.header,
    cdr);
  // Member: odometry
  nav_msgs::msg::typesupport_fastrtps_cpp::cdr_serialize(
    ros_message.odometry,
    cdr);
  // Member: tracking_quality
  cdr << ros_message.tracking_quality;
  // Member: num_tracked_features
  cdr << ros_message.num_tracked_features;
  // Member: num_keyframes
  cdr << ros_message.num_keyframes;
  // Member: imu_available
  cdr << (ros_message.imu_available ? true : false);
  // Member: imu_gyro_bias_x
  cdr << ros_message.imu_gyro_bias_x;
  // Member: imu_gyro_bias_y
  cdr << ros_message.imu_gyro_bias_y;
  // Member: imu_gyro_bias_z
  cdr << ros_message.imu_gyro_bias_z;
  // Member: scale_initialized
  cdr << (ros_message.scale_initialized ? true : false);
  // Member: scale_factor
  cdr << ros_message.scale_factor;
  return true;
}

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_pseudo_rgbd_slam
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  pseudo_rgbd_slam::msg::OdometryWithQuality & ros_message)
{
  // Member: header
  std_msgs::msg::typesupport_fastrtps_cpp::cdr_deserialize(
    cdr, ros_message.header);

  // Member: odometry
  nav_msgs::msg::typesupport_fastrtps_cpp::cdr_deserialize(
    cdr, ros_message.odometry);

  // Member: tracking_quality
  cdr >> ros_message.tracking_quality;

  // Member: num_tracked_features
  cdr >> ros_message.num_tracked_features;

  // Member: num_keyframes
  cdr >> ros_message.num_keyframes;

  // Member: imu_available
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message.imu_available = tmp ? true : false;
  }

  // Member: imu_gyro_bias_x
  cdr >> ros_message.imu_gyro_bias_x;

  // Member: imu_gyro_bias_y
  cdr >> ros_message.imu_gyro_bias_y;

  // Member: imu_gyro_bias_z
  cdr >> ros_message.imu_gyro_bias_z;

  // Member: scale_initialized
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message.scale_initialized = tmp ? true : false;
  }

  // Member: scale_factor
  cdr >> ros_message.scale_factor;

  return true;
}  // NOLINT(readability/fn_size)

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_pseudo_rgbd_slam
get_serialized_size(
  const pseudo_rgbd_slam::msg::OdometryWithQuality & ros_message,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // Member: header

  current_alignment +=
    std_msgs::msg::typesupport_fastrtps_cpp::get_serialized_size(
    ros_message.header, current_alignment);
  // Member: odometry

  current_alignment +=
    nav_msgs::msg::typesupport_fastrtps_cpp::get_serialized_size(
    ros_message.odometry, current_alignment);
  // Member: tracking_quality
  {
    size_t item_size = sizeof(ros_message.tracking_quality);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: num_tracked_features
  {
    size_t item_size = sizeof(ros_message.num_tracked_features);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: num_keyframes
  {
    size_t item_size = sizeof(ros_message.num_keyframes);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: imu_available
  {
    size_t item_size = sizeof(ros_message.imu_available);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: imu_gyro_bias_x
  {
    size_t item_size = sizeof(ros_message.imu_gyro_bias_x);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: imu_gyro_bias_y
  {
    size_t item_size = sizeof(ros_message.imu_gyro_bias_y);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: imu_gyro_bias_z
  {
    size_t item_size = sizeof(ros_message.imu_gyro_bias_z);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: scale_initialized
  {
    size_t item_size = sizeof(ros_message.scale_initialized);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: scale_factor
  {
    size_t item_size = sizeof(ros_message.scale_factor);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  return current_alignment - initial_alignment;
}

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_pseudo_rgbd_slam
max_serialized_size_OdometryWithQuality(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  size_t last_member_size = 0;
  (void)last_member_size;
  (void)padding;
  (void)wchar_size;

  full_bounded = true;
  is_plain = true;


  // Member: header
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size =
        std_msgs::msg::typesupport_fastrtps_cpp::max_serialized_size_Header(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }

  // Member: odometry
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size =
        nav_msgs::msg::typesupport_fastrtps_cpp::max_serialized_size_Odometry(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }

  // Member: tracking_quality
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: num_tracked_features
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: num_keyframes
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: imu_available
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }

  // Member: imu_gyro_bias_x
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: imu_gyro_bias_y
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: imu_gyro_bias_z
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  // Member: scale_initialized
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }

  // Member: scale_factor
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  size_t ret_val = current_alignment - initial_alignment;
  if (is_plain) {
    // All members are plain, and type is not empty.
    // We still need to check that the in-memory alignment
    // is the same as the CDR mandated alignment.
    using DataType = pseudo_rgbd_slam::msg::OdometryWithQuality;
    is_plain =
      (
      offsetof(DataType, scale_factor) +
      last_member_size
      ) == ret_val;
  }

  return ret_val;
}

static bool _OdometryWithQuality__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  auto typed_message =
    static_cast<const pseudo_rgbd_slam::msg::OdometryWithQuality *>(
    untyped_ros_message);
  return cdr_serialize(*typed_message, cdr);
}

static bool _OdometryWithQuality__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  auto typed_message =
    static_cast<pseudo_rgbd_slam::msg::OdometryWithQuality *>(
    untyped_ros_message);
  return cdr_deserialize(cdr, *typed_message);
}

static uint32_t _OdometryWithQuality__get_serialized_size(
  const void * untyped_ros_message)
{
  auto typed_message =
    static_cast<const pseudo_rgbd_slam::msg::OdometryWithQuality *>(
    untyped_ros_message);
  return static_cast<uint32_t>(get_serialized_size(*typed_message, 0));
}

static size_t _OdometryWithQuality__max_serialized_size(char & bounds_info)
{
  bool full_bounded;
  bool is_plain;
  size_t ret_val;

  ret_val = max_serialized_size_OdometryWithQuality(full_bounded, is_plain, 0);

  bounds_info =
    is_plain ? ROSIDL_TYPESUPPORT_FASTRTPS_PLAIN_TYPE :
    full_bounded ? ROSIDL_TYPESUPPORT_FASTRTPS_BOUNDED_TYPE : ROSIDL_TYPESUPPORT_FASTRTPS_UNBOUNDED_TYPE;
  return ret_val;
}

static message_type_support_callbacks_t _OdometryWithQuality__callbacks = {
  "pseudo_rgbd_slam::msg",
  "OdometryWithQuality",
  _OdometryWithQuality__cdr_serialize,
  _OdometryWithQuality__cdr_deserialize,
  _OdometryWithQuality__get_serialized_size,
  _OdometryWithQuality__max_serialized_size
};

static rosidl_message_type_support_t _OdometryWithQuality__handle = {
  rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
  &_OdometryWithQuality__callbacks,
  get_message_typesupport_handle_function,
};

}  // namespace typesupport_fastrtps_cpp

}  // namespace msg

}  // namespace pseudo_rgbd_slam

namespace rosidl_typesupport_fastrtps_cpp
{

template<>
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_EXPORT_pseudo_rgbd_slam
const rosidl_message_type_support_t *
get_message_type_support_handle<pseudo_rgbd_slam::msg::OdometryWithQuality>()
{
  return &pseudo_rgbd_slam::msg::typesupport_fastrtps_cpp::_OdometryWithQuality__handle;
}

}  // namespace rosidl_typesupport_fastrtps_cpp

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, pseudo_rgbd_slam, msg, OdometryWithQuality)() {
  return &pseudo_rgbd_slam::msg::typesupport_fastrtps_cpp::_OdometryWithQuality__handle;
}

#ifdef __cplusplus
}
#endif
