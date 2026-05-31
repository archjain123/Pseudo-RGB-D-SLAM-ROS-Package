#ifndef PSEUDO_RGBD_SLAM_SLAM_MANAGER_H
#define PSEUDO_RGBD_SLAM_SLAM_MANAGER_H

#include <memory>
#include <vector>
#include <Eigen/Dense>
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/features2d.hpp>

namespace pseudo_rgbd_slam {

/**
 * @brief Encapsulates monocular visual tracking with optional IMU fusion
 * 
 * This class is a simplified version of ORB-SLAM3 for monocular + IMU tracking.
 * In production, this would wrap the actual ORB-SLAM3 library.
 * For development, we implement a lightweight version with ORB features.
 */
class SLAMManager {
 public:
  struct Config {
    // Camera parameters
    float fx, fy, cx, cy;
    float k1, k2, p1, p2, k3;
    int image_width, image_height;
    
    // ORB-SLAM3 parameters
    int max_features = 1000;
    float scale_factor = 1.2f;
    int n_levels = 8;
    int ini_th = 20;
    int min_th = 7;
    
    // Keyframe thresholds
    float th_rot = 15.0f;      // degrees
    float th_trans = 0.5f;     // meters
    
    // IMU parameters
    bool use_imu = true;
    float imu_noise_gyr = 1e-4f;
    float imu_noise_acc = 2e-3f;
  };
  
  struct State {
    // Pose (SE3: rotation + translation)
    Eigen::Matrix3f rotation = Eigen::Matrix3f::Identity();
    Eigen::Vector3f position = Eigen::Vector3f::Zero();
    
    // Velocity
    Eigen::Vector3f velocity = Eigen::Vector3f::Zero();
    
    // Covariance (6x6: 3x3 rotation + 3x3 position)
    Eigen::Matrix<float, 6, 6> covariance = Eigen::Matrix<float, 6, 6>::Identity() * 0.1f;
    
    // Tracking status and quality
    enum TrackingState {
      NOT_INITIALIZED = 0,
      INITIALIZING = 1,
      TRACKING = 2,
      LOST = 3
    };
    TrackingState tracking_state = NOT_INITIALIZED;
    float tracking_quality = 0.0f;  // 0.0 = lost, 1.0 = excellent
    
    // Feature statistics
    int num_tracked_features = 0;
    int num_keyframes = 0;
    
    // Timestamp
    double timestamp = 0.0;
  };

  explicit SLAMManager(const Config& config);
  ~SLAMManager();

  /**
   * @brief Process a new camera frame
   * @param image Grayscale image (CV_8U)
   * @param timestamp Frame timestamp in seconds
   * @return Current tracking state
   */
  State::TrackingState ProcessFrame(const cv::Mat& image, double timestamp);

  /**
   * @brief Add IMU measurement (pre-integration)
   * @param gyro Gyroscope reading (rad/s)
   * @param accel Accelerometer reading (m/s^2)
   * @param timestamp IMU measurement timestamp
   */
  void ProcessIMU(const Eigen::Vector3f& gyro,
                  const Eigen::Vector3f& accel,
                  double timestamp);

  /**
   * @brief Get current estimated pose and covariance
   * @return Current state with pose, velocity, covariance
   */
  const State& GetCurrentState() const { return current_state_; }

  /**
   * @brief Get sparse feature map (3D keypoints from keyframes)
   * @return Vector of 3D points
   */
  std::vector<Eigen::Vector3f> GetSparseMap() const;

  /**
   * @brief Reset the SLAM system
   */
  void Reset();

  /**
   * @brief Check if system is initialized
   */
  bool IsInitialized() const {
    return current_state_.tracking_state != State::NOT_INITIALIZED;
  }

 private:
  Config config_;
  State current_state_;
  
  // ORB feature detector
  cv::Ptr<cv::ORB> orb_detector_;
  
  // Last frame data for tracking
  cv::Mat last_image_;
  std::vector<cv::KeyPoint> last_keypoints_;
  cv::Mat last_descriptors_;
  
  // Placeholder for actual ORB-SLAM3 state
  // In production: wrap actual ORB-SLAM3 System* pSLAM_;
  
  // IMU pre-integration state
  Eigen::Vector3f imu_bias_gyro_ = Eigen::Vector3f::Zero();
  Eigen::Vector3f imu_bias_accel_ = Eigen::Vector3f::Zero();
  double last_imu_timestamp_ = 0.0;
  
  // Sparse map (keyframe 3D points)
  mutable std::vector<Eigen::Vector3f> sparse_map_;
  
  /**
   * @brief Track features between frames
   */
  void TrackFrame(const cv::Mat& image);
  
  /**
   * @brief Update pose from tracked features
   */
  void UpdatePose();

  /**
   * @brief Lightweight motion estimate for visualization from feature flow
   */
  void UpdatePoseFromMatches(const std::vector<cv::DMatch>& matches,
                             const std::vector<cv::KeyPoint>& keypoints,
                             double timestamp);
  
  /**
   * @brief Create a keyframe if threshold met
   */
  void MaybeCreateKeyframe();
};

}  // namespace pseudo_rgbd_slam

#endif  // PSEUDO_RGBD_SLAM_SLAM_MANAGER_H
