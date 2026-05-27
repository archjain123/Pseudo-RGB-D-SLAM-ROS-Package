# Camera Calibration Guide for Pseudo RGB-D SLAM

## Overview

This guide provides step-by-step instructions for calibrating the camera used with the Pseudo RGB-D SLAM package. Proper camera calibration is essential for accurate SLAM performance, as it provides the intrinsic parameters (focal length, principal point, and distortion coefficients) needed for correct feature tracking and depth estimation.

## Prerequisites

- OpenCV 4.x installed (included with ROS 2 Humble)
- Python 3.8+ with PyYAML
- A checkerboard pattern (see "Creating a Checkerboard Pattern" section)
- Approximately 5–10 minutes of calibration time

## Creating a Checkerboard Pattern

A standard 9×7 checkerboard (9 corners wide, 7 corners tall) is recommended.

### Option A: Print a Physical Checkerboard

1. Download [this 9×7 checkerboard PDF](https://docs.opencv.org/4.5.4/chessboard_9x7.pdf) or generate one:
   ```python
   import cv2
   import numpy as np
   
   # Create 9x7 checkerboard (square size = 50 pixels in image)
   checkerboard = np.zeros((700, 900), dtype=np.uint8)
   for i in range(9):
       for j in range(7):
           if (i + j) % 2 == 0:
               checkerboard[j*100:(j+1)*100, i*100:(i+1)*100] = 255
   
   cv2.imwrite('checkerboard_9x7.png', checkerboard)
   ```

2. Print the checkerboard on white glossy paper (8.5" × 11" standard size).
3. Mount on a rigid white board or cardboard to prevent bending.

### Option B: Display on Mobile Device

1. Save the checkerboard image to your phone.
2. Use a tablet or second screen to display the pattern in fullscreen.
3. Place the device at various distances and angles during calibration.

## Calibration Procedures

### Method 1: Live Camera Feed (Recommended for First-Time Users)

**Step 1: Position Your Setup**

- Ensure the checkerboard is well-lit (avoid shadows).
- Mount the checkerboard on a vertical stand facing the camera.
- Position the camera ~30 cm away initially.

**Step 2: Run Calibration**

```bash
source /opt/ros/humble/setup.bash
cd ~/slam_ws
source install/setup.bash
python3 src/pseudo_rgbd_slam/scripts/calibrate_camera.py \
  --camera-index 0 \
  --num-images 20 \
  --pattern-size 9 7 \
  --square-size 0.025 \
  --output src/pseudo_rgbd_slam/config/camera_calibration.yaml
```

**Step 3: Capture Images**

- The script will open a window showing the live camera feed.
- Move the checkerboard to different positions:
  - **Front**: Directly in front of the camera
  - **Left/Right**: Tilt the board left and right
  - **Up/Down**: Tilt up and down
  - **Diagonal**: Position at corners of the image
  - **Near/Far**: Vary distance from camera
- When you see "Pattern found!" (corners highlighted in green), press **SPACE** to capture.
- Capture 15–20 images total. Aim for variety in board position and orientation.
- Press **ESC** to finish.

**Expected Output:**
```
✓ Calibration successful!
  Mean reprojection error: 0.45 pixels
  Focal length (fx, fy): 618.32, 618.95
  Principal point (cx, cy): 320.12, 239.87
```

### Method 2: Pre-Recorded Image Directory

If you've already captured calibration images:

```bash
python3 src/pseudo_rgbd_slam/scripts/calibrate_camera.py \
  --image-dir ./calibration_images \
  --pattern-size 9 7 \
  --square-size 0.025 \
  --output src/pseudo_rgbd_slam/config/camera_calibration.yaml
```

The script will process all `.jpg` and `.png` files in the directory.

### Method 3: Video File

Extract calibration frames from a pre-recorded video:

```bash
python3 src/pseudo_rgbd_slam/scripts/calibrate_camera.py \
  --video-file calibration_video.mp4 \
  --pattern-size 9 7 \
  --square-size 0.025 \
  --output src/pseudo_rgbd_slam/config/camera_calibration.yaml
```

The script will process every frame and extract valid checkerboards.

## Calibration Parameters

### Input Parameters

| Parameter | Default | Description |
|-----------|---------|-------------|
| `--pattern-size` | `9 7` | Checkerboard size (width, height in corners) |
| `--square-size` | `0.025` | Physical size of each square in meters (25 mm) |

### Output Calibration File

The script generates a `camera_calibration.yaml` with the following structure:

```yaml
camera_matrix:
  fx: 618.32          # Focal length X (pixels)
  fy: 618.95          # Focal length Y (pixels)
  cx: 320.12          # Principal point X (pixels)
  cy: 239.87          # Principal point Y (pixels)

distortion:
  k1: -0.025          # Radial distortion coefficient 1
  k2: 0.012           # Radial distortion coefficient 2
  p1: 0.0001          # Tangential distortion coefficient 1
  p2: -0.0001         # Tangential distortion coefficient 2
  k3: 0.0             # Radial distortion coefficient 3

image_size:
  width: 640
  height: 480

calibration_quality:
  rms_error: 0.45     # Reprojection error (lower is better, <1.0 is good)
  num_images: 20      # Number of images used
```

## Interpreting Results

### Reprojection Error

- **< 0.5 pixels**: Excellent calibration
- **0.5 – 1.0 pixels**: Good calibration
- **1.0 – 2.0 pixels**: Acceptable but consider recalibrating
- **> 2.0 pixels**: Poor calibration; retry with more images or better positioning

If the error is high:
1. Ensure the checkerboard is rigid (no bending)
2. Use more calibration images (25–30)
3. Improve lighting (reduce glare and shadows)
4. Ensure checkerboard squares are accurately printed

### Focal Length (fx, fy)

Typical values for USB webcams:
- **320 × 240 res**: 200–300 pixels
- **640 × 480 res**: 400–550 pixels
- **1280 × 720 res**: 800–1000 pixels

## Using the Calibration

Once calibration is complete, the SLAM node will automatically load the parameters:

### Option 1: Automatic Detection

Place `camera_calibration.yaml` in `config/`:
```bash
cp camera_calibration.yaml src/pseudo_rgbd_slam/config/
```

Launch SLAM normally:
```bash
ros2 launch pseudo_rgbd_slam slam.launch.py camera_index:=0
```

The node will auto-detect and load the calibration.

### Option 2: Explicit Path

Specify calibration file in launch:
```bash
ros2 launch pseudo_rgbd_slam slam.launch.py \
  camera_index:=0 \
  camera_calibration_file:=/path/to/camera_calibration.yaml
```

### Option 3: Verify Loaded Calibration

Check that SLAM node loaded calibration:
```bash
ros2 param get /slam_node camera_info
```

## Troubleshooting

### Problem: "No pattern detected" (red text in window)

**Causes:**
- Checkerboard is poorly lit or has shadows
- Pattern is out of focus
- Pattern size incorrect (mismatch with `--pattern-size`)

**Solutions:**
- Improve lighting (use desk lamp or position near window)
- Adjust camera focus manually (some USB cameras have focus rings)
- Verify checkerboard matches expected size

### Problem: High reprojection error (> 2.0)

**Causes:**
- Checkerboard is bent or wrinkled
- Camera is vibrating during capture
- Calibration images have poor variety

**Solutions:**
- Print on new paper or use a rigid board
- Stabilize the camera with a tripod
- Capture more images (25–30) with greater positional variety

### Problem: Focal length seems unreasonable

**Check:**
- Verify image resolution matches camera output
- Confirm pattern size (9×7 vs 7×9) is correct
- Re-calibrate entire checkerboard, not just partial view

## Jetson-Specific Tips

When deploying on **Jetson Orin Nano**:

1. **Calibrate on the Jetson itself** if possible (uses exact camera)
2. **Or calibrate on laptop, then transfer** if same USB camera used
3. **Store calibration** in a mounted directory for persistence:
   ```bash
   sudo cp camera_calibration.yaml /opt/slam_config/
   ```

## Next Steps

After successful calibration:

1. **Verify in Real-Time**: Run SLAM with camera and check feature tracking
2. **Rectification** (optional): Pre-process images through calibration to undistort
3. **Benchmark**: Run evaluation on TUM/EuRoC datasets to measure accuracy

## References

- OpenCV Camera Calibration: https://docs.opencv.org/4.5.4/d9/df8/tutorial_root.html
- Checkerboard Pattern Generator: https://markhedleystudio.com/blog/checkerboard-generator/
- Camera Calibration Best Practices: https://learnopencv.com/camera-calibration-using-opencv/

---

**Questions?** Check the main [README.md](../README.md) or open an issue on GitHub.
