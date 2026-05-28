#!/usr/bin/env python3
"""
Camera Calibration Script for Pseudo RGB-D SLAM

Uses OpenCV checkerboard calibration to compute camera intrinsics.
Supports both live camera feed and pre-recorded video input.

Usage:
    ros2 run pseudo_rgbd_slam calibrate_camera.py --camera-index 0 --pattern-size 7 9
    ros2 run pseudo_rgbd_slam calibrate_camera.py --video-file calibration_video.mp4 --pattern-size 7 9
    ros2 run pseudo_rgbd_slam calibrate_camera.py --image-dir ./calibration_images --pattern-size 7 9
"""

import argparse
import os
import sys
import cv2
import numpy as np
import yaml
from pathlib import Path


class CameraCalibrator:
    """OpenCV-based camera calibration using checkerboard patterns."""
    
    def __init__(self, pattern_size=(9, 7), square_size=0.025):
        """
        Args:
            pattern_size: (width, height) of checkerboard in corners
            square_size: Physical size of each checkerboard square in meters
        """
        self.pattern_size = pattern_size
        self.square_size = square_size
        self.object_points = []  # 3D object points
        self.image_points = []   # 2D image points
        self.gray_images = []    # Captured grayscale images
        self.img_size = None     # Image dimensions
        
        # Termination criteria for corner refinement
        self.criteria = (
            cv2.TERM_CRITERIA_EPS + cv2.TERM_CRITERIA_MAX_ITER,
            30,
            0.001
        )
    
    def prepare_object_points(self):
        """Create 3D checkerboard corner coordinates."""
        objp = np.zeros(
            (self.pattern_size[0] * self.pattern_size[1], 3),
            dtype=np.float32
        )
        objp[:, :2] = np.mgrid[
            0:self.pattern_size[0],
            0:self.pattern_size[1]
        ].T.reshape(-1, 2)
        objp *= self.square_size
        return objp
    
    def calibrate_from_camera(self, camera_index=0, num_images=20, delay_ms=100):
        """
        Calibrate from live camera feed.
        
        Args:
            camera_index: Camera device index
            num_images: Number of calibration images to capture
            delay_ms: Delay between captures (for stability)
        """
        cap = cv2.VideoCapture(camera_index)
        if not cap.isOpened():
            print(f"Error: Cannot open camera {camera_index}")
            return False
        
        # Set camera resolution
        cap.set(cv2.CAP_PROP_FRAME_WIDTH, 640)
        cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 480)
        
        print(f"\nCapturing {num_images} calibration images from camera {camera_index}...")
        print("Instructions:")
        print("  - Position the checkerboard in different poses")
        print("  - Press 'SPACE' to capture, 'ESC' to quit")
        print("  - Aim for: front, corners, tilted angles")
        print(f"  - Need {num_images} images\n")
        
        captured = 0
        consecutive_fails = 0
        
        while captured < num_images:
            ret, frame = cap.read()
            if not ret:
                print("Error: Failed to read frame")
                break
            
            gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
            
            # Try to find checkerboard
            ret_find, corners = cv2.findChessboardCorners(
                gray,
                self.pattern_size,
                cv2.CALIB_CB_ADAPTIVE_THRESH | cv2.CALIB_CB_FAST_CHECK
            )
            
            # Draw status on frame
            display = frame.copy()
            if ret_find:
                consecutive_fails = 0
                corners_refined = cv2.cornerSubPix(
                    gray,
                    corners,
                    (11, 11),
                    (-1, -1),
                    self.criteria
                )
                cv2.drawChessboardCorners(
                    display,
                    self.pattern_size,
                    corners_refined,
                    ret_find
                )
                status_text = f"Pattern found! Press SPACE to capture ({captured}/{num_images})"
                cv2.putText(
                    display,
                    status_text,
                    (20, 460),
                    cv2.FONT_HERSHEY_SIMPLEX,
                    0.5,
                    (0, 255, 0),
                    2
                )
            else:
                consecutive_fails += 1
                status_text = f"No pattern detected ({consecutive_fails} fails) - Move camera"
                cv2.putText(
                    display,
                    status_text,
                    (20, 460),
                    cv2.FONT_HERSHEY_SIMPLEX,
                    0.5,
                    (0, 0, 255),
                    2
                )
            
            cv2.putText(
                display,
                f"Progress: {captured}/{num_images}",
                (20, 430),
                cv2.FONT_HERSHEY_SIMPLEX,
                0.5,
                (255, 255, 255),
                2
            )
            
            cv2.imshow("Camera Calibration", display)
            
            key = cv2.waitKey(delay_ms) & 0xFF
            if key == 27:  # ESC
                print("Calibration cancelled")
                cap.release()
                cv2.destroyAllWindows()
                return False
            elif key == 32:  # SPACE
                if ret_find:
                    self.image_points.append(corners_refined)
                    self.object_points.append(self.prepare_object_points())
                    self.gray_images.append(gray)
                    self.img_size = gray.shape[::-1]
                    captured += 1
                    print(f"✓ Captured image {captured}/{num_images}")
        
        cap.release()
        cv2.destroyAllWindows()
        return True
    
    def calibrate_from_image_dir(self, image_dir):
        """
        Calibrate from directory of images.
        
        Args:
            image_dir: Directory containing calibration images (*.jpg, *.png)
        """
        image_path = Path(image_dir)
        if not image_path.is_dir():
            print(f"Error: Directory not found: {image_dir}")
            return False
        
        images = list(image_path.glob("*.jpg")) + list(image_path.glob("*.png"))
        if not images:
            print(f"Error: No images found in {image_dir}")
            return False
        
        print(f"\nLoading {len(images)} images from {image_dir}...")
        
        for img_file in sorted(images):
            img = cv2.imread(str(img_file))
            if img is None:
                print(f"Warning: Could not read {img_file}")
                continue
            
            gray = cv2.cvtColor(img, cv2.COLOR_BGR2GRAY)
            
            ret_find, corners = cv2.findChessboardCorners(
                gray,
                self.pattern_size,
                cv2.CALIB_CB_ADAPTIVE_THRESH | cv2.CALIB_CB_FAST_CHECK
            )
            
            if ret_find:
                corners_refined = cv2.cornerSubPix(
                    gray,
                    corners,
                    (11, 11),
                    (-1, -1),
                    self.criteria
                )
                self.image_points.append(corners_refined)
                self.object_points.append(self.prepare_object_points())
                self.gray_images.append(gray)
                self.img_size = gray.shape[::-1]
                print(f"✓ {img_file.name}")
            else:
                print(f"✗ {img_file.name} - No pattern detected")
        
        if not self.image_points:
            print("Error: No valid calibration images found")
            return False
        
        return True
    
    def calibrate(self):
        """
        Run the calibration algorithm.
        
        Returns:
            Tuple of (camera_matrix, dist_coeffs, rms_error, rvecs, tvecs)
        """
        if not self.image_points:
            print("Error: No image points captured")
            return None
        
        print(f"\nCalibrating with {len(self.image_points)} images...")
        
        ret, camera_matrix, dist_coeffs, rvecs, tvecs = cv2.calibrateCamera(
            self.object_points,
            self.image_points,
            self.img_size,
            None,
            None
        )
        
        # Compute reprojection error
        mean_error = 0
        for i in range(len(self.object_points)):
            projected_points, _ = cv2.projectPoints(
                self.object_points[i],
                rvecs[i],
                tvecs[i],
                camera_matrix,
                dist_coeffs
            )
            error = cv2.norm(
                self.image_points[i],
                projected_points,
                cv2.NORM_L2
            ) / len(projected_points)
            mean_error += error
        
        mean_error /= len(self.object_points)
        
        if ret:
            print(f"✓ Calibration successful!")
            print(f"  Mean reprojection error: {mean_error:.4f} pixels")
            print(f"  Focal length (fx, fy): {camera_matrix[0, 0]:.2f}, {camera_matrix[1, 1]:.2f}")
            print(f"  Principal point (cx, cy): {camera_matrix[0, 2]:.2f}, {camera_matrix[1, 2]:.2f}")
            return camera_matrix, dist_coeffs, mean_error, rvecs, tvecs
        else:
            print("Error: Calibration failed")
            return None
    
    def save_calibration(self, output_file, camera_matrix, dist_coeffs, rms_error):
        """
        Save calibration parameters to YAML file.
        
        Args:
            output_file: Path to save YAML calibration file
            camera_matrix: Intrinsic camera matrix
            dist_coeffs: Distortion coefficients
            rms_error: Reprojection error
        """
        calibration_data = {
            'camera_matrix': {
                'fx': float(camera_matrix[0, 0]),
                'fy': float(camera_matrix[1, 1]),
                'cx': float(camera_matrix[0, 2]),
                'cy': float(camera_matrix[1, 2]),
            },
            'distortion': {
                'k1': float(dist_coeffs[0, 0]),
                'k2': float(dist_coeffs[0, 1]),
                'p1': float(dist_coeffs[0, 2]),
                'p2': float(dist_coeffs[0, 3]),
                'k3': float(dist_coeffs[0, 4]) if dist_coeffs.shape[1] > 4 else 0.0,
            },
            'image_size': {
                'width': self.img_size[0],
                'height': self.img_size[1],
            },
            'calibration_quality': {
                'rms_error': float(rms_error),
                'num_images': len(self.image_points),
            },
        }
        
        output_path = Path(output_file)
        output_path.parent.mkdir(parents=True, exist_ok=True)
        
        with open(output_path, 'w') as f:
            yaml.dump(calibration_data, f, default_flow_style=False)
        
        print(f"\n✓ Calibration saved to: {output_path}")
        
        # Print calibration for quick reference
        print("\nCalibration Summary:")
        print(yaml.dump(calibration_data, default_flow_style=False))


