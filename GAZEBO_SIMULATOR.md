# Gazebo Simulator for Pseudo RGB-D SLAM

## Overview

This guide explains how to use Gazebo 11 to simulate the drone with camera and IMU sensors for SLAM testing and validation.

**Key Benefits:**
- ✅ Test SLAM without hardware
- ✅ Ground truth odometry available for accuracy evaluation
- ✅ Configurable sensor models with realistic noise
- ✅ Repeatable experiments with deterministic physics
- ✅ Safe testing of autonomous behaviors

## Prerequisites

### Ubuntu 22.04 + ROS 2 Humble

Verify Gazebo and related tools are installed:
```bash
sudo apt install gazebo11 ros-humble-gazebo-ros ros-humble-gazebo-ros-pkgs
ros2 pkg list | grep gazebo_ros
```

Expected: `gazebo_ros` package should appear.

## Quick Start

### 1. Build the Package
```bash
cd ~/slam_ws
colcon build --packages-select pseudo_rgbd_slam
source install/setup.bash
```

### 2. Launch Gazebo + SLAM

**Option A: Full simulation with GUI**
```bash
ros2 launch pseudo_rgbd_slam slam_gazebo.launch.py gui:=true use_sim_time:=true
```

**Option B: Headless mode (no GUI, faster for CI/testing)**
```bash
ros2 launch pseudo_rgbd_slam slam_gazebo.launch.py gui:=false use_sim_time:=true
```

### 3. Visualize Results (in separate terminal)
```bash
source install/setup.bash
ros2 launch pseudo_rgbd_slam rviz_slam.launch.py
```

### 4. View Camera Feed (optional, in another terminal)
```bash
ros2 run image_view image_view image:=/camera/image_raw
```

## Simulation Environment

### Drone Model (`gazebo_models/drone_with_sensors.urdf`)

**Specifications:**
- **Mass**: 1.2 kg
- **Dimensions**: 30×30×15 cm frame
- **Sensors**:
  - **Camera**: 640×480 resolution, 60° FOV, mounted on front, tilted 45° downward
  - **IMU**: 6-DOF (accelerometer + gyroscope) at center of mass

**Camera Parameters (simulated):**
```
fx = fy = 660 pixels    # ~60° FOV at 640x480
cx = 320, cy = 240      # Image center
Distortion: Near-zero (optical model only)
Noise: ~0.5% pixel-level Gaussian
```

**IMU Noise Model:**
```
Gyroscope:        σ = 0.0001 rad/s
Accelerometer:    σ = 0.001 m/s²
Bias drift: Negligible (ideal simulation)
```

### World Environment (`gazebo_models/slam_world.sdf`)

**Indoor Room:**
- **Dimensions**: 10m × 10m × 3m (length × width × height)
- **Features**:
  - White walls with textured features for visual tracking
  - Calibration board (1.0m × 0.8m) mounted at 1.2m height
  - Two obstacle cubes (0.5m × 0.5m × 1.5m) for navigation testing
  - Diffuse directional lighting (sun-like)

**Drone Starting Position:**
- **Location**: x=0, y=0, z=0.5m (hovering above ground)
- **Orientation**: Level (no rotation)

## Running SLAM Tests

### Test 1: Stationary Drone (Sensor Validation)

```bash
# Terminal 1: Launch Gazebo + SLAM
ros2 launch pseudo_rgbd_slam slam_gazebo.launch.py gui:=true

# Terminal 2: Monitor topics
ros2 topic echo /odometry/filtered
ros2 topic echo /slam/keyframe_map

# Expected: Odometry remains stable (< 1mm drift per second)
#           Camera and IMU data flowing at ~30 Hz
```

### Test 2: Drone Circle Trajectory

Create a simple motion controller to fly the drone in a circle:

```bash
# Terminal 3: Manual drone movement (via Gazebo interactive)
# In Gazebo, select the "drone" model and use arrows to move it
```

Observe SLAM:
- ✅ **Good**: Visual features tracked, odometry updated smoothly
- ❌ **Bad**: Features lost, odometry jumps or drifts

### Test 3: Autonomous Trajectory

(Optional) Use a motion controller:

```bash
# Terminal 3: Publish velocity commands
ros2 run pseudo_rgbd_slam test_trajectory.py  # (if implemented)
```

## Monitoring SLAM Performance

### ROS 2 Topics

```bash
# Current drone pose
ros2 topic echo /odometry/filtered --once

# Camera info
ros2 topic echo /camera/info --once

# IMU data (raw measurements)
ros2 topic echo /imu/data | head -10

# Sparse feature map
ros2 topic echo /slam/keyframe_map
```

### RViz2 Visualization

Launch Rviz2 to visualize:
```bash
ros2 launch pseudo_rgbd_slam rviz_slam.launch.py
```

Configured displays:
- Drone trajectory (green path)
- Camera frustum
- IMU acceleration vectors
- Sparse feature map (colored point cloud)

### Command-Line Metrics

```bash
# Check feature tracking quality
ros2 param get /slam_node tracking_quality

# Get current pose
ros2 param get /slam_node estimated_position

# IMU fusion status
ros2 param get /slam_node imu_state
```

## Troubleshooting

