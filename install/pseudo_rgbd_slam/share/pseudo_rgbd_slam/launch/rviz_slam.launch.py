#!/usr/bin/env python3
"""
Enhanced ROS 2 launch file for SLAM with Rviz2 visualization

Usage:
  # Rviz2 only
  ros2 launch pseudo_rgbd_slam rviz_slam.launch.py

  # With simulation time (for Gazebo/dataset playback)
  ros2 launch pseudo_rgbd_slam rviz_slam.launch.py use_sim_time:=true
"""

import os
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration
from launch.conditions import IfCondition
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory


def generate_launch_description():
    """Generate launch description with Rviz2 visualization."""
    
    pkg_dir = get_package_share_directory('pseudo_rgbd_slam')
    rviz_config = os.path.join(pkg_dir, 'config', 'rviz_slam.rviz')
    
    # Declare arguments
    use_sim_time_arg = DeclareLaunchArgument(
        'use_sim_time',
        default_value='false',
        description='Use simulation time (for Gazebo/dataset playback)'
    )

    enable_rviz_arg = DeclareLaunchArgument(
        'enable_rviz',
        default_value='true',
        description='Launch RViz2 visualization'
    )
    
    # Rviz2 node
    rviz2 = Node(
        package='rviz2',
        executable='rviz2',
        name='rviz2',
        arguments=['-d', rviz_config],
        parameters=[{'use_sim_time': LaunchConfiguration('use_sim_time')}],
        output='screen',
        condition=IfCondition(LaunchConfiguration('enable_rviz'))
    )
    
    return LaunchDescription([
        use_sim_time_arg,
        enable_rviz_arg,
        rviz2,
    ])
