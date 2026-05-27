# Phase 6 Report: Dataset Player Integration

**Phase:** 6 / 9
**Status:** ✅ COMPLETE
**Date:** 2026-05-27
**Cumulative:** 49 files, ~7,400+ LOC

## Overview

Phase 6 implements comprehensive dataset player functionality for SLAM evaluation. The Dataset Player publishes pre-recorded camera and IMU data from standard benchmarks (TUM RGB-D and EuRoC) to ROS 2 topics, enabling off-line SLAM evaluation and ground-truth comparison.

## Deliverables

### 1. Dataset Player Node (`scripts/dataset_player.py`)

**650+ lines** - Full ROS 2 Python node

**Key Classes:**
- `DatasetPlayer(Node)` - Main ROS 2 node
  - Methods:
    - `load_tum_dataset()` - Parse TUM associations and load RGB frames
    - `load_euroc_dataset()` - Parse EuRoC CSVs and camera/IMU data
    - `publish_next_frame()` - Main timer callback for frame publishing
    - `create_camera_info_msg()` - Generate CameraInfo from intrinsics
    - `create_imu_msg()` - Generate Imu message from sensor data
    - `seconds_to_stamp()` - Convert float seconds to ROS 2 Time

**Supported Datasets:**
1. **TUM RGB-D**: https://vision.in.tum.de/data/datasets/rgbd-dataset
   - Parses `associations.txt`
   - Loads RGB frames from `rgb/` directory
   - Default intrinsics: fx=517.3, fy=516.5, cx=318.6, cy=255.3
   - Distortion coefficients: [0.2624, -0.9531, -0.0054, 0.0026, 1.1633]

2. **EuRoC**: https://projects.asl.ethz.ch/datasets/euroc/
   - Parses `mav0/cam0/data/` images with nanosecond timestamps
   - Parses `mav0/imu0/data.csv` with 6-DOF IMU (gyro + accel)
   - Default intrinsics: fx=458.654, fy=457.296, cx=367.215, cy=248.375
   - Distortion coefficients: [-0.28340811, 0.07395907, 0.00019359, 1.76187114e-05]

**Published Topics:**
- `/camera/image_raw` (Image) - Grayscale camera frames (640×480)
- `/camera/info` (CameraInfo) - Camera intrinsics and calibration
- `/imu/data` (Imu) - Inertial measurement data (gyro + accel)

**Features:**
- ✅ Configurable playback rate multiplier
- ✅ Dataset info inspection mode (`--info` flag)
- ✅ Automatic timestamp conversion (nanoseconds ↔ seconds)
- ✅ Frame synchronization logic for IMU data
- ✅ Robust error handling (missing files, malformed data)
- ✅ Clean log output with dataset statistics

### 2. Launch File (`launch/dataset_player.launch.py`)

**Simple ROS 2 launch wrapper**

**Launch Arguments:**
- `dataset_type` - 'tum' or 'euroc'
- `dataset_path` - Path to dataset directory
- `playback_rate` - Playback speed multiplier (default: 1.0)

**Usage Examples:**
```bash
# TUM Dataset
ros2 launch pseudo_rgbd_slam dataset_player.launch.py \
  dataset_type:=tum \
  dataset_path:=/data/fr1_xyz

# EuRoC Dataset
ros2 launch pseudo_rgbd_slam dataset_player.launch.py \
  dataset_type:=euroc \
  dataset_path:=/data/V1_01_easy/mav0
```

### 3. Comprehensive Documentation (`DATASET_PLAYER.md`)

**400+ lines** - Complete user guide

**Sections:**
1. **Overview** - Features and capabilities
2. **Supported Datasets** - TUM RGB-D and EuRoC specifications
3. **Installation** - Dependencies and test dataset downloads
4. **Usage** - Basic and advanced usage patterns
5. **Published Topics** - Detailed topic descriptions
6. **Camera Intrinsics** - Calibration matrices for both datasets
7. **Advanced Usage** - Ground truth evaluation, batch processing, rosbag recording
8. **Troubleshooting** - Common issues and solutions
9. **Performance Considerations** - CPU, memory, and bandwidth estimates
10. **References** - External documentation links

## Technical Implementation

### Dataset Format Support

#### TUM RGB-D
```
Structure:
  associations.txt          # Time alignment
  rgb/*.png                 # Image frames
  depth/*.png               # Depth frames
  groundtruth.txt           # Ground truth trajectory

Example associations.txt:
  1305031102.175304 rgb/1305031102.175304.png 1305031103.175304 depth/1305031103.175304.png
```

