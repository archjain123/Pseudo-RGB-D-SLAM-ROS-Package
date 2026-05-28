#!/usr/bin/env python3
"""
ROS 2 Dataset Player for TUM RGB-D and EuRoC Datasets

Publishes camera images and IMU data from pre-recorded datasets for SLAM evaluation.

Supported datasets:
  - TUM RGB-D: https://vision.in.tum.de/data/datasets/rgbd-dataset
  - EuRoC: https://projects.asl.ethz.ch/datasets/euroc/
"""

import argparse
import sys
from pathlib import Path
import csv
import time

import numpy as np
import rclpy
from rclpy.node import Node
from sensor_msgs.msg import Image, Imu, CameraInfo
from builtin_interfaces.msg import Time
from cv_bridge import CvBridge
import cv2


class DatasetPlayer(Node):
    """Publishes dataset frames and IMU data to ROS 2 topics."""
    
    def __init__(self, dataset_type='tum', dataset_path=None, playback_rate=1.0):
        super().__init__('dataset_player')
        
        self.get_logger().info(f"Initializing {dataset_type.upper()} dataset player")
        
        self.dataset_type = dataset_type.lower()
        self.dataset_path = Path(dataset_path)
        self.playback_rate = playback_rate
        self.bridge = CvBridge()
        
        # Publishers
        self.pub_image = self.create_publisher(Image, '/camera/image_raw', 10)
        self.pub_camera_info = self.create_publisher(CameraInfo, '/camera/info', 10)
        self.pub_imu = self.create_publisher(Imu, '/imu/data', 10)
        
        # Load dataset
        if self.dataset_type == 'tum':
            self.load_tum_dataset()
        elif self.dataset_type == 'euroc':
            self.load_euroc_dataset()
        else:
            self.get_logger().error(f"Unknown dataset type: {dataset_type}")
            sys.exit(1)
        
        self.current_frame_idx = 0
        self.start_time = None
        
        # Create timer for playback
        self.create_timer(0.01, self.publish_next_frame)
        
        self.get_logger().info(f"Loaded {len(self.frames)} camera frames")
        if self.imu_data:
            self.get_logger().info(f"Loaded {len(self.imu_data)} IMU measurements")
    
    def load_tum_dataset(self):
        """Load TUM RGB-D dataset."""
        self.frames = []
        self.imu_data = []
        
        # Load RGB images
        rgb_dir = self.dataset_path / 'rgb'
        if not rgb_dir.exists():
            self.get_logger().error(f"RGB directory not found: {rgb_dir}")
            return
        
        # Load associations
        assoc_file = self.dataset_path / 'associations.txt'
        if assoc_file.exists():
            with open(assoc_file, 'r') as f:
                for line in f:
                    if line.startswith('#'):
                        continue
                    parts = line.strip().split()
                    if len(parts) >= 2:
                        timestamp = float(parts[0])
                        rgb_file = parts[1]
                        rgb_path = self.dataset_path / rgb_file
                        if rgb_path.exists():
                            self.frames.append({
                                'timestamp': timestamp,
                                'image_path': str(rgb_path)
                            })
        
        self.frames.sort(key=lambda x: x['timestamp'])
        
        # Set default camera intrinsics (TUM dataset typical)
        self.camera_matrix = {
            'fx': 517.3,
            'fy': 516.5,
            'cx': 318.6,
            'cy': 255.3,
            'D': [0.2624, -0.9531, -0.0054, 0.0026, 1.1633]
        }
        
        self.get_logger().info(f"Loaded TUM dataset: {len(self.frames)} frames")
    
    def load_euroc_dataset(self):
        """Load EuRoC dataset."""
        self.frames = []
        self.imu_data = []
        
        # Load camera data
        cam_dir = self.dataset_path / 'mav0' / 'cam0' / 'data'
        if not cam_dir.exists():
            self.get_logger().error(f"Camera directory not found: {cam_dir}")
            return
        
        cam_files = sorted(cam_dir.glob('*.png'))
        
        for cam_file in cam_files:
            try:
                # EuRoC format: timestamp.png (timestamp in nanoseconds)
                timestamp_ns = int(cam_file.stem)
                timestamp = timestamp_ns / 1e9
                self.frames.append({
                    'timestamp': timestamp,
                    'image_path': str(cam_file)
                })
            except ValueError:
                pass
        
        # Load IMU data
        imu_file = self.dataset_path / 'mav0' / 'imu0' / 'data.csv'
        if imu_file.exists():
            with open(imu_file, 'r') as f:
                reader = csv.reader(f)
                for row in reader:
                    if len(row) >= 7 and not row[0].startswith('#'):
                        timestamp_ns = int(row[0])
                        timestamp = timestamp_ns / 1e9
                        gyro = [float(row[1]), float(row[2]), float(row[3])]
                        accel = [float(row[4]), float(row[5]), float(row[6])]
                        self.imu_data.append({
                            'timestamp': timestamp,
                            'gyro': gyro,
                            'accel': accel
                        })
        
        # EuRoC camera intrinsics
        self.camera_matrix = {
            'fx': 458.654,
            'fy': 457.296,
            'cx': 367.215,
            'cy': 248.375,
            'D': [-0.28340811, 0.07395907, 0.00019359, 1.76187114e-05]
        }
        
        self.get_logger().info(f"Loaded EuRoC: {len(self.frames)} frames, {len(self.imu_data)} IMU")
    
    def publish_next_frame(self):
        """Publish the next frame in the sequence."""
        if self.current_frame_idx >= len(self.frames):
            self.get_logger().info("Playback complete")
            return
        
        frame_info = self.frames[self.current_frame_idx]
        timestamp = frame_info['timestamp']
        
        # Initialize start time on first frame
        if self.start_time is None:
            self.start_time = time.time()
            self.first_dataset_timestamp = timestamp
        
        # Publish camera frame
        try:
            img = cv2.imread(frame_info['image_path'], cv2.IMREAD_GRAYSCALE)
            if img is None:
                self.get_logger().warn(f"Failed to load: {frame_info['image_path']}")
                self.current_frame_idx += 1
                return
            
            ros_image = self.bridge.cv2_to_imgmsg(img, encoding='mono8')
            ros_image.header.stamp = self.seconds_to_stamp(timestamp)
            ros_image.header.frame_id = 'camera_frame'
            
            self.pub_image.publish(ros_image)
            
            # Publish camera info
            camera_info = self.create_camera_info_msg(timestamp)
            self.pub_camera_info.publish(camera_info)
            
        except Exception as e:
            self.get_logger().error(f"Error: {e}")
        
        # Publish IMU data for this interval
        if self.imu_data:
            next_idx = min(self.current_frame_idx + 1, len(self.frames) - 1)
            next_ts = self.frames[next_idx]['timestamp'] if next_idx < len(self.frames) else timestamp + 0.1
            
            for imu_msg in self.imu_data:
                if timestamp <= imu_msg['timestamp'] <= next_ts:
                    ros_imu = self.create_imu_msg(imu_msg)
                    self.pub_imu.publish(ros_imu)
        
        self.current_frame_idx += 1
    
    def create_camera_info_msg(self, timestamp):
        """Create CameraInfo message."""
        msg = CameraInfo()
        msg.header.stamp = self.seconds_to_stamp(timestamp)
        msg.header.frame_id = 'camera_frame'
        
        msg.width = 640
        msg.height = 480
        
        msg.K = [
            self.camera_matrix['fx'], 0, self.camera_matrix['cx'],
            0, self.camera_matrix['fy'], self.camera_matrix['cy'],
            0, 0, 1
        ]
        
        msg.D = self.camera_matrix.get('D', [0, 0, 0, 0, 0])
        
        msg.P = [
            self.camera_matrix['fx'], 0, self.camera_matrix['cx'], 0,
            0, self.camera_matrix['fy'], self.camera_matrix['cy'], 0,
            0, 0, 1, 0
        ]
        
        return msg
    
    def create_imu_msg(self, imu_data):
        """Create Imu message."""
        msg = Imu()
        msg.header.stamp = self.seconds_to_stamp(imu_data['timestamp'])
        msg.header.frame_id = 'imu_frame'
        
        msg.angular_velocity.x = imu_data['gyro'][0]
        msg.angular_velocity.y = imu_data['gyro'][1]
        msg.angular_velocity.z = imu_data['gyro'][2]
        
        msg.linear_acceleration.x = imu_data['accel'][0]
        msg.linear_acceleration.y = imu_data['accel'][1]
        msg.linear_acceleration.z = imu_data['accel'][2]
        
        return msg
    
    def seconds_to_stamp(self, timestamp):
        """Convert float seconds to ROS 2 Time."""
        sec = int(timestamp)
        nsec = int((timestamp - sec) * 1e9)
        return Time(sec=sec, nanosec=nsec)


