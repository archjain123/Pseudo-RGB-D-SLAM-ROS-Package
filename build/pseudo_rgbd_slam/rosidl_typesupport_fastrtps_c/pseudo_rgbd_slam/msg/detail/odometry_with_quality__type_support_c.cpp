// generated from rosidl_typesupport_fastrtps_c/resource/idl__type_support_c.cpp.em
// with input from pseudo_rgbd_slam:msg/OdometryWithQuality.idl
// generated code does not contain a copyright notice
#include "pseudo_rgbd_slam/msg/detail/odometry_with_quality__rosidl_typesupport_fastrtps_c.h"


#include <cassert>
#include <limits>
#include <string>
#include "rosidl_typesupport_fastrtps_c/identifier.h"
#include "rosidl_typesupport_fastrtps_c/wstring_conversion.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "pseudo_rgbd_slam/msg/rosidl_typesupport_fastrtps_c__visibility_control.h"
#include "pseudo_rgbd_slam/msg/detail/odometry_with_quality__struct.h"
#include "pseudo_rgbd_slam/msg/detail/odometry_with_quality__functions.h"
#include "fastcdr/Cdr.h"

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

// includes and forward declarations of message dependencies and their conversion functions

#if defined(__cplusplus)
extern "C"
{
#endif

#include "nav_msgs/msg/detail/odometry__functions.h"  // odometry
#include "std_msgs/msg/detail/header__functions.h"  // header

// forward declare type support functions
ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_pseudo_rgbd_slam
size_t get_serialized_size_nav_msgs__msg__Odometry(
  const void * untyped_ros_message,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_pseudo_rgbd_slam
size_t max_serialized_size_nav_msgs__msg__Odometry(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_pseudo_rgbd_slam
const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, nav_msgs, msg, Odometry)();
ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_pseudo_rgbd_slam
size_t get_serialized_size_std_msgs__msg__Header(
  const void * untyped_ros_message,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_pseudo_rgbd_slam
size_t max_serialized_size_std_msgs__msg__Header(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_pseudo_rgbd_slam
const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, std_msgs, msg, Header)();


using _OdometryWithQuality__ros_msg_type = pseudo_rgbd_slam__msg__OdometryWithQuality;

static bool _OdometryWithQuality__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  const _OdometryWithQuality__ros_msg_type * ros_message = static_cast<const _OdometryWithQuality__ros_msg_type *>(untyped_ros_message);
  // Field name: header
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, std_msgs, msg, Header
      )()->data);
    if (!callbacks->cdr_serialize(
        &ros_message->header, cdr))
    {
      return false;
    }
  }

  // Field name: odometry
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, nav_msgs, msg, Odometry
      )()->data);
    if (!callbacks->cdr_serialize(
        &ros_message->odometry, cdr))
    {
      return false;
    }
  }

  // Field name: tracking_quality
  {
    cdr << ros_message->tracking_quality;
  }

  // Field name: num_tracked_features
  {
    cdr << ros_message->num_tracked_features;
  }

  // Field name: num_keyframes
  {
    cdr << ros_message->num_keyframes;
  }

  // Field name: imu_available
  {
    cdr << (ros_message->imu_available ? true : false);
  }

  // Field name: imu_gyro_bias_x
  {
    cdr << ros_message->imu_gyro_bias_x;
  }

  // Field name: imu_gyro_bias_y
  {
    cdr << ros_message->imu_gyro_bias_y;
  }

  // Field name: imu_gyro_bias_z
  {
    cdr << ros_message->imu_gyro_bias_z;
  }

  // Field name: scale_initialized
  {
    cdr << (ros_message->scale_initialized ? true : false);
  }

  // Field name: scale_factor
  {
    cdr << ros_message->scale_factor;
  }

  return true;
}

