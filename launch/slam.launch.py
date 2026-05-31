import os
from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch.conditions import IfCondition
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    # Get package directory
    pkg_dir = get_package_share_directory('pseudo_rgbd_slam')
    
    # Declare arguments
    config_dir = os.path.join(pkg_dir, 'config')
    
    return LaunchDescription([
        DeclareLaunchArgument(
            'camera_index',
            default_value='0',
            description='Camera device index'
        ),
        DeclareLaunchArgument(
            'use_imu',
            default_value='false',
            description='Enable IMU fusion'
        ),
        DeclareLaunchArgument(
            'config_dir',
            default_value=config_dir,
            description='Configuration directory'
        ),
        
        # Camera driver node
        Node(
            package='pseudo_rgbd_slam',
            executable='camera_driver_node',
            name='camera_driver',
            output='screen',
            parameters=[
                {'camera_index': LaunchConfiguration('camera_index')},
                {'frame_width': 640},
                {'frame_height': 480},
                {'fps': 30}
            ]
        ),
        
        # SLAM node
        Node(
            package='pseudo_rgbd_slam',
            executable='slam_node',
            name='slam_node',
            output='screen',
            parameters=[
                {
                    'camera_fx': 616.0,
                    'camera_fy': 616.0,
                    'camera_cx': 320.0,
                    'camera_cy': 240.0,
                    'image_width': 640,
                    'image_height': 480,
                    'max_features': 1000,
                    'use_imu': LaunchConfiguration('use_imu'),
                    'publish_rate_hz': 30,
                    'odom_frame': 'odom',
                    'camera_frame': 'camera_link'
                }
            ]
        ),
        
        # Optional: IMU node (if use_imu is true)
        Node(
            package='pseudo_rgbd_slam',
            executable='imu_node',
            name='imu_node',
            output='screen',
            condition=IfCondition(LaunchConfiguration('use_imu'))
        ),
    ])