def main(args=None):
    parser = argparse.ArgumentParser(
        description="Publish TUM RGB-D or EuRoC dataset to ROS 2 topics"
    )
    
    parser.add_argument('--dataset', type=str, default='tum',
                       choices=['tum', 'euroc'],
                       help='Dataset type (default: tum)')
    parser.add_argument('--path', type=str, required=True,
                       help='Path to dataset directory')
    parser.add_argument('--rate', type=float, default=1.0,
                       help='Playback rate multiplier')
    parser.add_argument('--info', action='store_true',
                       help='Print dataset info and exit')
    
    args = parser.parse_args(args)
    
    dataset_path = Path(args.path)
    if not dataset_path.exists():
        print(f"Error: Dataset path not found: {dataset_path}")
        sys.exit(1)
    
    if args.info:
        print(f"Dataset: {args.dataset.upper()}")
        print(f"Path: {dataset_path}")
        
        if args.dataset == 'tum':
            rgb_dir = dataset_path / 'rgb'
            if rgb_dir.exists():
                num_frames = len(list(rgb_dir.glob('*.png')))
                print(f"Frames: {num_frames}")
        elif args.dataset == 'euroc':
            cam_dir = dataset_path / 'mav0' / 'cam0' / 'data'
            if cam_dir.exists():
                num_frames = len(list(cam_dir.glob('*.png')))
                print(f"Frames: {num_frames}")
        
        sys.exit(0)
    
    rclpy.init()
    player = DatasetPlayer(args.dataset, args.path, args.rate)
    rclpy.spin(player)
    rclpy.shutdown()


if __name__ == '__main__':
    main()
