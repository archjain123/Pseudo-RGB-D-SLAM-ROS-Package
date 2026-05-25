#!/usr/bin/env python3
"""
Evaluate SLAM trajectory accuracy using ATE (Absolute Trajectory Error)
and RPE (Relative Pose Error) metrics.

Usage:
  python3 evaluate_ate.py estimated_trajectory.txt ground_truth.txt
"""

import numpy as np
import sys
from pathlib import Path


def read_trajectory(filename):
    """
    Read trajectory file (TUM format):
    timestamp tx ty tz qx qy qz qw
    """
    trajectory = {}
    try:
        with open(filename, 'r') as f:
            for line in f:
                if line.startswith('#'):
                    continue
                parts = line.strip().split()
                if len(parts) >= 8:
                    timestamp = float(parts[0])
                    position = np.array([float(x) for x in parts[1:4]])
                    quaternion = np.array([float(x) for x in parts[4:8]])
                    trajectory[timestamp] = {
                        'position': position,
                        'quaternion': quaternion
                    }
    except FileNotFoundError:
        print(f"Error: File not found: {filename}")
        return None
    
    return trajectory


def align_trajectories(estimated, ground_truth):
    """
    Align estimated trajectory to ground truth (scale + translation + rotation)
    """
    # Find common timestamps
    est_times = set(estimated.keys())
    gt_times = set(ground_truth.keys())
    common_times = sorted(est_times & gt_times)
    
    if len(common_times) < 3:
        print("Error: Not enough common timestamps for alignment")
        return None, None
    
    # Extract positions
    est_pos = np.array([estimated[t]['position'] for t in common_times])
    gt_pos = np.array([ground_truth[t]['position'] for t in common_times])
    
    # Compute mean
    est_mean = np.mean(est_pos, axis=0)
    gt_mean = np.mean(gt_pos, axis=0)
    
    # Compute scale
    est_centered = est_pos - est_mean
    gt_centered = gt_pos - gt_mean
    
    scale = np.linalg.norm(gt_centered) / np.linalg.norm(est_centered)
    
    # Compute rotation via SVD
    H = est_centered.T @ gt_centered
    U, S, Vt = np.linalg.svd(H)
    R = (Vt.T @ U.T)
    
    # Align
    est_aligned = (scale * (est_pos @ R.T)).T
    translation = gt_mean.T - est_aligned.T[:, 0:1]
    est_aligned = est_aligned.T + translation.T
    
    return est_aligned, gt_pos


def compute_ate(estimated, ground_truth):
    """Compute Absolute Trajectory Error"""
    common_times = sorted(set(estimated.keys()) & set(ground_truth.keys()))
    
    if len(common_times) == 0:
        print("Error: No common timestamps")
        return None
    
    errors = []
    for t in common_times:
        est_pos = estimated[t]['position']
        gt_pos = ground_truth[t]['position']
        error = np.linalg.norm(est_pos - gt_pos)
        errors.append(error)
    
    errors = np.array(errors)
    
    return {
        'mean': np.mean(errors),
        'std': np.std(errors),
        'min': np.min(errors),
        'max': np.max(errors),
        'rmse': np.sqrt(np.mean(errors**2))
    }


def compute_rpe(estimated, ground_truth, delta_time=1.0):
    """Compute Relative Pose Error (RPE) over fixed time delta"""
    common_times = sorted(set(estimated.keys()) & set(ground_truth.keys()))
    
    errors = []
    for i in range(len(common_times) - 1):
        t1 = common_times[i]
        t2 = common_times[i + 1]
        
        if t2 - t1 < delta_time - 0.01:
            continue
        
        est_pos1 = estimated[t1]['position']
        est_pos2 = estimated[t2]['position']
        est_delta = np.linalg.norm(est_pos2 - est_pos1)
        
        gt_pos1 = ground_truth[t1]['position']
        gt_pos2 = ground_truth[t2]['position']
        gt_delta = np.linalg.norm(gt_pos2 - gt_pos1)
        
        error = np.abs(est_delta - gt_delta)
        errors.append(error)
    
    if not errors:
        return None
    
    errors = np.array(errors)
    
    return {
        'mean': np.mean(errors),
        'std': np.std(errors),
        'min': np.min(errors),
        'max': np.max(errors),
        'rmse': np.sqrt(np.mean(errors**2))
    }


def main():
    if len(sys.argv) < 3:
        print("Usage: python3 evaluate_ate.py estimated_trajectory.txt ground_truth.txt")
        print("Format: timestamp x y z qx qy qz qw")
        sys.exit(1)
    
    est_file = sys.argv[1]
    gt_file = sys.argv[2]
    
    print("Loading trajectories...")
    estimated = read_trajectory(est_file)
    ground_truth = read_trajectory(gt_file)
    
    if not estimated or not ground_truth:
        sys.exit(1)
    
    print(f"Estimated: {len(estimated)} poses")
    print(f"Ground truth: {len(ground_truth)} poses")
    
    # Compute ATE
    ate = compute_ate(estimated, ground_truth)
    
    print("\n=== Absolute Trajectory Error (ATE) ===")
    print(f"Mean: {ate['mean']:.4f} m")
    print(f"Std:  {ate['std']:.4f} m")
    print(f"RMSE: {ate['rmse']:.4f} m")
    print(f"Min:  {ate['min']:.4f} m")
    print(f"Max:  {ate['max']:.4f} m")
    
    # Compute RPE
    for delta in [0.5, 1.0, 5.0]:
        rpe = compute_rpe(estimated, ground_truth, delta)
        if rpe:
            print(f"\n=== Relative Pose Error (RPE) - {delta}s ===")
            print(f"Mean: {rpe['mean']:.4f} m")
            print(f"Std:  {rpe['std']:.4f} m")
            print(f"RMSE: {rpe['rmse']:.4f} m")
    
    # Assessment
    print("\n=== Assessment ===")
    if ate['rmse'] < 0.05:
        print("✓ Excellent accuracy (RMSE < 5cm)")
    elif ate['rmse'] < 0.1:
        print("✓ Good accuracy (RMSE < 10cm)")
    elif ate['rmse'] < 0.2:
        print("△ Acceptable accuracy (RMSE < 20cm)")
    else:
        print("✗ Poor accuracy (RMSE > 20cm)")


if __name__ == '__main__':
    main()