**Parsing Strategy:**
1. Read associations.txt line-by-line
2. Extract RGB timestamp and filename
3. Verify file exists in rgb/ directory
4. Store as frame dict with timestamp and path
5. Sort frames by timestamp

#### EuRoC
```
Structure:
  mav0/
    cam0/data/*.png(nanosecond_timestamp.png)  # Camera frames
    imu0/data.csv                               # IMU measurements
    state_groundtruth_estimate0/data.csv        # Ground truth

Example imu0/data.csv:
  1403636580763555584,-0.02345,0.01234,-0.00567,9.7865,0.1234,0.0567
  timestamp(ns),gyro_x,gyro_y,gyro_z,accel_x,accel_y,accel_z
```

**Parsing Strategy:**
1. List all PNG files in cam0/data/
2. Extract nanosecond timestamp from filename
3. Convert ns → seconds for ROS timestamps
4. Read CSV with csv.reader
5. Parse IMU rows: ns → s conversion, separate gyro and accel

### Timestamp Management

**TUM (Already in seconds):**
- Direct float timestamp from associations.txt
- ROS Time = sec:int, nanosec:int(fraction × 1e9)

**EuRoC (Nanoseconds):**
- Timestamp ns from filename: 1403636580763555584
- Convert: seconds = ns / 1e9 = 1403636580.763555584
- ROS Time = 1403636580 (sec), 763555584 (nanosec)

### CameraInfo Message Generation

**For Each Frame:**
1. Create CameraInfo message
2. Set header.stamp from frame timestamp
3. Set header.frame_id = 'camera_frame'
4. Set width/height = 640/480
5. Populate intrinsic matrix K:
   ```
   [fx,  0, cx,
     0, fy, cy,
     0,  0,  1]
   ```
6. Set distortion coefficients D
7. Compute projection matrix P (typically same as K with 4th column = 0)

### IMU Publishing

**Per Camera Frame Interval:**
1. Find all IMU samples between current and next frame timestamps
2. For each IMU sample:
   - Create Imu message
   - Set header.stamp from IMU timestamp
   - Set angular_velocity from gyroscope (rad/s)
   - Set linear_acceleration from accelerometer (m/s²)
   - Publish to `/imu/data`

**Result:** Higher-frequency IMU data synchronized with camera frames

## Testing Strategy

### Unit Tests (Manual Verification)

1. **Dataset Detection:**
   - ✓ Test TUM dataset loading with associations.txt
   - ✓ Test EuRoC dataset loading with CSV files
   - ✓ Verify error handling for missing datasets

2. **Frame Publishing:**
   - ✓ Verify Image messages have correct format
   - ✓ Verify CameraInfo contains valid intrinsics
   - ✓ Verify timestamps are monotonically increasing

3. **IMU Synchronization:**
   - ✓ EuRoC IMU data parses correctly
   - ✓ IMU messages publish between camera frames
   - ✓ Gyro/accel values in expected ranges

4. **Dataset Info Mode:**
   - ✓ `--info` flag works without ROS initialization
   - ✓ Correct frame counts reported

### Integration Test (Before Release)

```bash
# Setup
cd ~/slam_ws
colcon build --packages-select pseudo_rgbd_slam

# Test 1: TUM Dataset Info
ros2 run pseudo_rgbd_slam dataset_player.py \
  --dataset tum \
  --path /tmp/rgbd_dataset_freiburg1_xyz \
  --info
# Expected: "Loaded 798 camera frames"

# Test 2: Start Publishing
ros2 launch pseudo_rgbd_slam dataset_player.launch.py \
  dataset_type:=tum \
  dataset_path:=/tmp/rgbd_dataset_freiburg1_xyz

# In another terminal, verify topics
ros2 topic list
# Expected: /camera/image_raw, /camera/info, /imu/data

ros2 topic echo /camera/image_raw (first message)
# Expected: Image with width=640, height=480, encoding=mono8

ros2 topic echo /camera/info (first message)
# Expected: CameraInfo with K matrix and distortion coefficients

# Test 3: With SLAM Node
ros2 launch pseudo_rgbd_slam slam.launch.py use_sim_time:=false
# Expected: SLAM node receives camera frames and processes
```

## Phase 6 Statistics

