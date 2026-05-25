#include <iostream>
#include <chrono>
#include <opencv2/opencv.hpp>
#include <Eigen/Dense>
#include "pseudo_rgbd_slam/slam_manager.h"

using namespace pseudo_rgbd_slam;

int main(int argc, char** argv) {
  std::cout << "=== SLAM Laptop Benchmark ===" << std::endl;

  // Initialize SLAM
  SLAMManager::Config config;
  config.fx = 616.0f;
  config.fy = 616.0f;
  config.cx = 320.0f;
  config.cy = 240.0f;
  config.image_width = 640;
  config.image_height = 480;
  config.max_features = 1000;

  SLAMManager slam(config);

  // Generate synthetic frames
  int num_frames = 100;
  std::vector<double> latencies;
  
  std::cout << "Processing " << num_frames << " synthetic frames..." << std::endl;

  for (int i = 0; i < num_frames; i++) {
    // Create synthetic image
    cv::Mat image(480, 640, CV_8U);
    cv::randu(image, 0, 255);
    
    // Add some features (checkerboard pattern)
    for (int y = 0; y < 480; y += 40) {
      for (int x = 0; x < 640; x += 40) {
        if ((x / 40 + y / 40) % 2 == 0) {
          cv::circle(image, cv::Point(x, y), 5, 0, -1);
        }
      }
    }

    double timestamp = i * 0.033;  // ~30 FPS

    // Measure latency
    auto start = std::chrono::high_resolution_clock::now();
    auto state = slam.ProcessFrame(image, timestamp);
    auto end = std::chrono::high_resolution_clock::now();

    double latency_ms =
        std::chrono::duration<double, std::milli>(end - start).count();
    latencies.push_back(latency_ms);

    if (i % 20 == 0) {
      std::cout << "Frame " << i << ": " << latency_ms << "ms, "
               << "State: " << (int)state << ", "
               << "Features: " << slam.GetCurrentState().num_tracked_features
               << std::endl;
    }
  }

  // Compute statistics
  double sum = 0, min = latencies[0], max = latencies[0];
  for (double lat : latencies) {
    sum += lat;
    min = std::min(min, lat);
    max = std::max(max, lat);
  }
  double mean = sum / latencies.size();

  double variance = 0;
  for (double lat : latencies) {
    variance += (lat - mean) * (lat - mean);
  }
  double stddev = std::sqrt(variance / latencies.size());

  std::cout << "\n=== Benchmark Results ===" << std::endl;
  std::cout << "Mean latency: " << mean << " ms" << std::endl;
  std::cout << "Std dev: " << stddev << " ms" << std::endl;
  std::cout << "Min: " << min << " ms" << std::endl;
  std::cout << "Max: " << max << " ms" << std::endl;
  std::cout << "FPS: " << 1000.0 / mean << " fps" << std::endl;

  // Assess performance
  std::cout << "\n=== Assessment ===" << std::endl;
  if (mean < 33.3) {
    std::cout << "✓ Latency acceptable for 30 FPS" << std::endl;
  } else {
    std::cout << "✗ Latency too high for real-time (>33ms)" << std::endl;
  }

  if (stddev < 10) {
    std::cout << "✓ Latency variance acceptable" << std::endl;
  } else {
    std::cout << "✗ High latency variance" << std::endl;
  }

  return 0;
}
