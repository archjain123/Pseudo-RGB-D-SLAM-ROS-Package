#include <gtest/gtest.h>
#include <Eigen/Dense>
#include "pseudo_rgbd_slam/imu_fusion.h"

using namespace pseudo_rgbd_slam;

class IMUFusionTest : public ::testing::Test {
 protected:
  IMUFusion imu_fusion_;
  
  void SetUp() override {
    imu_fusion_.SetNoiseParameters(1e-4f, 2e-3f, 1e-5f, 1e-4f);
  }
};

TEST_F(IMUFusionTest, AddMeasurement) {
  IMUFusion::Measurement meas;
  meas.timestamp = 1.0;
  meas.gyro = Eigen::Vector3f(0.01f, 0.01f, 0.01f);
  meas.accel = Eigen::Vector3f(0.0f, 0.0f, 9.81f);
  
  EXPECT_NO_THROW(imu_fusion_.AddMeasurement(meas));
}

TEST_F(IMUFusionTest, PreintegrationResult) {
  // Add multiple measurements
  for (int i = 0; i < 10; i++) {
    IMUFusion::Measurement meas;
    meas.timestamp = i * 0.005;
    meas.gyro = Eigen::Vector3f::Zero();
    meas.accel = Eigen::Vector3f(0.0f, 0.0f, 9.81f);
    imu_fusion_.AddMeasurement(meas);
  }
  
  auto result = imu_fusion_.GetPreintegration();
  
  // Check that result is valid
  EXPECT_GT(result.time_delta, 0.0);
}

TEST_F(IMUFusionTest, BiasEstimate) {
  IMUFusion::BiasEstimate bias;
  bias.gyro_bias = Eigen::Vector3f(0.001f, 0.001f, 0.001f);
  bias.accel_bias = Eigen::Vector3f(0.01f, 0.01f, 0.0f);
  
  imu_fusion_.UpdateBiasEstimate(bias);
  
  auto est_bias = imu_fusion_.GetBiasEstimate();
  EXPECT_LT((est_bias.gyro_bias - bias.gyro_bias).norm(), 0.01f);
}

TEST_F(IMUFusionTest, Reset) {
  IMUFusion::Measurement meas;
  meas.timestamp = 1.0;
  meas.gyro = Eigen::Vector3f(0.01f, 0.01f, 0.01f);
  meas.accel = Eigen::Vector3f(0.0f, 0.0f, 9.81f);
  
  imu_fusion_.AddMeasurement(meas);
  imu_fusion_.Reset();
  
  // After reset, should have no measurements
  auto result = imu_fusion_.GetPreintegration();
  EXPECT_EQ(result.time_delta, 0.0);
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
