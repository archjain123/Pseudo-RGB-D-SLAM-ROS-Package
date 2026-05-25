import os
from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration
from ament_index_python.packages import get_package_share_directory

def generate_launch_description():
    pkg_dir = get_package_share_directory('pseudo_rgbd_slam')
    
    return LaunchDescription([
        DeclareLaunchArgument(
            'world_name',
            default_value='office',
            description='Gazebo world to load (office, outdoor, etc.)'
        ),
        
        # Note: Actual Gazebo launch integration would go here
        # This is a placeholder - real implementation requires:
        # - gazebo_ros package
        # - URDF model of drone
        # - World SDF files
        
        Node(
            package='pseudo_rgbd_slam',
            executable='slam_node',
            name='slam_node',
            output='screen',
            parameters=[
                {
                    'camera_fx': 656.0,
                    'camera_fy': 656.0,
                    'camera_cx': 320.0,
                    'camera_cy': 240.0,
                    'image_width': 640,
                    'image_height': 480,
                    'max_features': 1000,
                    'use_imu': True,
                    'publish_rate_hz': 30,
                }
            ],
            remappings=[
                ('/camera/image_raw', '/quadrotor/camera_front/image_raw'),
                ('/imu/data', '/quadrotor/imu/data'),
            ]
        ),
    ])
