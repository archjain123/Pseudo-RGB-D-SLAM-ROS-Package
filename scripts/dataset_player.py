#!/usr/bin/env python3
"""
Dataset player for TUM RGB-D and EuRoC datasets.
Converts rosbag or frame-based datasets to ROS 2 topics.
"""

import sys
import os
import numpy as np
import argparse
from pathlib import Path


def parse_tum_timestamps(filename):
    """Parse TUM RGB-D timestamp file format."""
    timestamps = []
    filenames = []
    
    try:
        with open(filename, 'r') as f:
            for line in f:
                if line.startswith('#'):
                    continue
                parts = line.strip().split()
                if len(parts) >= 2:
                    timestamps.append(float(parts[0]))
                    filenames.append(parts[1])
    except FileNotFoundError:
        print(f"Error: File not found: {filename}")
        return None, None
    
    return timestamps, filenames


def parse_euroc_csv(filename):
    """Parse EuRoC CSV format."""
    timestamps = []
    data = []
    
    try:
        with open(filename, 'r') as f:
            for line in f:
                if line.startswith('#'):
                    continue
                parts = line.strip().split(',')
                if len(parts) > 0:
                    timestamps.append(float(parts[0]) * 1e-9)  # Convert ns to seconds
                    data.append([float(x) for x in parts[1:]])
    except FileNotFoundError:
        print(f"Error: File not found: {filename}")
        return None, None
    
    return np.array(timestamps), np.array(data)


def main():
    parser = argparse.ArgumentParser(description='SLAM Dataset Player')
    parser.add_argument('dataset_path', type=str, help='Path to dataset directory')
    parser.add_argument('--dataset_type', choices=['tum', 'euroc'], default='tum',
                       help='Dataset type')
    parser.add_argument('--output_rosbag', type=str, help='Output rosbag file')
    parser.add_argument('--list_only', action='store_true', help='List dataset info and exit')
    
    args = parser.parse_args()
    
    dataset_path = Path(args.dataset_path)
    
    if args.dataset_type == 'tum':
        print("TUM RGB-D Dataset Player")
        print(f"Dataset path: {dataset_path}")
        
        # Look for typical TUM structure
        rgb_file = dataset_path / "rgb.txt"
        depth_file = dataset_path / "depth.txt"
        
        if rgb_file.exists():
            rgb_ts, rgb_files = parse_tum_timestamps(str(rgb_file))
            print(f"Found {len(rgb_files)} RGB frames")
            if args.list_only:
                print(f"RGB frames: {rgb_files[:5]}... (showing first 5)")
        
        if depth_file.exists():
            depth_ts, depth_files = parse_tum_timestamps(str(depth_file))
            print(f"Found {len(depth_files)} depth frames")
        
        # Ground truth
        gt_file = dataset_path / "groundtruth.txt"
        if gt_file.exists():
            print(f"Found ground truth file: {gt_file}")
            with open(gt_file, 'r') as f:
                gt_lines = [l for l in f if not l.startswith('#')]
                print(f"Ground truth samples: {len(gt_lines)}")
    
    elif args.dataset_type == 'euroc':
        print("EuRoC Dataset Player")
        print(f"Dataset path: {dataset_path}")
        
        # Look for typical EuRoC structure
        cam_file = dataset_path / "mav0" / "cam0" / "data.csv"
        imu_file = dataset_path / "mav0" / "imu0" / "data.csv"
        gt_file = dataset_path / "mav0" / "state_groundtruth_estimate0" / "data.csv"
        
        if cam_file.exists():
            cam_ts, _ = parse_euroc_csv(str(cam_file))
            print(f"Camera: {len(cam_ts)} frames")
        
        if imu_file.exists():
            imu_ts, _ = parse_euroc_csv(str(imu_file))
            print(f"IMU: {len(imu_ts)} samples")
        
        if gt_file.exists():
            gt_ts, _ = parse_euroc_csv(str(gt_file))
            print(f"Ground truth: {len(gt_ts)} samples")
    
    if not args.list_only:
        print("\nTo run dataset on ROS 2:")
        print(f"  ros2 run pseudo_rgbd_slam dataset_player.py {args.dataset_path} "
              f"--dataset_type {args.dataset_type}")


if __name__ == '__main__':
    main()
