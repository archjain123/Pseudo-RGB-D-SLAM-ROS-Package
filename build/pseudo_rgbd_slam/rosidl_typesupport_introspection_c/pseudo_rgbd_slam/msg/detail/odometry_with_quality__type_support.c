// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from pseudo_rgbd_slam:msg/OdometryWithQuality.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "pseudo_rgbd_slam/msg/detail/odometry_with_quality__rosidl_typesupport_introspection_c.h"
#include "pseudo_rgbd_slam/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "pseudo_rgbd_slam/msg/detail/odometry_with_quality__functions.h"
#include "pseudo_rgbd_slam/msg/detail/odometry_with_quality__struct.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/header.h"
// Member `header`
#include "std_msgs/msg/detail/header__rosidl_typesupport_introspection_c.h"
// Member `odometry`
#include "nav_msgs/msg/odometry.h"
// Member `odometry`
#include "nav_msgs/msg/detail/odometry__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void pseudo_rgbd_slam__msg__OdometryWithQuality__rosidl_typesupport_introspection_c__OdometryWithQuality_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  pseudo_rgbd_slam__msg__OdometryWithQuality__init(message_memory);
}

void pseudo_rgbd_slam__msg__OdometryWithQuality__rosidl_typesupport_introspection_c__OdometryWithQuality_fini_function(void * message_memory)
{
  pseudo_rgbd_slam__msg__OdometryWithQuality__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember pseudo_rgbd_slam__msg__OdometryWithQuality__rosidl_typesupport_introspection_c__OdometryWithQuality_message_member_array[11] = {
  {
    "header",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(pseudo_rgbd_slam__msg__OdometryWithQuality, header),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "odometry",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(pseudo_rgbd_slam__msg__OdometryWithQuality, odometry),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "tracking_quality",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(pseudo_rgbd_slam__msg__OdometryWithQuality, tracking_quality),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "num_tracked_features",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(pseudo_rgbd_slam__msg__OdometryWithQuality, num_tracked_features),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "num_keyframes",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(pseudo_rgbd_slam__msg__OdometryWithQuality, num_keyframes),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "imu_available",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(pseudo_rgbd_slam__msg__OdometryWithQuality, imu_available),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "imu_gyro_bias_x",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(pseudo_rgbd_slam__msg__OdometryWithQuality, imu_gyro_bias_x),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "imu_gyro_bias_y",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(pseudo_rgbd_slam__msg__OdometryWithQuality, imu_gyro_bias_y),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "imu_gyro_bias_z",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(pseudo_rgbd_slam__msg__OdometryWithQuality, imu_gyro_bias_z),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "scale_initialized",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(pseudo_rgbd_slam__msg__OdometryWithQuality, scale_initialized),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "scale_factor",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(pseudo_rgbd_slam__msg__OdometryWithQuality, scale_factor),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers pseudo_rgbd_slam__msg__OdometryWithQuality__rosidl_typesupport_introspection_c__OdometryWithQuality_message_members = {
  "pseudo_rgbd_slam__msg",  // message namespace
  "OdometryWithQuality",  // message name
  11,  // number of fields
  sizeof(pseudo_rgbd_slam__msg__OdometryWithQuality),
  pseudo_rgbd_slam__msg__OdometryWithQuality__rosidl_typesupport_introspection_c__OdometryWithQuality_message_member_array,  // message members
  pseudo_rgbd_slam__msg__OdometryWithQuality__rosidl_typesupport_introspection_c__OdometryWithQuality_init_function,  // function to initialize message memory (memory has to be allocated)
  pseudo_rgbd_slam__msg__OdometryWithQuality__rosidl_typesupport_introspection_c__OdometryWithQuality_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t pseudo_rgbd_slam__msg__OdometryWithQuality__rosidl_typesupport_introspection_c__OdometryWithQuality_message_type_support_handle = {
  0,
  &pseudo_rgbd_slam__msg__OdometryWithQuality__rosidl_typesupport_introspection_c__OdometryWithQuality_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_pseudo_rgbd_slam
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, pseudo_rgbd_slam, msg, OdometryWithQuality)() {
  pseudo_rgbd_slam__msg__OdometryWithQuality__rosidl_typesupport_introspection_c__OdometryWithQuality_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, std_msgs, msg, Header)();
  pseudo_rgbd_slam__msg__OdometryWithQuality__rosidl_typesupport_introspection_c__OdometryWithQuality_message_member_array[1].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, nav_msgs, msg, Odometry)();
  if (!pseudo_rgbd_slam__msg__OdometryWithQuality__rosidl_typesupport_introspection_c__OdometryWithQuality_message_type_support_handle.typesupport_identifier) {
    pseudo_rgbd_slam__msg__OdometryWithQuality__rosidl_typesupport_introspection_c__OdometryWithQuality_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &pseudo_rgbd_slam__msg__OdometryWithQuality__rosidl_typesupport_introspection_c__OdometryWithQuality_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
