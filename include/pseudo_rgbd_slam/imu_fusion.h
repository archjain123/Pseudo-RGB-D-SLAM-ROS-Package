#ifndef PSEUDO_RGBD_SLAM_IMU_FUSION_H
#define PSEUDO_RGBD_SLAM_IMU_FUSION_H

#include <Eigen/Dense>
#include <deque>
#include <memory>

namespace pseudo_rgbd_slam {

/**
 * @brief Handles IMU pre-integration between keyframes
 * 
 * Implements IMU pre-integration following Forster et al. (IJRR 2016)
 * Used to propagate pose and velocity between visual keyframes
 */
class IMUFusion {
 public:
  struct Measurement {
    double timestamp;
    Eigen::Vector3f gyro;    // rad/s
    Eigen::Vector3f accel;   // m/s^2
  };

  struct BiasEstimate {
    Eigen::Vector3f gyro_bias = Eigen::Vector3f::Zero();
    Eigen::Vector3f accel_bias = Eigen::Vector3f::Zero();
  };

  struct PreintegrationResult {
    // Delta pose relative to previous keyframe
    Eigen::Matrix3f delta_rotation = Eigen::Matrix3f::Identity();
    Eigen::Vector3f delta_position = Eigen::Vector3f::Zero();
    Eigen::Vector3f delta_velocity = Eigen::Vector3f::Zero();
    
    // Covariance of pre-integration (9x9: 3x3 rotation, 3x3 velocity, 3x3 position)
    Eigen::Matrix<float, 9, 9> covariance = Eigen::Matrix<float, 9, 9>::Identity();
    
    // IMU bias estimates
    BiasEstimate bias_estimate;
    
    double time_delta = 0.0;
  };

  IMUFusion();
  ~IMUFusion() = default;

  /**
   * @brief Configure IMU noise parameters
   */
  void SetNoiseParameters(float gyro_noise_density,
                         float accel_noise_density,
                         float gyro_bias_instability,
                         float accel_bias_instability);

  /**
   * @brief Add a new IMU measurement
   */
  void AddMeasurement(const Measurement& measurement);

  /**
   * @brief Get pre-integration result since last keyframe
   * @return Pre-integrated state changes
   */
  PreintegrationResult GetPreintegration() const;

  /**
   * @brief Reset pre-integration (call when creating a new keyframe)
   */
  void Reset();

  /**
   * @brief Propagate pose using IMU-only odometry
   * @param current_pose Current pose estimate
   * @param gravity Gravity vector (typically [0, 0, 9.81] or [0, 9.81, 0])
   * @return Predicted next pose (velocity & accel based)
   */
  Eigen::Vector3f PropagateVelocity(const Eigen::Vector3f& current_velocity,
                                    const Eigen::Vector3f& gravity);

  /**
   * @brief Estimate bias using Kalman filter
   */
  void UpdateBiasEstimate(const BiasEstimate& new_bias);

  /**
   * @brief Get current bias estimates
   */
  const BiasEstimate& GetBiasEstimate() const { return bias_estimate_; }

  /**
   * @brief Check IMU synchronization with camera
   * @param camera_timestamp Camera frame timestamp
   * @param imu_timestamp Latest IMU timestamp
   * @return Time offset (should be < 10ms for good sync)
   */
  static double CheckTimeSynchronization(double camera_timestamp,
                                         double imu_timestamp);

 private:
  std::deque<Measurement> measurement_buffer_;
  
  // Noise parameters (Allan variance)
  float sigma_g_c_ = 1e-4f;  // Gyroscope noise density (rad/s / sqrt(Hz))
  float sigma_a_c_ = 2e-3f;  // Accelerometer noise density (m/s^2 / sqrt(Hz))
  float sigma_b_g_c_ = 1e-5f;  // Gyro bias
  float sigma_b_a_c_ = 1e-4f;  // Accel bias
  
  // Current estimates
  BiasEstimate bias_estimate_;
  PreintegrationResult preintegration_;
  
  bool is_initialized_ = false;
  double first_measurement_time_ = 0.0;
  
  /**
   * @brief Update pre-integration with a new measurement
   */
  void UpdatePreintegration(const Measurement& measurement);
  
  /**
   * @brief Compute Jacobian for bias sensitivity
   */
  Eigen::MatrixXf ComputeJacobian(const std::deque<Measurement>& measurements);
};

}  // namespace pseudo_rgbd_slam

#endif  // PSEUDO_RGBD_SLAM_IMU_FUSION_H