def main():
    parser = argparse.ArgumentParser(
        description="Camera calibration using checkerboard patterns",
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="""
Examples:
  # Live camera calibration
  %(prog)s --camera-index 0 --num-images 20 --pattern-size 9 7

  # Calibrate from image directory
  %(prog)s --image-dir ./calibration_images --pattern-size 9 7 --output config/camera_calibration.yaml

  # Calibrate from video file
  %(prog)s --video-file calibration_video.mp4 --pattern-size 9 7
        """
    )
    
    parser.add_argument(
        "--camera-index",
        type=int,
        default=None,
        help="Live camera device index (default: 0)"
    )
    parser.add_argument(
        "--image-dir",
        type=str,
        default=None,
        help="Directory containing calibration images"
    )
    parser.add_argument(
        "--video-file",
        type=str,
        default=None,
        help="Video file for calibration (frame-by-frame)"
    )
    parser.add_argument(
        "--num-images",
        type=int,
        default=20,
        help="Number of calibration images to capture (default: 20)"
    )
    parser.add_argument(
        "--pattern-size",
        type=int,
        nargs=2,
        default=[9, 7],
        help="Checkerboard pattern size: width height in corners (default: 9 7)"
    )
    parser.add_argument(
        "--square-size",
        type=float,
        default=0.025,
        help="Physical size of checkerboard square in meters (default: 0.025)"
    )
    parser.add_argument(
        "--output",
        type=str,
        default="camera_calibration.yaml",
        help="Output calibration file (default: camera_calibration.yaml)"
    )
    
    args = parser.parse_args()
    
    # Determine input source
    source_count = sum([
        args.camera_index is not None,
        args.image_dir is not None,
        args.video_file is not None
    ])
    
    if source_count == 0:
        args.camera_index = 0  # Default to camera 0
    elif source_count > 1:
        print("Error: Specify only one of --camera-index, --image-dir, or --video-file")
        sys.exit(1)
    
    # Create calibrator
    calibrator = CameraCalibrator(
        pattern_size=tuple(args.pattern_size),
        square_size=args.square_size
    )
    
    # Capture/load images
    if args.camera_index is not None:
        if not calibrator.calibrate_from_camera(
            camera_index=args.camera_index,
            num_images=args.num_images
        ):
            sys.exit(1)
    elif args.image_dir is not None:
        if not calibrator.calibrate_from_image_dir(args.image_dir):
            sys.exit(1)
    elif args.video_file is not None:
        print(f"Loading frames from video: {args.video_file}")
        cap = cv2.VideoCapture(args.video_file)
        if not cap.isOpened():
            print(f"Error: Cannot open video file {args.video_file}")
            sys.exit(1)
        
        frame_count = 0
        while True:
            ret, frame = cap.read()
            if not ret:
                break
            
            gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
            ret_find, corners = cv2.findChessboardCorners(
                gray,
                tuple(args.pattern_size),
                cv2.CALIB_CB_ADAPTIVE_THRESH | cv2.CALIB_CB_FAST_CHECK
            )
            
            if ret_find:
                corners_refined = cv2.cornerSubPix(
                    gray,
                    corners,
                    (11, 11),
                    (-1, -1),
                    calibrator.criteria
                )
                calibrator.image_points.append(corners_refined)
                calibrator.object_points.append(
                    calibrator.prepare_object_points()
                )
                calibrator.gray_images.append(gray)
                calibrator.img_size = gray.shape[::-1]
                print(f"✓ Frame {frame_count}: Pattern found")
            
            frame_count += 1
        
        cap.release()
        
        if not calibrator.image_points:
            print("Error: No valid frames found in video")
            sys.exit(1)
    
    # Run calibration
    result = calibrator.calibrate()
    if result is None:
        sys.exit(1)
    
    camera_matrix, dist_coeffs, rms_error, _, _ = result
    
    # Save results
    calibrator.save_calibration(args.output, camera_matrix, dist_coeffs, rms_error)
    
    print(f"\n✓ Calibration complete! Use '{args.output}' in your launch files.")


if __name__ == "__main__":
    main()
