std_msgs/Header header

# Standard odometry message
nav_msgs/Odometry odometry

# SLAM-specific quality metrics
float32 tracking_quality    # 0.0 = lost, 1.0 = excellent tracking
uint32 num_tracked_features # Number of features currently being tracked
uint32 num_keyframes        # Number of keyframes in memory

# IMU fusion state
bool imu_available          # Whether IMU data is currently fused
float32 imu_gyro_bias_x     # Bias estimates
float32 imu_gyro_bias_y
float32 imu_gyro_bias_z

# Scale estimation
bool scale_initialized      # Whether metric scale has been estimated
float32 scale_factor        # Estimated scale if monocular
