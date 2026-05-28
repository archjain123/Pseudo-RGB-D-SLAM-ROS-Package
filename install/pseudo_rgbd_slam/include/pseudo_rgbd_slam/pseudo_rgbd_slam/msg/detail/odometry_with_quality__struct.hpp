// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from pseudo_rgbd_slam:msg/OdometryWithQuality.idl
// generated code does not contain a copyright notice

#ifndef PSEUDO_RGBD_SLAM__MSG__DETAIL__ODOMETRY_WITH_QUALITY__STRUCT_HPP_
#define PSEUDO_RGBD_SLAM__MSG__DETAIL__ODOMETRY_WITH_QUALITY__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.hpp"
// Member 'odometry'
#include "nav_msgs/msg/detail/odometry__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__pseudo_rgbd_slam__msg__OdometryWithQuality __attribute__((deprecated))
#else
# define DEPRECATED__pseudo_rgbd_slam__msg__OdometryWithQuality __declspec(deprecated)
#endif

namespace pseudo_rgbd_slam
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct OdometryWithQuality_
{
  using Type = OdometryWithQuality_<ContainerAllocator>;

  explicit OdometryWithQuality_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init),
    odometry(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->tracking_quality = 0.0f;
      this->num_tracked_features = 0ul;
      this->num_keyframes = 0ul;
      this->imu_available = false;
      this->imu_gyro_bias_x = 0.0f;
      this->imu_gyro_bias_y = 0.0f;
      this->imu_gyro_bias_z = 0.0f;
      this->scale_initialized = false;
      this->scale_factor = 0.0f;
    }
  }

  explicit OdometryWithQuality_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    odometry(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->tracking_quality = 0.0f;
      this->num_tracked_features = 0ul;
      this->num_keyframes = 0ul;
      this->imu_available = false;
      this->imu_gyro_bias_x = 0.0f;
      this->imu_gyro_bias_y = 0.0f;
      this->imu_gyro_bias_z = 0.0f;
      this->scale_initialized = false;
      this->scale_factor = 0.0f;
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _odometry_type =
    nav_msgs::msg::Odometry_<ContainerAllocator>;
  _odometry_type odometry;
  using _tracking_quality_type =
    float;
  _tracking_quality_type tracking_quality;
  using _num_tracked_features_type =
    uint32_t;
  _num_tracked_features_type num_tracked_features;
  using _num_keyframes_type =
    uint32_t;
  _num_keyframes_type num_keyframes;
  using _imu_available_type =
    bool;
  _imu_available_type imu_available;
  using _imu_gyro_bias_x_type =
    float;
  _imu_gyro_bias_x_type imu_gyro_bias_x;
  using _imu_gyro_bias_y_type =
    float;
  _imu_gyro_bias_y_type imu_gyro_bias_y;
  using _imu_gyro_bias_z_type =
    float;
  _imu_gyro_bias_z_type imu_gyro_bias_z;
  using _scale_initialized_type =
    bool;
  _scale_initialized_type scale_initialized;
  using _scale_factor_type =
    float;
  _scale_factor_type scale_factor;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__odometry(
    const nav_msgs::msg::Odometry_<ContainerAllocator> & _arg)
  {
    this->odometry = _arg;
    return *this;
  }
  Type & set__tracking_quality(
    const float & _arg)
  {
    this->tracking_quality = _arg;
    return *this;
  }
  Type & set__num_tracked_features(
    const uint32_t & _arg)
  {
    this->num_tracked_features = _arg;
    return *this;
  }
  Type & set__num_keyframes(
    const uint32_t & _arg)
  {
    this->num_keyframes = _arg;
    return *this;
  }
  Type & set__imu_available(
    const bool & _arg)
  {
    this->imu_available = _arg;
    return *this;
  }
  Type & set__imu_gyro_bias_x(
    const float & _arg)
  {
    this->imu_gyro_bias_x = _arg;
    return *this;
  }
  Type & set__imu_gyro_bias_y(
    const float & _arg)
  {
    this->imu_gyro_bias_y = _arg;
    return *this;
  }
  Type & set__imu_gyro_bias_z(
    const float & _arg)
  {
    this->imu_gyro_bias_z = _arg;
    return *this;
  }
  Type & set__scale_initialized(
    const bool & _arg)
  {
    this->scale_initialized = _arg;
    return *this;
  }
  Type & set__scale_factor(
    const float & _arg)
  {
    this->scale_factor = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    pseudo_rgbd_slam::msg::OdometryWithQuality_<ContainerAllocator> *;
  using ConstRawPtr =
    const pseudo_rgbd_slam::msg::OdometryWithQuality_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<pseudo_rgbd_slam::msg::OdometryWithQuality_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<pseudo_rgbd_slam::msg::OdometryWithQuality_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      pseudo_rgbd_slam::msg::OdometryWithQuality_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<pseudo_rgbd_slam::msg::OdometryWithQuality_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      pseudo_rgbd_slam::msg::OdometryWithQuality_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<pseudo_rgbd_slam::msg::OdometryWithQuality_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<pseudo_rgbd_slam::msg::OdometryWithQuality_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<pseudo_rgbd_slam::msg::OdometryWithQuality_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__pseudo_rgbd_slam__msg__OdometryWithQuality
    std::shared_ptr<pseudo_rgbd_slam::msg::OdometryWithQuality_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__pseudo_rgbd_slam__msg__OdometryWithQuality
    std::shared_ptr<pseudo_rgbd_slam::msg::OdometryWithQuality_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const OdometryWithQuality_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->odometry != other.odometry) {
      return false;
    }
    if (this->tracking_quality != other.tracking_quality) {
      return false;
    }
    if (this->num_tracked_features != other.num_tracked_features) {
      return false;
    }
    if (this->num_keyframes != other.num_keyframes) {
      return false;
    }
    if (this->imu_available != other.imu_available) {
      return false;
    }
    if (this->imu_gyro_bias_x != other.imu_gyro_bias_x) {
      return false;
    }
    if (this->imu_gyro_bias_y != other.imu_gyro_bias_y) {
      return false;
    }
    if (this->imu_gyro_bias_z != other.imu_gyro_bias_z) {
      return false;
    }
    if (this->scale_initialized != other.scale_initialized) {
      return false;
    }
    if (this->scale_factor != other.scale_factor) {
      return false;
    }
    return true;
  }
  bool operator!=(const OdometryWithQuality_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct OdometryWithQuality_

// alias to use template instance with default allocator
using OdometryWithQuality =
  pseudo_rgbd_slam::msg::OdometryWithQuality_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace pseudo_rgbd_slam

#endif  // PSEUDO_RGBD_SLAM__MSG__DETAIL__ODOMETRY_WITH_QUALITY__STRUCT_HPP_
