#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};


#[link(name = "pseudo_rgbd_slam__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__pseudo_rgbd_slam__msg__OdometryWithQuality() -> *const std::ffi::c_void;
}

#[link(name = "pseudo_rgbd_slam__rosidl_generator_c")]
extern "C" {
    fn pseudo_rgbd_slam__msg__OdometryWithQuality__init(msg: *mut OdometryWithQuality) -> bool;
    fn pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<OdometryWithQuality>, size: usize) -> bool;
    fn pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<OdometryWithQuality>);
    fn pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<OdometryWithQuality>, out_seq: *mut rosidl_runtime_rs::Sequence<OdometryWithQuality>) -> bool;
}

// Corresponds to pseudo_rgbd_slam__msg__OdometryWithQuality
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct OdometryWithQuality {

    // This member is not documented.
    #[allow(missing_docs)]
    pub header: std_msgs::msg::rmw::Header,

    /// Standard odometry message
    pub odometry: nav_msgs::msg::rmw::Odometry,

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
    unsafe {
      let mut msg = std::mem::zeroed();
      if !pseudo_rgbd_slam__msg__OdometryWithQuality__init(&mut msg as *mut _) {
        panic!("Call to pseudo_rgbd_slam__msg__OdometryWithQuality__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for OdometryWithQuality {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { pseudo_rgbd_slam__msg__OdometryWithQuality__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for OdometryWithQuality {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for OdometryWithQuality where Self: Sized {
  const TYPE_NAME: &'static str = "pseudo_rgbd_slam/msg/OdometryWithQuality";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__pseudo_rgbd_slam__msg__OdometryWithQuality() }
  }
}


