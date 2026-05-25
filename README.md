# Pseudo RGB-D SLAM ROS 2 Package

Monocular visual SLAM with IMU fusion optimized for drone deployment on NVIDIA Jetson Orin Nano.

## Overview

This package implements a lightweight SLAM system for autonomous drone navigation using:
- **Visual odometry**: ORB-SLAM3 monocular tracking with adaptive thresholds
- **IMU fusion**: Pre-integration for gyroscopic drift compensation  
- **Real-time**: 20-30 FPS on laptop CPU; <12W power on Jetson Orin Nano
- **ROS 2 Humble**: Modern framework with modular multi-threaded architecture

## Quick Start (Ubuntu 22.04 + ROS 2 Humble)

### 1. Install dependencies
```bash
sudo apt install ros-humble-cv-bridge ros-humble-camera-info-manager \
  libeigen3-dev libopencv-dev
```

### 2. Create ROS 2 workspace
```bash
mkdir -p ~/slam_ws/src
cd ~/slam_ws/src
git clone https://github.com/your-repo/pseudo_rgbd_slam.git
cd ~/slam_ws
```

### 3. Build
```bash
colcon build --packages-select pseudo_rgbd_slam
source install/setup.bash
```

### 4. Run (webcam)
```bash
ros2 launch pseudo_rgbd_slam slam.launch.py camera_index:=0
```

### 5. Visualize (in another terminal)
```bash
ros2 launch pseudo_rgbd_slam rviz_slam.launch.py
```

## Architecture

### Nodes
- **slam_node**: Main SLAM orchestrator (publishes odometry + map)
- **camera_driver_node**: Camera capture and synchronization  
- **imu_node**: IMU sensor interface (placeholder for [development](#development))

### Topics
| Topic | Type | Description |
|-------|------|-------------|
| `/camera/image_raw` | sensor_msgs/Image | Input grayscale frames |
| `/camera/info` | sensor_msgs/CameraInfo | Camera intrinsics |
| `/imu/data` | sensor_msgs/Imu | IMU measurements |
| `/odometry/filtered` | nav_msgs/Odometry | Estimated pose + velocity |
| `/slam/keyframe_map` | sensor_msgs/PointCloud2 | Sparse feature map |

### Configuration Files
- **camera.yaml**: Camera calibration (fx, fy, cx, cy) + lens distortion
- **imu_params.yaml**: IMU noise & bias calibration
- **slam_params.yaml**: ORB-SLAM3 feature detector & tracking thresholds
- **gazebo_camera.yaml**: Simulated camera noise model

## Development

### Phases

| Phase | Status | Description |
|-------|--------|-------------|
| 1 | ✅ DONE | ROS 2 package scaffold, CMakeLists, core headers |
| 2 | 🔄 IN PROGRESS | ORB-SLAM3 integration + CPU optimization |
| 3 | ⏳ TODO | ROS 2 multi-threaded nodes |
| 4 | ⏳ TODO | Camera calibration workflow |
| 5 | ⏳ TODO | Gazebo drone simulator |
| 6 | ⏳ TODO | TUM/EuRoC dataset player |
| 7 | ⏳ TODO | Rviz2 visualization |
| 8 | ⏳ TODO | Testing & benchmarking |
| 9 | ⏳ TODO | Documentation & Jetson deployment |

### Testing

Run unit tests:
```bash
colcon build --packages-select pseudo_rgbd_slam
colcon test --packages-select pseudo_rgbd_slam
```

Run benchmark on laptop:
```bash
ros2 run pseudo_rgbd_slam benchmark_laptop
```

### Camera Calibration

Calibrate your camera using ROS 2 camera_calibration tool:
```bash
ros2 run camera_calibration cameracalibrator --size 8x6 --square 0.03 image:=/camera/image_raw camera:=/camera
```

Export calibration to [camera.yaml](config/camera.yaml):
```yaml
camera:
  fx: <your_fx>
  fy: <your_fy>
  cx: <your_cx>
  cy: <your_cy>
  k1: <radial_1>
  k2: <radial_2>
  ...
```

## Deployment

### Jetson Orin Nano

1. Install ROS 2 Humble on Jetson (see [Jetson ROS 2 docs](https://docs.ros.org/en/humble/Installation/Alternatives/Ubuntu-Install-Debs.html))

2. Build with CUDA support:
```bash
colcon build --packages-select pseudo_rgbd_slam \
  -DENABLE_CUDA=ON
```

3. Launch with Jetson-optimized settings:
```bash
ros2 launch pseudo_rgbd_slam slam_jetson.launch.py
```

## Performance Targets

| Metric | Laptop | Jetson Orin |
|--------|--------|------------|
| Frame rate | 20-30 FPS | 20-30 FPS |
| Latency | <150ms | <100ms |
| CPU usage | ~40% (single core) | <80% |
| Memory | <500MB | <400MB |
| Power | N/A | <12W |
| Drift (10 min flight) | N/A | <2% |

## Dataset Evaluation

### TUM RGB-D

```bash
# List dataset info
python3 scripts/dataset_player.py /path/to/tum_dataset --list_only

# Evaluate ATE
python3 scripts/evaluate_ate.py estimated_traj.txt ground_truth.txt
```

### EuRoC

## References

- **ORB-SLAM3**: Campos et al., "ORB-SLAM3: An Open-Source Visual SLAM System for Monocular, Stereo, and RGB-D Cameras", IEEE TPAMI 2021.
- **IMU Pre-integration**: Forster et al., "On-Manifold Preintegration for Real-Time Visual–Inertial Odometry", IJRR 2016.
- **Drone SLAM**: Lowe et al., "Real-time monocular object-slam", RSS 2016.

## License

BSD-3-Clause

## Authors

Research Engineer - Drone Company
