#!/usr/bin/env python3
"""
Combined SLAM + Visualization launch file

Usage:
  # Camera input with visualization
  ros2 launch pseudo_rgbd_slam slam_with_rviz.launch.py source:=camera camera_index:=0

  # Gazebo simulator with visualization
  ros2 launch pseudo_rgbd_slam slam_with_rviz.launch.py source:=gazebo gui:=true

  # Dataset playback with visualization
  ros2 launch pseudo_rgbd_slam slam_with_rviz.launch.py \
    source:=dataset dataset_type:=tum dataset_path:=/data/fr1_xyz
"""

from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription, DeclareLaunchArgument
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.substitutions import FindPackageShare
from launch.conditions import IfCondition
import os


def generate_launch_description():
    """Generate combined SLAM and visualization launch."""
    
    pkg_dir = FindPackageShare('pseudo_rgbd_slam')
    
    # Declare arguments
    declare_source = DeclareLaunchArgument(
        'source',
        default_value='camera',
        choices=['camera', 'gazebo', 'dataset'],
        description='Input source (camera, gazebo, or dataset)'
    )
    
    declare_camera_index = DeclareLaunchArgument(
        'camera_index',
        default_value='0',
        description='Camera index for webcam input'
    )
    
    declare_gui = DeclareLaunchArgument(
        'gui',
        default_value='true',
        description='Enable Gazebo GUI'
    )
    
    declare_dataset_type = DeclareLaunchArgument(
        'dataset_type',
        default_value='tum',
        choices=['tum', 'euroc'],
        description='Dataset type (tum or euroc)'
    )
    
    declare_dataset_path = DeclareLaunchArgument(
        'dataset_path',
        default_value='/tmp/dataset',
        description='Path to dataset directory'
    )
    
    # SLAM launch (normal camera)
    slam_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            PathJoinSubstitution([pkg_dir, 'launch', 'slam.launch.py'])
        ),
        launch_arguments={
            'camera_index': LaunchConfiguration('camera_index'),
        }.items(),
        condition=IfCondition(LaunchConfiguration('source') == 'camera'),
    )
    
    # Gazebo SLAM launch
    gazebo_slam_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            PathJoinSubstitution([pkg_dir, 'launch', 'slam_gazebo.launch.py'])
        ),
        launch_arguments={
            'gui': LaunchConfiguration('gui'),
            'use_sim_time': 'true',
        }.items(),
        condition=IfCondition(LaunchConfiguration('source') == 'gazebo'),
    )
    
    # Dataset player launch
    dataset_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            PathJoinSubstitution([pkg_dir, 'launch', 'dataset_player.launch.py'])
        ),
        launch_arguments={
            'dataset_type': LaunchConfiguration('dataset_type'),
            'dataset_path': LaunchConfiguration('dataset_path'),
        }.items(),
        condition=IfCondition(LaunchConfiguration('source') == 'dataset'),
    )
    
    # Rviz2 visualization
    rviz_launch = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            PathJoinSubstitution([pkg_dir, 'launch', 'rviz_slam.launch.py'])
        ),
        launch_arguments={
            'use_sim_time': 'true' if LaunchConfiguration('source') == 'gazebo' else 'false',
        }.items(),
    )
    
    return LaunchDescription([
        declare_source,
        declare_camera_index,
        declare_gui,
        declare_dataset_type,
        declare_dataset_path,
        slam_launch,
        gazebo_slam_launch,
        dataset_launch,
        rviz_launch,
    ])
