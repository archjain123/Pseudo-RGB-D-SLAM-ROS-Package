#include "pseudo_rgbd_slam/slam_manager.h"
#include <cmath>
#include <iostream>
#include <opencv2/imgproc.hpp>

namespace pseudo_rgbd_slam {

SLAMManager::SLAMManager(const Config& config)
    : config_(config) {
  // Initialize ORB feature detector
  orb_detector_ = cv::ORB::create(
      config_.max_features,
      config_.scale_factor,
      config_.n_levels,
      config_.ini_th,
      0,  // edgeThreshold
      2,  // wta_k
      cv::ORB::HARRIS_SCORE,
      config_.min_th,
      20  // patchSize
  );
  
  current_state_.tracking_state = State::NOT_INITIALIZED;
}

SLAMManager::~SLAMManager() = default;

SLAMManager::State::TrackingState SLAMManager::ProcessFrame(const cv::Mat& image,
                                                           double timestamp) {
  if (image.empty()) {
    current_state_.tracking_state = SLAMManager::State::LOST;
    return SLAMManager::State::LOST;
  }

  // Detect and compute ORB features
  std::vector<cv::KeyPoint> keypoints;
  cv::Mat descriptors;
  orb_detector_->detectAndCompute(image, cv::Mat(), keypoints, descriptors);

  // Track features from last frame
  if (!last_descriptors_.empty() && !descriptors.empty()) {
    cv::BFMatcher matcher(cv::NORM_HAMMING, true);
    std::vector<cv::DMatch> matches;
    
    try {
      matcher.match(last_descriptors_, descriptors, matches);
    } catch (const std::exception& e) {
      std::cerr << "Feature matching error: " << e.what() << std::endl;
      current_state_.num_tracked_features = 0;
    }

    current_state_.num_tracked_features = matches.size();

    // Update tracking state
    if (matches.size() > 50) {
      current_state_.tracking_state = SLAMManager::State::TRACKING;
      current_state_.tracking_quality = std::min(1.0f, matches.size() / 100.0f);
    } else if (matches.size() > 20) {
      current_state_.tracking_state = SLAMManager::State::TRACKING;
      current_state_.tracking_quality = 0.5f;
    } else {
      current_state_.tracking_state = SLAMManager::State::LOST;
      current_state_.tracking_quality = 0.0f;
    }
  } else {
    // First frame or no descriptors
    if (current_state_.tracking_state == SLAMManager::State::NOT_INITIALIZED) {
      current_state_.tracking_state = SLAMManager::State::INITIALIZING;
    }
  }

  // Store frame for next iteration
  last_image_ = image.clone();
  last_keypoints_ = keypoints;
  last_descriptors_ = descriptors.clone();
  current_state_.timestamp = timestamp;

  if (current_state_.tracking_state == SLAMManager::State::TRACKING) {
    MaybeCreateKeyframe();
  }

  return current_state_.tracking_state;
}

void SLAMManager::ProcessIMU(const Eigen::Vector3f& gyro,
                            const Eigen::Vector3f& accel,
                            double timestamp) {
  // Simple bias estimation (low-pass filter)
  imu_bias_gyro_ += (gyro - imu_bias_gyro_) * 0.01f; 
  imu_bias_accel_ += (accel - imu_bias_accel_) * 0.01f;
  last_imu_timestamp_ = timestamp;
}

std::vector<Eigen::Vector3f> SLAMManager::GetSparseMap() const {
  return sparse_map_;
}

void SLAMManager::Reset() {
  current_state_ = State();
  current_state_.tracking_state = SLAMManager::State::NOT_INITIALIZED;
  last_image_.release();
  last_keypoints_.clear();
  last_descriptors_.release();
  sparse_map_.clear();
  imu_bias_gyro_ = Eigen::Vector3f::Zero();
  imu_bias_accel_ = Eigen::Vector3f::Zero();
  last_imu_timestamp_ = 0.0;
}

void SLAMManager::TrackFrame(const cv::Mat& image) {
  // Placeholder: actual ORB-SLAM3 tracking goes here
}

void SLAMManager::UpdatePose() {
  // Placeholder: update pose based on tracked features
  // In real implementation, use ORB-SLAM3's bundle adjustment
}

void SLAMManager::MaybeCreateKeyframe() {
  // Simple keyframe heuristic: create every N frames or on large motion
  static int frame_counter = 0;
  frame_counter++;
  
  if (frame_counter > 30) {  // Every 30 frames at 30 FPS = 1 second
    frame_counter = 0;
    current_state_.num_keyframes++;
    
    // Add a point to sparse map (placeholder)
    sparse_map_.push_back(current_state_.position);
  }
}

}  // namespace pseudo_rgbd_slam
