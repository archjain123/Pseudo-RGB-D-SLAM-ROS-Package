// generated from rosidl_typesupport_c/resource/idl__type_support.cpp.em
// with input from pseudo_rgbd_slam:msg/OdometryWithQuality.idl
// generated code does not contain a copyright notice

#include "cstddef"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "pseudo_rgbd_slam/msg/detail/odometry_with_quality__struct.h"
#include "pseudo_rgbd_slam/msg/detail/odometry_with_quality__type_support.h"
#include "rosidl_typesupport_c/identifier.h"
#include "rosidl_typesupport_c/message_type_support_dispatch.h"
#include "rosidl_typesupport_c/type_support_map.h"
#include "rosidl_typesupport_c/visibility_control.h"
#include "rosidl_typesupport_interface/macros.h"

namespace pseudo_rgbd_slam
{

namespace msg
{

namespace rosidl_typesupport_c
{

typedef struct _OdometryWithQuality_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _OdometryWithQuality_type_support_ids_t;

static const _OdometryWithQuality_type_support_ids_t _OdometryWithQuality_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_c",  // ::rosidl_typesupport_fastrtps_c::typesupport_identifier,
    "rosidl_typesupport_introspection_c",  // ::rosidl_typesupport_introspection_c::typesupport_identifier,
  }
};

typedef struct _OdometryWithQuality_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _OdometryWithQuality_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _OdometryWithQuality_type_support_symbol_names_t _OdometryWithQuality_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, pseudo_rgbd_slam, msg, OdometryWithQuality)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, pseudo_rgbd_slam, msg, OdometryWithQuality)),
  }
};

typedef struct _OdometryWithQuality_type_support_data_t
{
  void * data[2];
} _OdometryWithQuality_type_support_data_t;

static _OdometryWithQuality_type_support_data_t _OdometryWithQuality_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _OdometryWithQuality_message_typesupport_map = {
  2,
  "pseudo_rgbd_slam",
  &_OdometryWithQuality_message_typesupport_ids.typesupport_identifier[0],
  &_OdometryWithQuality_message_typesupport_symbol_names.symbol_name[0],
  &_OdometryWithQuality_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t OdometryWithQuality_message_type_support_handle = {
  rosidl_typesupport_c__typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_OdometryWithQuality_message_typesupport_map),
  rosidl_typesupport_c__get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_c

}  // namespace msg

}  // namespace pseudo_rgbd_slam

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_c, pseudo_rgbd_slam, msg, OdometryWithQuality)() {
  return &::pseudo_rgbd_slam::msg::rosidl_typesupport_c::OdometryWithQuality_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
