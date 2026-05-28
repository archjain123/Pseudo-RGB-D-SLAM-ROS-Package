#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



// Corresponds to pseudo_rgbd_slam__msg__OdometryWithQuality

// This struct is not documented.
#[allow(missing_docs)]

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct OdometryWithQuality {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::Header,

    /// Standard odometry message
    pub odometry: nav_msgs::msg::Odometry,

    /// SLAM-specific quality metrics
    /// 0.0 = lost, 1.0 = excellent tracking
    pub tracking_quality: f32,

    /// Number of features currently being tracked
    pub num_tracked_features: u32,

    /// Number of keyframes in memory
    pub num_keyframes: u32,

    /// IMU fusion state
    /// Whether IMU data is currently fused
    pub imu_available: bool,

    /// Bias estimates
    pub imu_gyro_bias_x: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub imu_gyro_bias_y: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub imu_gyro_bias_z: f32,

    /// Scale estimation
    /// Whether metric scale has been estimated
    pub scale_initialized: bool,

    /// Estimated scale if monocular
    pub scale_factor: f32,

}



impl Default for OdometryWithQuality {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::OdometryWithQuality::default())
  }
}

impl rosidl_runtime_rs::Message for OdometryWithQuality {
  type RmwMsg = super::msg::rmw::OdometryWithQuality;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        odometry: nav_msgs::msg::Odometry::into_rmw_message(std::borrow::Cow::Owned(msg.odometry)).into_owned(),
        tracking_quality: msg.tracking_quality,
        num_tracked_features: msg.num_tracked_features,
        num_keyframes: msg.num_keyframes,
        imu_available: msg.imu_available,
        imu_gyro_bias_x: msg.imu_gyro_bias_x,
        imu_gyro_bias_y: msg.imu_gyro_bias_y,
        imu_gyro_bias_z: msg.imu_gyro_bias_z,
        scale_initialized: msg.scale_initialized,
        scale_factor: msg.scale_factor,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
        odometry: nav_msgs::msg::Odometry::into_rmw_message(std::borrow::Cow::Borrowed(&msg.odometry)).into_owned(),
      tracking_quality: msg.tracking_quality,
      num_tracked_features: msg.num_tracked_features,
      num_keyframes: msg.num_keyframes,
      imu_available: msg.imu_available,
      imu_gyro_bias_x: msg.imu_gyro_bias_x,
      imu_gyro_bias_y: msg.imu_gyro_bias_y,
      imu_gyro_bias_z: msg.imu_gyro_bias_z,
      scale_initialized: msg.scale_initialized,
      scale_factor: msg.scale_factor,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      odometry: nav_msgs::msg::Odometry::from_rmw_message(msg.odometry),
      tracking_quality: msg.tracking_quality,
      num_tracked_features: msg.num_tracked_features,
      num_keyframes: msg.num_keyframes,
      imu_available: msg.imu_available,
      imu_gyro_bias_x: msg.imu_gyro_bias_x,
      imu_gyro_bias_y: msg.imu_gyro_bias_y,
      imu_gyro_bias_z: msg.imu_gyro_bias_z,
      scale_initialized: msg.scale_initialized,
      scale_factor: msg.scale_factor,
    }
  }
}


