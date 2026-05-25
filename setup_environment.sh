#!/bin/bash

# Setup script for Pseudo RGB-D SLAM development environment
# Run this on Ubuntu 22.04 before building

set -e

echo "=== Pseudo RGB-D SLAM Setup ==="

# Check Ubuntu version
if ! grep -q "22.04" /etc/os-release; then
    echo "Warning: This script is tested on Ubuntu 22.04"
    echo "You may encounter issues on other versions"
fi

echo ""
echo "Step 1: Install ROS 2 Humble..."

# Add ROS 2 repository
sudo apt-get update
sudo apt-get install -y software-properties-common
sudo add-apt-repository universe
sudo apt update && sudo apt install curl -y
sudo curl -sSL https://raw.githubusercontent.com/ros/rosdistro/master/ros.key -o /usr/share/keyrings/ros-archive-keyring.gpg

# Add ROS 2 repo
echo "deb [arch=$(dpkg --print-architecture) signed-by=/usr/share/keyrings/ros-archive-keyring.gpg] http://packages.ros.org/ros2/ubuntu jammy main" | sudo tee /etc/apt/sources.list.d/ros2.list > /dev/null

sudo apt update

# Install ROS 2 Humble
echo "Installing ROS 2 Humble..."
sudo apt install -y ros-humble-desktop
sudo apt install -y ros-humble-dev-tools

echo ""
echo "Step 2: Install build dependencies..."
sudo apt install -y \
    build-essential \
    cmake \
    git \
    python3-colcon-common-extensions \
    python3-rosdep \
    ros-humble-cv-bridge \
    ros-humble-camera-info-manager \
    ros-humble-image-transport \
    libeigen3-dev \
    libopencv-dev \
    libgtest-dev

echo ""
echo "Step 3: Create workspace..."
if [ ! -d ~/slam_ws ]; then
    mkdir -p ~/slam_ws/src
    echo "Workspace created at ~/slam_ws"
else
    echo "Workspace already exists at ~/slam_ws"
fi

echo ""
echo "Step 4: Setup bash environment..."
echo "" >> ~/.bashrc
echo "# ROS 2 Humble setup" >> ~/.bashrc
echo "source /opt/ros/humble/setup.bash" >> ~/.bashrc
echo "source ~/slam_ws/install/setup.bash" >> ~/.bashrc

source /opt/ros/humble/setup.bash

echo ""
echo "=== Setup Complete ==="
echo ""
echo "Next steps:"
echo "1. Copy pseudo_rgbd_slam package to ~/slam_ws/src/"
echo "2. Run: cd ~/slam_ws && colcon build --packages-select pseudo_rgbd_slam"
echo "3. Source the environment: source install/setup.bash"
echo "4. Launch: ros2 launch pseudo_rgbd_slam slam.launch.py camera_index:=0"
