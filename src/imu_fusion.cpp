#include "pseudo_rgbd_slam/imu_fusion.h"
#include <cmath>
#include <iostream>

namespace pseudo_rgbd_slam {

IMUFusion::IMUFusion()
    : bias_estimate_() {
  preintegration_.covariance = Eigen::Matrix<float, 9, 9>::Identity() * 0.01f;
}

void IMUFusion::SetNoiseParameters(float gyro_noise_density,
                                 float accel_noise_density,
                                 float gyro_bias_instability,
                                 float accel_bias_instability) {
  sigma_g_c_ = gyro_noise_density;
  sigma_a_c_ = accel_noise_density;
  sigma_b_g_c_ = gyro_bias_instability;
  sigma_b_a_c_ = accel_bias_instability;
}

void IMUFusion::AddMeasurement(const Measurement& measurement) {
  if (!is_initialized_) {
    first_measurement_time_ = measurement.timestamp;
    is_initialized_ = true;
  }

  measurement_buffer_.push_back(measurement);
  
  // Keep buffer size manageable (store last 5 seconds at 200 Hz = 1000 samples)
  if (measurement_buffer_.size() > 1000) {
    measurement_buffer_.pop_front();
  }

  UpdatePreintegration(measurement);
}

IMUFusion::PreintegrationResult IMUFusion::GetPreintegration() const {
  return preintegration_;
}

void IMUFusion::Reset() {
  measurement_buffer_.clear();
  preintegration_ = PreintegrationResult();
  preintegration_.covariance = Eigen::Matrix<float, 9, 9>::Identity() * 0.01f;
  is_initialized_ = false;
  first_measurement_time_ = 0.0;
}

Eigen::Vector3f IMUFusion::PropagateVelocity(const Eigen::Vector3f& current_velocity,
                                            const Eigen::Vector3f& gravity) {
  // Simple velocity propagation using last accelerometer reading
  if (measurement_buffer_.empty()) {
    return current_velocity;
  }

  const Measurement& last_imu = measurement_buffer_.back();
  
  // Remove bias and gravity
  Eigen::Vector3f accel_corrected = last_imu.accel - bias_estimate_.accel_bias;
  accel_corrected -= gravity;
  
  // Very simple integration (should use proper pre-integration in real implementation)
  static double dt = 0.005;  // 200 Hz -> 5ms between measurements
  Eigen::Vector3f new_velocity = current_velocity + accel_corrected * dt;
  
  return new_velocity;
}

void IMUFusion::UpdateBiasEstimate(const BiasEstimate& new_bias) {
  // Low-pass filter for bias estimates
  float alpha = 0.05f;  // 5% update
  bias_estimate_.gyro_bias += (new_bias.gyro_bias - bias_estimate_.gyro_bias) * alpha;
  bias_estimate_.accel_bias += (new_bias.accel_bias - bias_estimate_.accel_bias) * alpha;
}

double IMUFusion::CheckTimeSynchronization(double camera_timestamp,
                                          double imu_timestamp) {
  return std::abs(camera_timestamp - imu_timestamp);
}

void IMUFusion::UpdatePreintegration(const Measurement& measurement) {
  // Placeholder for actual pre-integration
  // In real ORB-SLAM3: compute delta_rotation, delta_velocity, delta_position
  // using exponential map and Jacobian updates
  
  preintegration_.time_delta = measurement.timestamp - first_measurement_time_;
  
  // Simple accumulation (not rigorous pre-integration, but functional)
  static Eigen::Vector3f sum_accel = Eigen::Vector3f::Zero();
  sum_accel += measurement.accel * 0.005f;  // dt = 5ms
  preintegration_.delta_position += sum_accel * 0.005f;
}

Eigen::MatrixXf IMUFusion::ComputeJacobian(
    const std::deque<Measurement>& measurements) {
  // Placeholder for Jacobian computation
  Eigen::MatrixXf jacobian = Eigen::MatrixXf::Identity(9, 6);
  return jacobian;
}

}  // namespace pseudo_rgbd_slam
