"""
ROS 2 Launch file for camera calibration node

Usage:
  ros2 launch pseudo_rgbd_slam calibrate_camera.launch.py camera_index:=0 num_images:=20
  ros2 launch pseudo_rgbd_slam calibrate_camera.launch.py image_dir:=./calibration_images
"""

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():
    return LaunchDescription([
        # Arguments
        DeclareLaunchArgument(
            'camera_index',
            default_value='0',
            description='Camera device index for live calibration'
        ),
        DeclareLaunchArgument(
            'image_dir',
            default_value='',
            description='Directory containing pre-captured calibration images (leave empty for live camera)'
        ),
        DeclareLaunchArgument(
            'video_file',
            default_value='',
            description='Video file for frame-by-frame calibration'
        ),
        DeclareLaunchArgument(
            'num_images',
            default_value='20',
            description='Number of calibration images to capture (live mode only)'
        ),
        DeclareLaunchArgument(
            'pattern_width',
            default_value='9',
            description='Checkerboard width in corners'
        ),
        DeclareLaunchArgument(
            'pattern_height',
            default_value='7',
            description='Checkerboard height in corners'
        ),
        DeclareLaunchArgument(
            'square_size',
            default_value='0.025',
            description='Physical size of checkerboard square in meters'
        ),
        DeclareLaunchArgument(
            'output_file',
            default_value='src/pseudo_rgbd_slam/config/camera_calibration.yaml',
            description='Output calibration file path'
        ),

        # Camera calibration node
        Node(
            package='pseudo_rgbd_slam',
            executable='calibrate_camera.py',
            name='calibrate_camera',
            output='screen',
            arguments=[
                '--camera-index', LaunchConfiguration('camera_index'),
                '--image-dir', LaunchConfiguration('image_dir'),
                '--video-file', LaunchConfiguration('video_file'),
                '--num-images', LaunchConfiguration('num_images'),
                '--pattern-size', LaunchConfiguration('pattern_width'), LaunchConfiguration('pattern_height'),
                '--square-size', LaunchConfiguration('square_size'),
                '--output', LaunchConfiguration('output_file'),
            ],
        ),
    ])
