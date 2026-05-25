#ifndef PSEUDO_RGBD_SLAM_SCALE_RECOVERY_H
#define PSEUDO_RGBD_SLAM_SCALE_RECOVERY_H

#include <Eigen/Dense>
#include <vector>
#include <memory>

namespace pseudo_rgbd_slam {

/**
 * @brief Recovers metric scale for monocular SLAM using IMU + barometer
 * 
 * Monocular SLAM only provides relative scale (trajectory shape, not size).
 * This class estimates the absolute scale using:
 * 1. IMU accelerometer (gravity direction)
 * 2. IMU gyroscope (rotation rates)
 * 3. Optional barometer (altitude reference)
 */
class ScaleRecovery {
 public:
  struct IMUMeasurement {
    double timestamp;
    Eigen::Vector3f gyro;    // rad/s
    Eigen::Vector3f accel;   // m/s^2
  };

  struct Result {
    bool initialized = false;
    float scale = 1.0f;          // Scale factor to apply to monocular trajectory
    float scale_variance = 0.0f; // Uncertainty in scale
    Eigen::Vector3f gravity_direction = Eigen::Vector3f::Zero();
    float gravity_magnitude = 9.81f;
    
    // Confidence (0.0 = very uncertain, 1.0 = very confident)
    float confidence = 0.0f;
  };

  ScaleRecovery();
  ~ScaleRecovery() = default;

  /**
   * @brief Configure scale recovery parameters
   * @param use_gravity Use gravity vector from IMU
   * @param use_barometer Use barometer for altitude reference
   * @param gravity_magnitude Expected gravity (m/s^2)
   */
  void Configure(bool use_gravity = true,
                 bool use_barometer = false,
                 float gravity_magnitude = 9.81f);

  /**
   * @brief Add monocular SLAM trajectory points
   * @param poses Camera poses from SLAM (relative to first pose)
   * @param timestamps Timestamps for each pose
   */
  void AddSLAMTrajectory(const std::vector<Eigen::Vector3f>& poses,
                        const std::vector<double>& timestamps);

  /**
   * @brief Add IMU measurements for analysis
   */
  void AddIMUMeasurement(const IMUMeasurement& measurement);

  /**
   * @brief Add barometer measurement (altitude in meters)
   */
  void AddBarometerMeasurement(double timestamp, float altitude);

  /**
   * @brief Estimate scale from collected data
   * @param min_flight_duration Minimum flight duration (seconds) for estimate
   * @return Scale estimate result
   */
  Result EstimateScale(float min_flight_duration = 1.0f);

  /**
   * @brief Get gravity vector estimate (normalized)
   * @return Unit vector pointing in gravity direction
   */
  Eigen::Vector3f GetGravityDirection() const { return result_.gravity_direction; }

  /**
   * @brief Get current scale estimate
   */
  const Result& GetResult() const { return result_; }

  /**
   * @brief Reset scale recovery (call when starting new trajectory)
   */
  void Reset();

 private:
  Result result_;
  
  bool use_gravity_ = true;
  bool use_barometer_ = false;
  float gravity_magnitude_ = 9.81f;
  
  // Collected data
  std::vector<Eigen::Vector3f> slam_poses_;
  std::vector<double> slam_timestamps_;
  std::vector<IMUMeasurement> imu_measurements_;
  std::vector<std::pair<double, float>> barometer_measurements_;

  /**
   * @brief Estimate scale using known gravity
   * Assumes monocular SLAM gives trajectory in meters but wrong scale
   */
  Result EstimateScaleFromGravity();

  /**
   * @brief Estimate scale using known altitude changes
   */
  Result EstimateScaleFromBarometer();

  /**
   * @brief Estimate gravity direction from mean accelerometer readings
   */
  Eigen::Vector3f EstimateGravityDirection();

  /**
   * @brief Validate scale estimate (sanity check)
   */
  bool ValidateScale(float scale) const;
};

}  // namespace pseudo_rgbd_slam

#endif  // PSEUDO_RGBD_SLAM_SCALE_RECOVERY_H
