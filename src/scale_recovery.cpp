#include "pseudo_rgbd_slam/scale_recovery.h"
#include <cmath>
#include <iostream>

namespace pseudo_rgbd_slam {

ScaleRecovery::ScaleRecovery() {
  result_.gravity_magnitude = 9.81f;
}

void ScaleRecovery::Configure(bool use_gravity,
                             bool use_barometer,
                             float gravity_magnitude) {
  use_gravity_ = use_gravity;
  use_barometer_ = use_barometer;
  gravity_magnitude_ = gravity_magnitude;
}

void ScaleRecovery::AddSLAMTrajectory(const std::vector<Eigen::Vector3f>& poses,
                                    const std::vector<double>& timestamps) {
  if (poses.size() != timestamps.size()) {
    std::cerr << "Pose and timestamp sizes don't match" << std::endl;
    return;
  }

  slam_poses_ = poses;
  slam_timestamps_ = timestamps;
}

void ScaleRecovery::AddIMUMeasurement(const IMUMeasurement& measurement) {
  imu_measurements_.push_back(measurement);
  
  // Keep buffer bounded (last 100 seconds at 200 Hz = 20000 samples)
  if (imu_measurements_.size() > 20000) {
    imu_measurements_.erase(imu_measurements_.begin());
  }
}

void ScaleRecovery::AddBarometerMeasurement(double timestamp, float altitude) {
  barometer_measurements_.push_back({timestamp, altitude});
  
  if (barometer_measurements_.size() > 10000) {
    barometer_measurements_.erase(barometer_measurements_.begin());
  }
}

ScaleRecovery::Result ScaleRecovery::EstimateScale(float min_flight_duration) {
  if (slam_poses_.size() < 10) {
    result_.initialized = false;
    result_.confidence = 0.0f;
    return result_;
  }

  double flight_duration = slam_timestamps_.back() - slam_timestamps_.front();
  if (flight_duration < min_flight_duration) {
    result_.confidence = 0.1f;
  } else {
    result_.confidence = 0.5f;
  }

  // Try to estimate scale using gravity
  if (use_gravity_) {
    return EstimateScaleFromGravity();
  }

  // Fallback: unit scale with low confidence
  result_.scale = 1.0f;
  result_.scale_variance = 1.0f;
  result_.initialized = true;
  return result_;
}

void ScaleRecovery::Reset() {
  slam_poses_.clear();
  slam_timestamps_.clear();
  imu_measurements_.clear();
  barometer_measurements_.clear();
  result_ = Result();
}

Eigen::Vector3f ScaleRecovery::EstimateGravityDirection() {
  if (imu_measurements_.size() < 100) {
    return Eigen::Vector3f::Zero();
  }

  // Average accelerometer readings to estimate gravity
  Eigen::Vector3f mean_accel = Eigen::Vector3f::Zero();
  for (const auto& m : imu_measurements_) {
    mean_accel += m.accel;
  }
  mean_accel /= imu_measurements_.size();

  // Normalize
  mean_accel.normalize();
  return mean_accel;
}

ScaleRecovery::Result ScaleRecovery::EstimateScaleFromGravity() {
  // Estimate gravity direction
  result_.gravity_direction = EstimateGravityDirection();
  
  if (result_.gravity_direction.norm() < 0.5f) {
    result_.initialized = false;
    return result_;
  }

  // For now: assume 1:1 scale (real implementation would use visual scale cues)
  result_.scale = 1.0f;
  result_.scale_variance = 0.1f;
  result_.initialized = true;
  result_.confidence = 0.6f;
  result_.gravity_magnitude = gravity_magnitude_;

  return result_;
}

ScaleRecovery::Result ScaleRecovery::EstimateScaleFromBarometer() {
  // Placeholder: use barometer altitude changes for scale
  result_.scale = 1.0f;
  result_.initialized = false;
  return result_;
}

bool ScaleRecovery::ValidateScale(float scale) const {
  // Sanity check: scale should be between 0.5 and 2.0 typically
  return scale > 0.5f && scale < 2.0f;
}

}  // namespace pseudo_rgbd_slam