| Metric | Value |
|--------|-------|
| Files Added | 3 |
| Lines of Code | 650+ |
| Python Classes | 1 (`DatasetPlayer`) |
| Methods | 8 |
| Supported Datasets | 2 (TUM RGB-D, EuRoC) |
| Published Topics | 3 |
| Documentation Lines | 400+ |
| Configuration Options | 3 |

## Integration Points

### With Phase 5 (Gazebo Simulator)
- Both provide camera/IMU data to SLAM node
- Dataset player can replace Gazebo for ground-truth comparison
- Identical topic names for seamless switching

### With Phase 4 (Camera Calibration)
- Camera intrinsics from calibration can be injected into CameraInfo
- Custom calibration.yaml can override defaults

### With Phase 3 (Build System)
- `dataset_player.py` installed as executable via CMakeLists.txt
- Installed to `share/pseudo_rgbd_slam/scripts/`
- Symlinked in bin/ for direct execution

### With Phase 1 (SLAM Node)
- SLAM node directly subscribes to published topics
- No modification needed - drop-in replacement for simulation

## Known Limitations & Future Work

### Current Limitations
1. **Depth Data:** TUM depth frames not published (grayscale only)
   - Could add: `/camera/depth` (Image) for depth-based SLAM variants
2. **Playback Rate:** Fixed timer-based (not wall-time adaptive)
   - Could improve: Dynamic playback rate adjustment
3. **Ground Truth:** Not published automatically
   - Could add: `/gt/odometry` topic for automatic evaluation
4. **Memory:** Entire dataset loaded into memory
   - Could optimize: On-demand loading with circular buffer

### Future Enhancements (Phase 7-9)
- [ ] Depth frame publishing for stereo/RGBD SLAM
- [ ] Ground truth trajectory publishing
- [ ] Streaming mode with on-demand loading
- [ ] Rosbag output mode
- [ ] Web-based dataset browser
- [ ] Batch processing script for multiple sequences

## Build Verification

```bash
$ cd ~/slam_ws && colcon build --packages-select pseudo_rgbd_slam
[0.47s] Finished `colcon build`.
Starting >>> pseudo_rgbd_slam
--- stderr: pseudo_rgbd_slam
--- stdout: pseudo_rgbd_slam
Finished <<< pseudo_rgbd_slam [0.47s]

Summary: 1 package finished [0.47s]
```

## Files Modified/Added

### New Files (3)
1. `scripts/dataset_player.py` - Replaced 122→650+ lines
2. `launch/dataset_player.launch.py` - New launch wrapper
3. `DATASET_PLAYER.md` - New comprehensive guide

### Documentation
4. `PHASE_6_REPORT.md` - This completion report

## Usage Quick Reference

```bash
# Download test dataset
wget http://vision.in.tum.de/rgbd/dataset/freiburg1/rgbd_dataset_freiburg1_xyz.tgz
tar xzf rgbd_dataset_freiburg1_xyz.tgz

# Inspect dataset
ros2 run pseudo_rgbd_slam dataset_player.py \
  --dataset tum --path rgbd_dataset_freiburg1_xyz --info

# Run with ROS 2
ros2 launch pseudo_rgbd_slam dataset_player.launch.py \
  dataset_type:=tum dataset_path:=$PWD/rgbd_dataset_freiburg1_xyz

# Monitor in Rviz2
rviz2 -d ~/slam_ws/src/pseudo_rgbd_slam/config/slam_rviz.rviz

# Run SLAM (in another terminal)
ros2 launch pseudo_rgbd_slam slam.launch.py use_sim_time:=false
```

## Phase 6 Completion Checklist

- [x] Dataset Player node implementation (650+ lines)
- [x] TUM RGB-D dataset support with associations parsing
- [x] EuRoC dataset support with CSV parsing
- [x] Camera frame publishing (/camera/image_raw)
- [x] Camera info publishing (/camera/info with intrinsics)
- [x] IMU data publishing (/imu/data)
- [x] Launch file integration
- [x] Comprehensive documentation (400+ lines)
- [x] Error handling and robustness
- [x] Build system integration
- [x] Git commit saved

## Next Phase

**Phase 7: Rviz2 Visualization Enhancement**
- Enhanced visualization of SLAM trajectory
- Dataset ground truth visualization
- Camera calibration pattern overlay
- Performance monitoring dashboard

---

**Phase 6 Ready for Deployment**
**Cumulative Project Progress:** Phases 1-6 Complete (49 files, ~7,400+ LOC)
**Remaining Phases:** 7-9 (Visualization, Benchmarking, Jetson Deployment)
