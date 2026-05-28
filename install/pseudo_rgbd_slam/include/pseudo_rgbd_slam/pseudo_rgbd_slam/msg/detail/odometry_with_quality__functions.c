// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from pseudo_rgbd_slam:msg/OdometryWithQuality.idl
// generated code does not contain a copyright notice
#include "pseudo_rgbd_slam/msg/detail/odometry_with_quality__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `odometry`
#include "nav_msgs/msg/detail/odometry__functions.h"

bool
pseudo_rgbd_slam__msg__OdometryWithQuality__init(pseudo_rgbd_slam__msg__OdometryWithQuality * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    pseudo_rgbd_slam__msg__OdometryWithQuality__fini(msg);
    return false;
  }
  // odometry
  if (!nav_msgs__msg__Odometry__init(&msg->odometry)) {
    pseudo_rgbd_slam__msg__OdometryWithQuality__fini(msg);
    return false;
  }
  // tracking_quality
  // num_tracked_features
  // num_keyframes
  // imu_available
  // imu_gyro_bias_x
  // imu_gyro_bias_y
  // imu_gyro_bias_z
  // scale_initialized
  // scale_factor
  return true;
}

void
pseudo_rgbd_slam__msg__OdometryWithQuality__fini(pseudo_rgbd_slam__msg__OdometryWithQuality * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // odometry
  nav_msgs__msg__Odometry__fini(&msg->odometry);
  // tracking_quality
  // num_tracked_features
  // num_keyframes
  // imu_available
  // imu_gyro_bias_x
  // imu_gyro_bias_y
  // imu_gyro_bias_z
  // scale_initialized
  // scale_factor
}

bool
pseudo_rgbd_slam__msg__OdometryWithQuality__are_equal(const pseudo_rgbd_slam__msg__OdometryWithQuality * lhs, const pseudo_rgbd_slam__msg__OdometryWithQuality * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__are_equal(
      &(lhs->header), &(rhs->header)))
  {
    return false;
  }
  // odometry
  if (!nav_msgs__msg__Odometry__are_equal(
      &(lhs->odometry), &(rhs->odometry)))
  {
    return false;
  }
  // tracking_quality
  if (lhs->tracking_quality != rhs->tracking_quality) {
    return false;
  }
  // num_tracked_features
  if (lhs->num_tracked_features != rhs->num_tracked_features) {
    return false;
  }
  // num_keyframes
  if (lhs->num_keyframes != rhs->num_keyframes) {
    return false;
  }
  // imu_available
  if (lhs->imu_available != rhs->imu_available) {
    return false;
  }
  // imu_gyro_bias_x
  if (lhs->imu_gyro_bias_x != rhs->imu_gyro_bias_x) {
    return false;
  }
  // imu_gyro_bias_y
  if (lhs->imu_gyro_bias_y != rhs->imu_gyro_bias_y) {
    return false;
  }
  // imu_gyro_bias_z
  if (lhs->imu_gyro_bias_z != rhs->imu_gyro_bias_z) {
    return false;
  }
  // scale_initialized
  if (lhs->scale_initialized != rhs->scale_initialized) {
    return false;
  }
  // scale_factor
  if (lhs->scale_factor != rhs->scale_factor) {
    return false;
  }
  return true;
}

bool
pseudo_rgbd_slam__msg__OdometryWithQuality__copy(
  const pseudo_rgbd_slam__msg__OdometryWithQuality * input,
  pseudo_rgbd_slam__msg__OdometryWithQuality * output)
{
  if (!input || !output) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__copy(
      &(input->header), &(output->header)))
  {
    return false;
  }
  // odometry
  if (!nav_msgs__msg__Odometry__copy(
      &(input->odometry), &(output->odometry)))
  {
    return false;
  }
  // tracking_quality
  output->tracking_quality = input->tracking_quality;
  // num_tracked_features
  output->num_tracked_features = input->num_tracked_features;
  // num_keyframes
  output->num_keyframes = input->num_keyframes;
  // imu_available
  output->imu_available = input->imu_available;
  // imu_gyro_bias_x
  output->imu_gyro_bias_x = input->imu_gyro_bias_x;
  // imu_gyro_bias_y
  output->imu_gyro_bias_y = input->imu_gyro_bias_y;
  // imu_gyro_bias_z
  output->imu_gyro_bias_z = input->imu_gyro_bias_z;
  // scale_initialized
  output->scale_initialized = input->scale_initialized;
  // scale_factor
  output->scale_factor = input->scale_factor;
  return true;
}

pseudo_rgbd_slam__msg__OdometryWithQuality *
pseudo_rgbd_slam__msg__OdometryWithQuality__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  pseudo_rgbd_slam__msg__OdometryWithQuality * msg = (pseudo_rgbd_slam__msg__OdometryWithQuality *)allocator.allocate(sizeof(pseudo_rgbd_slam__msg__OdometryWithQuality), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(pseudo_rgbd_slam__msg__OdometryWithQuality));
  bool success = pseudo_rgbd_slam__msg__OdometryWithQuality__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
pseudo_rgbd_slam__msg__OdometryWithQuality__destroy(pseudo_rgbd_slam__msg__OdometryWithQuality * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    pseudo_rgbd_slam__msg__OdometryWithQuality__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__init(pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  pseudo_rgbd_slam__msg__OdometryWithQuality * data = NULL;

  if (size) {
    data = (pseudo_rgbd_slam__msg__OdometryWithQuality *)allocator.zero_allocate(size, sizeof(pseudo_rgbd_slam__msg__OdometryWithQuality), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = pseudo_rgbd_slam__msg__OdometryWithQuality__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        pseudo_rgbd_slam__msg__OdometryWithQuality__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__fini(pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      pseudo_rgbd_slam__msg__OdometryWithQuality__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence *
pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence * array = (pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence *)allocator.allocate(sizeof(pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__destroy(pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__are_equal(const pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence * lhs, const pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!pseudo_rgbd_slam__msg__OdometryWithQuality__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__copy(
  const pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence * input,
  pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(pseudo_rgbd_slam__msg__OdometryWithQuality);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    pseudo_rgbd_slam__msg__OdometryWithQuality * data =
      (pseudo_rgbd_slam__msg__OdometryWithQuality *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!pseudo_rgbd_slam__msg__OdometryWithQuality__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          pseudo_rgbd_slam__msg__OdometryWithQuality__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!pseudo_rgbd_slam__msg__OdometryWithQuality__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
