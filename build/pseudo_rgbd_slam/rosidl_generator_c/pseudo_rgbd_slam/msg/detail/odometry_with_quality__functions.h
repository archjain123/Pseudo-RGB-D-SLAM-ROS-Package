// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from pseudo_rgbd_slam:msg/OdometryWithQuality.idl
// generated code does not contain a copyright notice

#ifndef PSEUDO_RGBD_SLAM__MSG__DETAIL__ODOMETRY_WITH_QUALITY__FUNCTIONS_H_
#define PSEUDO_RGBD_SLAM__MSG__DETAIL__ODOMETRY_WITH_QUALITY__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "pseudo_rgbd_slam/msg/rosidl_generator_c__visibility_control.h"

#include "pseudo_rgbd_slam/msg/detail/odometry_with_quality__struct.h"

/// Initialize msg/OdometryWithQuality message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * pseudo_rgbd_slam__msg__OdometryWithQuality
 * )) before or use
 * pseudo_rgbd_slam__msg__OdometryWithQuality__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_pseudo_rgbd_slam
bool
pseudo_rgbd_slam__msg__OdometryWithQuality__init(pseudo_rgbd_slam__msg__OdometryWithQuality * msg);

/// Finalize msg/OdometryWithQuality message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_pseudo_rgbd_slam
void
pseudo_rgbd_slam__msg__OdometryWithQuality__fini(pseudo_rgbd_slam__msg__OdometryWithQuality * msg);

/// Create msg/OdometryWithQuality message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * pseudo_rgbd_slam__msg__OdometryWithQuality__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_pseudo_rgbd_slam
pseudo_rgbd_slam__msg__OdometryWithQuality *
pseudo_rgbd_slam__msg__OdometryWithQuality__create();

/// Destroy msg/OdometryWithQuality message.
/**
 * It calls
 * pseudo_rgbd_slam__msg__OdometryWithQuality__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_pseudo_rgbd_slam
void
pseudo_rgbd_slam__msg__OdometryWithQuality__destroy(pseudo_rgbd_slam__msg__OdometryWithQuality * msg);

/// Check for msg/OdometryWithQuality message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_pseudo_rgbd_slam
bool
pseudo_rgbd_slam__msg__OdometryWithQuality__are_equal(const pseudo_rgbd_slam__msg__OdometryWithQuality * lhs, const pseudo_rgbd_slam__msg__OdometryWithQuality * rhs);

/// Copy a msg/OdometryWithQuality message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_pseudo_rgbd_slam
bool
pseudo_rgbd_slam__msg__OdometryWithQuality__copy(
  const pseudo_rgbd_slam__msg__OdometryWithQuality * input,
  pseudo_rgbd_slam__msg__OdometryWithQuality * output);

/// Initialize array of msg/OdometryWithQuality messages.
/**
 * It allocates the memory for the number of elements and calls
 * pseudo_rgbd_slam__msg__OdometryWithQuality__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_pseudo_rgbd_slam
bool
pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__init(pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence * array, size_t size);

/// Finalize array of msg/OdometryWithQuality messages.
/**
 * It calls
 * pseudo_rgbd_slam__msg__OdometryWithQuality__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_pseudo_rgbd_slam
void
pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__fini(pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence * array);

/// Create array of msg/OdometryWithQuality messages.
/**
 * It allocates the memory for the array and calls
 * pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_pseudo_rgbd_slam
pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence *
pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__create(size_t size);

/// Destroy array of msg/OdometryWithQuality messages.
/**
 * It calls
 * pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_pseudo_rgbd_slam
void
pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__destroy(pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence * array);

/// Check for msg/OdometryWithQuality message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_pseudo_rgbd_slam
bool
pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__are_equal(const pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence * lhs, const pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence * rhs);

/// Copy an array of msg/OdometryWithQuality messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_pseudo_rgbd_slam
bool
pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__copy(
  const pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence * input,
  pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // PSEUDO_RGBD_SLAM__MSG__DETAIL__ODOMETRY_WITH_QUALITY__FUNCTIONS_H_