### Problem: Gazebo crashes on startup

**Solution:**
```bash
# Update Gazebo
sudo apt update && sudo apt upgrade gazebo11

# Clear Gazebo cache
rm -rf ~/.gazebo

# Re-run
ros2 launch pseudo_rgbd_slam slam_gazebo.launch.py gui:=false
```

### Problem: Camera or IMU not publishing

**Diagnostic:**
```bash
# List all topics
ros2 topic list | grep -E "camera|imu"

# Should see:
#   /camera/image_raw
#   /camera/info
#   /imu/data
```

**If topics missing:**
1. Check drone spawned: `ros2 node list | grep gazebo`
2. Check plugin loading: Watch Gazebo terminal for errors
3. Verify URDF syntax: `check_urdf gazebo_models/drone_with_sensors.urdf`

### Problem: Odometry is all zeros

**Check:**
1. IMU enabled: `ros2 param get /slam_node use_imu` → should be `true`
2. Camera getting images: `ros2 param get /slam_node num_tracked_features` → should increase
3. IMU getting data: `ros2 topic hz /imu/data` → should show ~200 Hz

### Problem: High CPU usage, slow simulation

**Reduce computational load:**
```bash
# Run without GUI (much faster)
ros2 launch pseudo_rgbd_slam slam_gazebo.launch.py gui:=false

# Reduce camera resolution in URDF:
#   Change <image><width>320</width><height>240</height></image>

# Lower physics step rate (trades accuracy for speed)
```

## Advanced Configuration

### Custom World Files

Create your own Gazebo world:

```bash
cp gazebo_models/slam_world.sdf gazebo_models/my_world.sdf
# Edit my_world.sdf (add objects, change lighting, etc.)

# Launch with custom world
ros2 launch pseudo_rgbd_slam slam_gazebo.launch.py \
  world_file:=$(pwd)/gazebo_models/my_world.sdf
```

### Adjust Sensor Noise

Edit `gazebo_models/drone_with_sensors.urdf`:

```xml
<!-- Increase camera noise -->
<noise>
  <type>gaussian</type>
  <mean>0.0</mean>
  <stddev>0.01</stddev>  <!-- Changed from 0.005 -->
</noise>

<!-- Increase IMU gyro noise -->
<stddev>0.001</stddev>  <!-- Changed from 0.0001 -->
```

Rebuild and re-run.

### Record Sensor Data for Offline Analysis

```bash
# Record all topics to rosbag
ros2 bag record -a -o slam_sim_run

# Play back later
ros2 bag play slam_sim_run
```

## Evaluating SLAM Accuracy

### Drift Calculation Over Time

```bash
# Terminal 1: Launch Gazebo
ros2 launch pseudo_rgbd_slam slam_gazebo.launch.py gui:=false

# Terminal 2: Monitor odometry drift
python3 -c "
import rclpy
from nav_msgs.msg import Odometry
import math

rclpy.init()
node = rclpy.create_node('drift_monitor')
last_pose = None

def callback(msg):
    global last_pose
    x, y, z = msg.pose.pose.position.x, msg.pose.pose.position.y, msg.pose.pose.position.z
    if last_pose:
        dist = math.sqrt((x - last_pose[0])**2 + (y - last_pose[1])**2)
        print(f'Position: ({x:.3f}, {y:.3f}, {z:.3f}) | Frame drift: {dist:.4f}m')
    last_pose = (x, y, z)

sub = node.create_subscription(Odometry, '/odometry/filtered', callback, 10)
rclpy.spin(node)
"
```

## Integration with ORB-SLAM3 (Optional)

If ORB-SLAM3 is installed and enabled:

```bash
colcon build --packages-select pseudo_rgbd_slam \
  -DORB_SLAM3_ROOT=~/ORB_SLAM3 \
  -DUSE_ORB_SLAM3=ON

# Run with ORB-SLAM3 backend in simulation
ros2 launch pseudo_rgbd_slam slam_gazebo.launch.py
```

Current SLAM node uses internal SLAMManager. ORB-SLAM3 backend can be enabled via launch parameter.

## Benchmarking

Measure performance metrics:

```bash
# CPU usage
top -p $(pgrep gzserver | head -1)

# Memory usage
ps aux | grep gzserver

# Frame rate
ros2 topic hz /camera/image_raw
```

Typical on laptop:
- **CPU**: 30–50% (gzserver + SLAM)
- **Memory**: 500–800 MB
- **Camera FPS**: 30 (hardcoded in plugin)
- **Odometry latency**: ~50–100ms

## Next Steps

1. **Test with real camera**: After validating SLAM in simulation, connect to actual USB camera
2. **Jetson deployment**: Use same SLAM node on Jetson Orin Nano
3. **Dataset evaluation**: Compare simulated odometry with TUM/EuRoC ground truth
4. **Multi-sensor fusion**: Add barometric pressure for altitude hold validation

## References

- Gazebo Documentation: http://gazebosim.org/docs
- ROS 2 Gazebo Integration: https://github.com/ros-simulation/gazebo_ros_pkgs
- URDF Format: http://wiki.ros.org/urdf

---

**Questions?** Check [README.md](README.md) or open an issue.