static bool _OdometryWithQuality__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  _OdometryWithQuality__ros_msg_type * ros_message = static_cast<_OdometryWithQuality__ros_msg_type *>(untyped_ros_message);
  // Field name: header
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, std_msgs, msg, Header
      )()->data);
    if (!callbacks->cdr_deserialize(
        cdr, &ros_message->header))
    {
      return false;
    }
  }

  // Field name: odometry
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, nav_msgs, msg, Odometry
      )()->data);
    if (!callbacks->cdr_deserialize(
        cdr, &ros_message->odometry))
    {
      return false;
    }
  }

  // Field name: tracking_quality
  {
    cdr >> ros_message->tracking_quality;
  }

  // Field name: num_tracked_features
  {
    cdr >> ros_message->num_tracked_features;
  }

  // Field name: num_keyframes
  {
    cdr >> ros_message->num_keyframes;
  }

  // Field name: imu_available
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->imu_available = tmp ? true : false;
  }

  // Field name: imu_gyro_bias_x
  {
    cdr >> ros_message->imu_gyro_bias_x;
  }

  // Field name: imu_gyro_bias_y
  {
    cdr >> ros_message->imu_gyro_bias_y;
  }

  // Field name: imu_gyro_bias_z
  {
    cdr >> ros_message->imu_gyro_bias_z;
  }

  // Field name: scale_initialized
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->scale_initialized = tmp ? true : false;
  }

  // Field name: scale_factor
  {
    cdr >> ros_message->scale_factor;
  }

  return true;
}  // NOLINT(readability/fn_size)

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_pseudo_rgbd_slam
size_t get_serialized_size_pseudo_rgbd_slam__msg__OdometryWithQuality(
  const void * untyped_ros_message,
  size_t current_alignment)
{
  const _OdometryWithQuality__ros_msg_type * ros_message = static_cast<const _OdometryWithQuality__ros_msg_type *>(untyped_ros_message);
  (void)ros_message;
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // field.name header

  current_alignment += get_serialized_size_std_msgs__msg__Header(
    &(ros_message->header), current_alignment);
  // field.name odometry

  current_alignment += get_serialized_size_nav_msgs__msg__Odometry(
    &(ros_message->odometry), current_alignment);
  // field.name tracking_quality
  {
    size_t item_size = sizeof(ros_message->tracking_quality);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name num_tracked_features
  {
    size_t item_size = sizeof(ros_message->num_tracked_features);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name num_keyframes
  {
    size_t item_size = sizeof(ros_message->num_keyframes);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name imu_available
  {
    size_t item_size = sizeof(ros_message->imu_available);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name imu_gyro_bias_x
  {
    size_t item_size = sizeof(ros_message->imu_gyro_bias_x);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name imu_gyro_bias_y
  {
    size_t item_size = sizeof(ros_message->imu_gyro_bias_y);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name imu_gyro_bias_z
  {
    size_t item_size = sizeof(ros_message->imu_gyro_bias_z);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name scale_initialized
  {
    size_t item_size = sizeof(ros_message->scale_initialized);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name scale_factor
  {
    size_t item_size = sizeof(ros_message->scale_factor);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  return current_alignment - initial_alignment;
}

static uint32_t _OdometryWithQuality__get_serialized_size(const void * untyped_ros_message)
{
  return static_cast<uint32_t>(
    get_serialized_size_pseudo_rgbd_slam__msg__OdometryWithQuality(
      untyped_ros_message, 0));
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_pseudo_rgbd_slam
size_t max_serialized_size_pseudo_rgbd_slam__msg__OdometryWithQuality(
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

  // member: header
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size;
      inner_size =
        max_serialized_size_std_msgs__msg__Header(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }
  // member: odometry
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size;
      inner_size =
        max_serialized_size_nav_msgs__msg__Odometry(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }
  // member: tracking_quality
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: num_tracked_features
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: num_keyframes
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: imu_available
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: imu_gyro_bias_x
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: imu_gyro_bias_y
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: imu_gyro_bias_z
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: scale_initialized
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: scale_factor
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
    using DataType = pseudo_rgbd_slam__msg__OdometryWithQuality;
    is_plain =
      (
      offsetof(DataType, scale_factor) +
      last_member_size
      ) == ret_val;
  }

  return ret_val;
}

static size_t _OdometryWithQuality__max_serialized_size(char & bounds_info)
{
  bool full_bounded;
  bool is_plain;
  size_t ret_val;

  ret_val = max_serialized_size_pseudo_rgbd_slam__msg__OdometryWithQuality(
    full_bounded, is_plain, 0);

  bounds_info =
    is_plain ? ROSIDL_TYPESUPPORT_FASTRTPS_PLAIN_TYPE :
    full_bounded ? ROSIDL_TYPESUPPORT_FASTRTPS_BOUNDED_TYPE : ROSIDL_TYPESUPPORT_FASTRTPS_UNBOUNDED_TYPE;
  return ret_val;
}


static message_type_support_callbacks_t __callbacks_OdometryWithQuality = {
  "pseudo_rgbd_slam::msg",
  "OdometryWithQuality",
  _OdometryWithQuality__cdr_serialize,
  _OdometryWithQuality__cdr_deserialize,
  _OdometryWithQuality__get_serialized_size,
  _OdometryWithQuality__max_serialized_size
};

static rosidl_message_type_support_t _OdometryWithQuality__type_support = {
  rosidl_typesupport_fastrtps_c__identifier,
  &__callbacks_OdometryWithQuality,
  get_message_typesupport_handle_function,
};

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, pseudo_rgbd_slam, msg, OdometryWithQuality)() {
  return &_OdometryWithQuality__type_support;
}

#if defined(__cplusplus)
}
#endif
