# Pseudo RGB-D SLAM ROS 2 Package

Pseudo RGB-D SLAM is a ROS 2 Humble package for monocular visual SLAM with optional IMU fusion, dataset playback, Gazebo simulation, RViz visualization, and Jetson-oriented deployment workflows.

## What This Repository Includes

- `slam_node` for core SLAM estimation and odometry publishing
- `camera_driver_node` for webcam capture
- `imu_node` for IMU-side processing
- ORB-SLAM3 integration hooks with a fallback internal SLAM manager
- Dataset playback utilities for TUM RGB-D and EuRoC data
- Camera calibration scripts based on OpenCV checkerboards
- Gazebo simulation assets for a drone-with-sensors setup
- RViz configuration for trajectory, map, TF, and camera debugging
- Unit tests and a benchmark helper script

## Repository Layout

```text
.
├── config/                Runtime parameters and RViz config
├── gazebo_models/         Drone URDFs, worlds, and calibration pattern
├── include/               Public C++ headers
├── launch/                ROS 2 launch files
├── msg/                   Custom ROS message definitions
├── scripts/               Calibration, dataset, and benchmark utilities
├── src/                   Node and SLAM implementation sources
└── test/                  GTest and benchmark sources
```

## Requirements

- Ubuntu 22.04
- ROS 2 Humble
- C++17 toolchain
- OpenCV 4
- Eigen3
- `cv_bridge`, `image_transport`, `camera_info_manager`
- Optional:
  - ORB-SLAM3 for backend integration
  - Gazebo or Ignition Gazebo for simulation
  - RViz2 for visualization

Install the common ROS and system dependencies:

```bash
sudo apt update
sudo apt install -y \
  ros-humble-cv-bridge \
  ros-humble-image-transport \
  ros-humble-camera-info-manager \
  ros-humble-tf2-ros \
  ros-humble-tf2-geometry-msgs \
  ros-humble-rviz2 \
  ros-humble-gazebo-ros \
  libopencv-dev \
  libeigen3-dev
```

## Build

```bash
mkdir -p ~/slam_ws/src
cd ~/slam_ws/src
git clone <your-repo-url> pseudo_rgbd_slam
cd ~/slam_ws
source /opt/ros/humble/setup.bash
colcon build --packages-select pseudo_rgbd_slam
source install/setup.bash
```

Build with ORB-SLAM3 enabled if you already have it installed:

```bash
colcon build --packages-select pseudo_rgbd_slam \
  --cmake-args -DUSE_ORB_SLAM3=ON -DORB_SLAM3_ROOT=/path/to/ORB_SLAM3
```

If ORB-SLAM3 is not found, the package falls back to the internal SLAM manager.

## Main Launch Modes

### Webcam

```bash
ros2 launch pseudo_rgbd_slam slam.launch.py camera_index:=0
```

With RViz:

```bash
ros2 launch pseudo_rgbd_slam slam_with_rviz.launch.py source:=camera camera_index:=0
```

Enable IMU fusion when you have an IMU source available:

```bash
ros2 launch pseudo_rgbd_slam slam.launch.py camera_index:=0 use_imu:=true
```

### Gazebo Simulation

Classic Gazebo:

```bash
ros2 launch pseudo_rgbd_slam slam_gazebo.launch.py gui:=true use_sim_time:=true
```

Ignition Gazebo:

```bash
ros2 launch pseudo_rgbd_slam slam_gazebo.launch.py use_ignition:=true gui:=true use_sim_time:=true
```

Combined with RViz:

```bash
ros2 launch pseudo_rgbd_slam slam_with_rviz.launch.py source:=gazebo gui:=true
```

Simulation assets include:

- `gazebo_models/drone_with_sensors.urdf`
- `gazebo_models/drone_camera_frame.urdf`
- `gazebo_models/slam_world.sdf`
- `gazebo_models/gazebo_world.sdf`

### Dataset Playback

Inspect a dataset:

```bash
python3 scripts/dataset_player.py --dataset tum --path /path/to/dataset --info
```

Play TUM RGB-D data:

```bash
python3 scripts/dataset_player.py --dataset tum --path /path/to/tum_dataset --rate 1.0
```

Play EuRoC data:

```bash
python3 scripts/dataset_player.py --dataset euroc --path /path/to/euroc_dataset --rate 1.0
```

Launch SLAM for dataset processing:

```bash
ros2 launch pseudo_rgbd_slam slam_dataset.launch.py dataset_type:=tum dataset_path:=/path/to/dataset
```

Launch RViz separately when needed:

```bash
ros2 launch pseudo_rgbd_slam rviz_slam.launch.py use_sim_time:=true
```

Dataset support summary:

- TUM RGB-D:
  - reads `rgb/` images and `associations.txt`
  - publishes `/camera/image_raw` and `/camera/info`
