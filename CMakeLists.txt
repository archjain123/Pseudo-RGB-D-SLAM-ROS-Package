cmake_minimum_required(VERSION 3.16)
project(pseudo_rgbd_slam)

# Require C++17 for ROS 2 Humble
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -O3")

# For development: add debug symbols
if(CMAKE_BUILD_TYPE MATCHES Debug)
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -O0")
endif()

# Find ROS 2 packages
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_components REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(image_transport REQUIRED)
find_package(camera_info_manager REQUIRED)
find_package(rosidl_default_generators REQUIRED)

# Find external dependencies
find_package(OpenCV REQUIRED)
find_package(Eigen3 REQUIRED)

# Optional: CUDA support (for Jetson deployment)
if(ENABLE_CUDA)
  enable_language(CUDA)
  find_package(CUDA REQUIRED)
  message(STATUS "CUDA support enabled")
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DENABLE_CUDA")
else()
  message(STATUS "Building without CUDA (CPU mode)")
endif()

# Generate ROS 2 custom message types
set(msg_files
  "msg/OdometryWithQuality.msg"
)

rosidl_generate_interfaces(${PROJECT_NAME}
  ${msg_files}
  DEPENDENCIES std_msgs geometry_msgs nav_msgs
)

# Include directories
include_directories(
  include
  ${OPENCV_INCLUDE_DIRS}
  ${EIGEN3_INCLUDE_DIR}
)

# Main SLAM library sources
set(SLAM_SOURCES
  src/slam_manager.cpp
  src/imu_fusion.cpp
  src/scale_recovery.cpp
)

# Add main SLAM node
add_executable(slam_node src/slam_node.cpp ${SLAM_SOURCES})
ament_target_dependencies(slam_node
  rclcpp
  rclcpp_components
  sensor_msgs
  nav_msgs
  geometry_msgs
  std_msgs
  tf2
  tf2_ros
  tf2_geometry_msgs
  cv_bridge
  image_transport
  camera_info_manager
  OpenCV
  Eigen3
)
target_link_libraries(slam_node
  ${OpenCV_LIBS}
  Eigen3::Eigen
)

# Add camera driver node
add_executable(camera_driver_node src/camera_driver_node.cpp)
ament_target_dependencies(camera_driver_node
  rclcpp
  rclcpp_components
  sensor_msgs
  cv_bridge
  image_transport
  camera_info_manager
  OpenCV
)
target_link_libraries(camera_driver_node ${OpenCV_LIBS})

# Add IMU fusion node
add_executable(imu_node src/imu_node.cpp ${SLAM_SOURCES})
ament_target_dependencies(imu_node
  rclcpp
  rclcpp_components
  sensor_msgs
  nav_msgs
  geometry_msgs
  std_msgs
  Eigen3
)
target_link_libraries(imu_node Eigen3::Eigen)

# Install executables
install(TARGETS
  slam_node
  camera_driver_node
  imu_node
  DESTINATION lib/${PROJECT_NAME}
)

# Install launch files
install(DIRECTORY launch/
  DESTINATION share/${PROJECT_NAME}/launch
)

# Install config files
install(DIRECTORY config/
  DESTINATION share/${PROJECT_NAME}/config
)

# Install scripts
install(DIRECTORY scripts/
  DESTINATION lib/${PROJECT_NAME}/scripts
  PERMISSIONS OWNER_EXECUTE OWNER_READ OWNER_WRITE GROUP_EXECUTE GROUP_READ
)

# Install gazebo models
install(DIRECTORY gazebo_models/
  DESTINATION share/${PROJECT_NAME}/gazebo_models
)

# Install custom messages
rosidl_target_interfaces(slam_node ${PROJECT_NAME} rosidl_typesupport_cpp)
rosidl_target_interfaces(imu_node ${PROJECT_NAME} rosidl_typesupport_cpp)

# Testing
if(BUILD_TESTING)
  find_package(ament_cmake_gtest REQUIRED)
  
  # Test: IMU-camera synchronization
  ament_add_gtest(test_sync test/test_sync.cpp ${SLAM_SOURCES})
  ament_target_dependencies(test_sync
    rclcpp
    sensor_msgs
    Eigen3
  )
  target_link_libraries(test_sync Eigen3::Eigen)
  
  # Test: IMU fusion correctness
  ament_add_gtest(test_imu_fusion test/test_imu_fusion.cpp ${SLAM_SOURCES})
  ament_target_dependencies(test_imu_fusion
    rclcpp
    sensor_msgs
    Eigen3
  )
  target_link_libraries(test_imu_fusion Eigen3::Eigen)
  
  # Benchmark: latency and CPU profiling
  add_executable(benchmark_laptop test/benchmark_laptop.cpp ${SLAM_SOURCES})
  ament_target_dependencies(benchmark_laptop
    rclcpp
    sensor_msgs
    OpenCV
    Eigen3
  )
  target_link_libraries(benchmark_laptop ${OpenCV_LIBS} Eigen3::Eigen)
  
  install(TARGETS benchmark_laptop
    DESTINATION lib/${PROJECT_NAME}
  )
endif()

# Add all changes to exports for downstream packages
ament_package()
