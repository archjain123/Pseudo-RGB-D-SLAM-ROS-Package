#include <gtest/gtest.h>
#include <Eigen/Dense>
#include "pseudo_rgbd_slam/imu_fusion.h"

using namespace pseudo_rgbd_slam;

class IMUSyncTest : public ::testing::Test {
 protected:
  void SetUp() override {
    // Setup test
  }
};

TEST_F(IMUSyncTest, TimeOffsetDetection) {
  double camera_ts = 100.0;
  double imu_ts = 100.008;  // 8ms offset
  
  double offset = IMUFusion::CheckTimeSynchronization(camera_ts, imu_ts);
  
  EXPECT_LT(offset, 0.01);  // Should be less than 10ms
  EXPECT_NEAR(offset, 0.008, 1e-6);
}

TEST_F(IMUSyncTest, TimeSync_WellSynchronized) {
  double camera_ts = 50.0;
  double imu_ts = 50.002;  // 2ms offset
  
  double offset = IMUFusion::CheckTimeSynchronization(camera_ts, imu_ts);
  
  EXPECT_LT(offset, 0.01);
  EXPECT_NEAR(offset, 0.002, 1e-6);
}

TEST_F(IMUSyncTest, TimeSync_OutOfSync) {
  double camera_ts = 30.0;
  double imu_ts = 30.1;  // 100ms offset - OUT OF SYNC
  
  double offset = IMUFusion::CheckTimeSynchronization(camera_ts, imu_ts);
  
  EXPECT_GT(offset, 0.05);  // Should flag as out of sync
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