- EuRoC:
  - reads `mav0/cam0/data/*.png` and `mav0/imu0/data.csv`
  - publishes `/camera/image_raw`, `/camera/info`, and `/imu/data`

## Camera Calibration

Generate a checkerboard pattern:

```bash
python3 scripts/generate_calibration_pattern.py
```

Run live calibration:

```bash
python3 scripts/calibrate_camera.py --camera-index 0 --num-images 20 --output config/camera_calibration.yaml
```

Calibrate from saved images:

```bash
python3 scripts/calibrate_camera.py --image-dir ./calibration_images --output config/camera_calibration.yaml
```

Calibrate from a video file:

```bash
python3 scripts/calibrate_camera.py --video-file calibration_video.mp4 --output config/camera_calibration.yaml
```

Calibration workflow highlights:

- default checkerboard size is `9 x 7` corners
- default square size is `0.025` meters
- output is a YAML file containing camera intrinsics and distortion values
- lower reprojection error is better; values under roughly `1.0` are generally good

## Visualization

RViz config lives at `config/rviz_slam.rviz`.

Launch RViz only:

```bash
ros2 launch pseudo_rgbd_slam rviz_slam.launch.py
```

Useful topics to inspect:

- `/camera/image_raw`
- `/camera/info`
- `/imu/data`
- `/odometry/filtered`
- `/slam/keyframe_map`

## Configuration

Main config files:

- `config/camera.yaml`
- `config/imu_params.yaml`
- `config/slam_params.yaml`
- `config/gazebo_camera.yaml`
- `config/rviz_slam.rviz`

Important runtime parameters used by the launch files include:

- camera intrinsics: `camera_fx`, `camera_fy`, `camera_cx`, `camera_cy`
- image size: `image_width`, `image_height`
- tracking budget: `max_features`
- IMU toggle: `use_imu`
- publish rate: `publish_rate_hz`
- simulation clock: `use_sim_time`

## Testing And Benchmarking

Build and run tests:

```bash
colcon build --packages-select pseudo_rgbd_slam
colcon test --packages-select pseudo_rgbd_slam
colcon test-result --verbose
```

Available test and benchmark sources:

- `test/test_sync.cpp`
- `test/test_imu_fusion.cpp`
- `test/benchmark_laptop.cpp`

Run the compiled benchmark target:

```bash
ros2 run pseudo_rgbd_slam benchmark_laptop
```

Run the Python benchmark suite:

```bash
python3 scripts/benchmark_suite.py --mode laptop
python3 scripts/benchmark_suite.py --mode laptop --dataset tum --path /path/to/dataset
python3 scripts/benchmark_suite.py --mode jetson
```

Trajectory evaluation utilities:

```bash
python3 scripts/evaluate_trajectory.py --help
python3 scripts/evaluate_ate.py --help
```

Typical project targets mentioned across the original docs:

- laptop operation around `20-30 FPS`
- Gazebo camera around `30 Hz`
- Jetson deployment within a low-power envelope

## Jetson Notes

This repository was documented for Jetson Orin Nano deployment. The condensed recommendations are:

- use ROS 2 Humble on Ubuntu 22.04 / JetPack-compatible base system
- prefer a reduced-power operating mode when thermal or battery limits matter
- keep RViz off-device when possible to save CPU and memory
- benchmark with recorded datasets before field use
- verify camera and IMU devices independently before launching the full stack

## ORB-SLAM3 Integration

The package contains:

- `include/pseudo_rgbd_slam/orb_adapter.h`
- `src/orb_adapter.cpp`
- `cmake/FindORB_SLAM3.cmake`
- `scripts/install_orb_slam3.sh`

Use ORB-SLAM3 by building with:

```bash
colcon build --packages-select pseudo_rgbd_slam \
  --cmake-args -DUSE_ORB_SLAM3=ON -DORB_SLAM3_ROOT=/path/to/ORB_SLAM3
```

Without it, the code still builds and uses the internal SLAM path.

## Message Interface

Custom message:

- `msg/OdometryWithQuality.msg`

Core publishers and consumers in the package revolve around:

- camera images
- camera info
- IMU data
- odometry
- sparse map output

## Development Status

The removed phase reports described a completed staged implementation covering:

1. ROS 2 package scaffolding
2. ORB-SLAM3 integration scaffolding
3. Build and test validation
4. Camera calibration workflow
5. Gazebo simulator integration
6. Dataset playback support
7. RViz visualization setup
8. Testing and benchmarking utilities
9. Jetson deployment and system integration

## Quick Checks

List topics:

```bash
ros2 topic list
```

Check camera rate:

```bash
ros2 topic hz /camera/image_raw
```

View one map message:

```bash
ros2 topic echo /slam/keyframe_map -n 1
```

## Notes

- This repository currently includes generated `build/`, `install/`, and `log/` directories in the workspace.
- Some helper scripts are intended to be run directly with `python3 scripts/...`.
- This README replaces the previous phase reports and topic-specific Markdown guides with one condensed reference.
