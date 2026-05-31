"""
Launch SLAM node with Gazebo simulator.

Usage:
  ros2 launch pseudo_rgbd_slam slam_gazebo.launch.py
  ros2 launch pseudo_rgbd_slam slam_gazebo.launch.py use_sim_time:=true
  ros2 launch pseudo_rgbd_slam slam_gazebo.launch.py use_ignition:=true gui:=true use_sim_time:=true
"""

import os
from launch import LaunchDescription
from launch_ros.actions import Node
from launch.actions import (
    DeclareLaunchArgument, 
    IncludeLaunchDescription,
    ExecuteProcess,
    RegisterEventHandler
)
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution, PythonExpression
from launch_ros.substitutions import FindPackageShare
from launch.conditions import IfCondition
from launch.event_handlers import OnProcessExit
from ament_index_python.packages import get_package_share_directory


def generate_launch_description():
    pkg_dir = get_package_share_directory('pseudo_rgbd_slam')
    gazebo_models_dir = os.path.join(pkg_dir, 'gazebo_models')
    
    # Arguments
    use_sim_time = LaunchConfiguration('use_sim_time')
    
    return LaunchDescription([
        # Arguments
        DeclareLaunchArgument(
            'use_sim_time',
            default_value='true',
            description='Use simulation clock (Gazebo publishes /clock)'
        ),
        DeclareLaunchArgument(
            'gui',
            default_value='true',
            description='Launch Gazebo GUI'
        ),
        DeclareLaunchArgument(
            'use_ignition',
            default_value='false',
            description='Use Ignition Gazebo (gz sim) instead of classic Gazebo'
        ),
        DeclareLaunchArgument(
            'verbose',
            default_value='false',
            description='Gazebo verbose output'
        ),
        DeclareLaunchArgument(
            'world_file',
            default_value=PathJoinSubstitution([FindPackageShare('pseudo_rgbd_slam'), 
                                               'gazebo_models', 'slam_world.sdf']),
            description='Gazebo world file'
        ),
        
        # Start Ignition Gazebo server (gz sim) if requested
        ExecuteProcess(
            cmd=['gz', 'sim', '-r', LaunchConfiguration('world_file')],
            output='screen',
            condition=IfCondition(PythonExpression(['"', LaunchConfiguration('use_ignition'), '" == "true" and "', LaunchConfiguration('gui'), '" == "true"']))
        ),
        ExecuteProcess(
            cmd=['gz', 'sim', '-s', LaunchConfiguration('world_file')],
            output='screen',
            condition=IfCondition(PythonExpression(['"', LaunchConfiguration('use_ignition'), '" == "true" and "', LaunchConfiguration('gui'), '" == "false"']))
        ),
        
        # Start classic Gazebo server (gzserver)
        ExecuteProcess(
            cmd=['gzserver', '--verbose', LaunchConfiguration('world_file')],
            output='screen',
            condition=IfCondition(PythonExpression(['"', LaunchConfiguration('use_ignition'), '" == "false"']))
        ),
        
        # Start Gazebo client (gzclient) if GUI is enabled and classic Gazebo is used
        ExecuteProcess(
            cmd=['gzclient'],
            output='screen',
            condition=IfCondition(PythonExpression(['"', LaunchConfiguration('use_ignition'), '" == "false" and "', LaunchConfiguration('gui'), '" == "true"']))
        ),
        
        # Spawn drone model (classic Gazebo only)
        ExecuteProcess(
            cmd=['bash', '-c', f'sleep 2 && ros2 run gazebo_ros spawn_entity.py '
                 f'-entity drone '
                 f'-file {os.path.join(gazebo_models_dir, "drone_with_sensors.urdf")} '
                 f'-x 0 -y 0 -z 0.5'],
            output='screen',
            condition=IfCondition(PythonExpression(['"', LaunchConfiguration('use_ignition'), '" == "false"']))
        ),
        
        # SLAM node
        Node(
            package='pseudo_rgbd_slam',
            executable='slam_node',
            name='slam_node',
            output='screen',
            parameters=[
                {
                    'use_sim_time': use_sim_time,
                    'camera_fx': 660.0,
                    'camera_fy': 660.0,
                    'camera_cx': 320.0,
                    'camera_cy': 240.0,
                    'image_width': 640,
                    'image_height': 480,
                    'max_features': 1000,
                    'use_imu': True,
                    'publish_rate_hz': 30,
                    'init_pose_x': 0.0,
                    'init_pose_y': 0.0,
                    'init_pose_z': 0.5,
                }
            ],
            remappings=[
                ('/camera/image_raw', '/camera/image_raw'),
                ('/camera/info', '/camera/info'),
                ('/imu/data', '/imu/data'),
            ]
        ),
    ])
