// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from pseudo_rgbd_slam:msg/OdometryWithQuality.idl
// generated code does not contain a copyright notice
#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION
#include <Python.h>
#include <stdbool.h>
#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include "numpy/ndarrayobject.h"
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif
#include "rosidl_runtime_c/visibility_control.h"
#include "pseudo_rgbd_slam/msg/detail/odometry_with_quality__struct.h"
#include "pseudo_rgbd_slam/msg/detail/odometry_with_quality__functions.h"

ROSIDL_GENERATOR_C_IMPORT
bool std_msgs__msg__header__convert_from_py(PyObject * _pymsg, void * _ros_message);
ROSIDL_GENERATOR_C_IMPORT
PyObject * std_msgs__msg__header__convert_to_py(void * raw_ros_message);
ROSIDL_GENERATOR_C_IMPORT
bool nav_msgs__msg__odometry__convert_from_py(PyObject * _pymsg, void * _ros_message);
ROSIDL_GENERATOR_C_IMPORT
PyObject * nav_msgs__msg__odometry__convert_to_py(void * raw_ros_message);

ROSIDL_GENERATOR_C_EXPORT
bool pseudo_rgbd_slam__msg__odometry_with_quality__convert_from_py(PyObject * _pymsg, void * _ros_message)
{
  // check that the passed message is of the expected Python class
  {
    char full_classname_dest[64];
    {
      char * class_name = NULL;
      char * module_name = NULL;
      {
        PyObject * class_attr = PyObject_GetAttrString(_pymsg, "__class__");
        if (class_attr) {
          PyObject * name_attr = PyObject_GetAttrString(class_attr, "__name__");
          if (name_attr) {
            class_name = (char *)PyUnicode_1BYTE_DATA(name_attr);
            Py_DECREF(name_attr);
          }
          PyObject * module_attr = PyObject_GetAttrString(class_attr, "__module__");
          if (module_attr) {
            module_name = (char *)PyUnicode_1BYTE_DATA(module_attr);
            Py_DECREF(module_attr);
          }
          Py_DECREF(class_attr);
        }
      }
      if (!class_name || !module_name) {
        return false;
      }
      snprintf(full_classname_dest, sizeof(full_classname_dest), "%s.%s", module_name, class_name);
    }
    assert(strncmp("pseudo_rgbd_slam.msg._odometry_with_quality.OdometryWithQuality", full_classname_dest, 63) == 0);
  }
  pseudo_rgbd_slam__msg__OdometryWithQuality * ros_message = _ros_message;
  {  // header
    PyObject * field = PyObject_GetAttrString(_pymsg, "header");
    if (!field) {
      return false;
    }
    if (!std_msgs__msg__header__convert_from_py(field, &ros_message->header)) {
      Py_DECREF(field);
      return false;
    }
    Py_DECREF(field);
  }
  {  // odometry
    PyObject * field = PyObject_GetAttrString(_pymsg, "odometry");
    if (!field) {
      return false;
    }
    if (!nav_msgs__msg__odometry__convert_from_py(field, &ros_message->odometry)) {
      Py_DECREF(field);
      return false;
    }
    Py_DECREF(field);
  }
  {  // tracking_quality
    PyObject * field = PyObject_GetAttrString(_pymsg, "tracking_quality");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->tracking_quality = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // num_tracked_features
    PyObject * field = PyObject_GetAttrString(_pymsg, "num_tracked_features");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->num_tracked_features = PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // num_keyframes
    PyObject * field = PyObject_GetAttrString(_pymsg, "num_keyframes");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->num_keyframes = PyLong_AsUnsignedLong(field);
    Py_DECREF(field);
  }
  {  // imu_available
    PyObject * field = PyObject_GetAttrString(_pymsg, "imu_available");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->imu_available = (Py_True == field);
    Py_DECREF(field);
  }
  {  // imu_gyro_bias_x
    PyObject * field = PyObject_GetAttrString(_pymsg, "imu_gyro_bias_x");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->imu_gyro_bias_x = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // imu_gyro_bias_y
    PyObject * field = PyObject_GetAttrString(_pymsg, "imu_gyro_bias_y");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->imu_gyro_bias_y = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // imu_gyro_bias_z
    PyObject * field = PyObject_GetAttrString(_pymsg, "imu_gyro_bias_z");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->imu_gyro_bias_z = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // scale_initialized
    PyObject * field = PyObject_GetAttrString(_pymsg, "scale_initialized");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->scale_initialized = (Py_True == field);
    Py_DECREF(field);
  }
  {  // scale_factor
    PyObject * field = PyObject_GetAttrString(_pymsg, "scale_factor");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->scale_factor = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * pseudo_rgbd_slam__msg__odometry_with_quality__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of OdometryWithQuality */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("pseudo_rgbd_slam.msg._odometry_with_quality");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "OdometryWithQuality");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  pseudo_rgbd_slam__msg__OdometryWithQuality * ros_message = (pseudo_rgbd_slam__msg__OdometryWithQuality *)raw_ros_message;
  {  // header
    PyObject * field = NULL;
    field = std_msgs__msg__header__convert_to_py(&ros_message->header);
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "header", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // odometry
    PyObject * field = NULL;
    field = nav_msgs__msg__odometry__convert_to_py(&ros_message->odometry);
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "odometry", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // tracking_quality
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->tracking_quality);
    {
      int rc = PyObject_SetAttrString(_pymessage, "tracking_quality", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // num_tracked_features
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->num_tracked_features);
    {
      int rc = PyObject_SetAttrString(_pymessage, "num_tracked_features", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // num_keyframes
    PyObject * field = NULL;
    field = PyLong_FromUnsignedLong(ros_message->num_keyframes);
    {
      int rc = PyObject_SetAttrString(_pymessage, "num_keyframes", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // imu_available
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->imu_available ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "imu_available", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // imu_gyro_bias_x
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->imu_gyro_bias_x);
    {
      int rc = PyObject_SetAttrString(_pymessage, "imu_gyro_bias_x", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // imu_gyro_bias_y
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->imu_gyro_bias_y);
    {
      int rc = PyObject_SetAttrString(_pymessage, "imu_gyro_bias_y", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // imu_gyro_bias_z
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->imu_gyro_bias_z);
    {
      int rc = PyObject_SetAttrString(_pymessage, "imu_gyro_bias_z", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // scale_initialized
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->scale_initialized ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "scale_initialized", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // scale_factor
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->scale_factor);
    {
      int rc = PyObject_SetAttrString(_pymessage, "scale_factor", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
