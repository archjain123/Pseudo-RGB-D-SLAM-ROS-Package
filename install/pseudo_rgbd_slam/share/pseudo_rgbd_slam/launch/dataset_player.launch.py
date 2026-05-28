#!/usr/bin/env python3
"""
ROS 2 launch file for Dataset Player

Usage:
  ros2 launch pseudo_rgbd_slam dataset_player.launch.py dataset_type:=tum dataset_path:=/path/to/dataset
  ros2 launch pseudo_rgbd_slam dataset_player.launch.py dataset_type:=euroc dataset_path:=/path/to/euroc_mav0
"""

from pathlib import Path
from launch import LaunchDescription
from launch.actions import Node
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():
    """Generate launch description."""
    
    # Launch arguments
    dataset_type = LaunchConfiguration('dataset_type')
    dataset_path = LaunchConfiguration('dataset_path')
    playback_rate = LaunchConfiguration('playback_rate', default='1.0')
    
    # Dataset player node
    dataset_player = Node(
        package='pseudo_rgbd_slam',
        executable='dataset_player.py',
        name='dataset_player',
        arguments=[
            '--dataset', dataset_type,
            '--path', dataset_path,
            '--rate', playback_rate,
        ],
        output='screen',
    )
    
    # Build launch description
    return LaunchDescription([
        dataset_player,
    ])
