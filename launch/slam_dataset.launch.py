import os
from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    pkg_dir = get_package_share_directory('pseudo_rgbd_slam')
    
    return LaunchDescription([
        DeclareLaunchArgument(
            'dataset_path',
            default_value='',
            description='Path to rosbag dataset'
        ),
        DeclareLaunchArgument(
            'dataset_type',
            default_value='tum',
            description='Dataset type: tum, euroc'
        ),
        
        Node(
            package='pseudo_rgbd_slam',
            executable='slam_node',
            name='slam_node',
            output='screen',
            parameters=[
                {
                    'camera_fx': 517.3,
                    'camera_fy': 516.5,
                    'camera_cx': 318.6,
                    'camera_cy': 255.3,
                    'image_width': 640,
                    'image_height': 480,
                    'max_features': 1000,
                    'use_imu': True,
                    'publish_rate_hz': 30,
                }
            ]
        ),
    ])
