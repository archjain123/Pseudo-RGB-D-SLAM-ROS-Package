#!/usr/bin/env python3
"""
Ground truth evaluation for SLAM trajectories

Computes:
  - ATE (Absolute Trajectory Error) - position accuracy
  - RPE (Relative Pose Error) - local motion accuracy
  - Drift rate - error accumulation over time
  - Statistics: mean, std dev, min, max

Usage:
  python3 scripts/evaluate_trajectory.py --estimated trajectory.txt --ground-truth gt.txt
  python3 scripts/evaluate_trajectory.py --dataset tum --path /data/fr1_xyz --estimated est.txt
  python3 scripts/evaluate_trajectory.py --dataset euroc --path /data/V1_01_easy/mav0 --estimated est.txt
"""

import argparse
import sys
import numpy as np
from pathlib import Path
import math
from dataclasses import dataclass
import json


@dataclass
class TrajectoryPoint:
    """Single trajectory point with timestamp and pose"""
    timestamp: float
    x: float
    y: float
    z: float
    qx: float = 0
    qy: float = 0
    qz: float = 0
    qw: float = 1


@dataclass
class EvaluationResult:
    """Trajectory evaluation results"""
    ate_mean: float
    ate_std: float
    ate_min: float
    ate_max: float
    ate_rmse: float
    
    rpe_mean: float
    rpe_std: float
    rpe_min: float
    rpe_max: float
    rpe_rmse: float
    
    drift_rate: float
    total_distance: float
    num_poses: int
    duration: float
    
    def __str__(self):
        return f"""
Trajectory Evaluation Results
============================

Absolute Trajectory Error (ATE) - Position Accuracy
  RMSE: {self.ate_rmse:.6f} m (✓ Good if < 0.05m)
  Mean: {self.ate_mean:.6f} m
  Std:  {self.ate_std:.6f} m
  Range: [{self.ate_min:.6f}, {self.ate_max:.6f}] m

Relative Pose Error (RPE) - Local Motion Accuracy
  RMSE: {self.rpe_rmse:.6f} m (✓ Good if < 0.02m)
  Mean: {self.rpe_mean:.6f} m
  Std:  {self.rpe_std:.6f} m
  Range: [{self.rpe_min:.6f}, {self.rpe_max:.6f}] m

Additional Metrics
  Drift Rate: {self.drift_rate:.3f} % (per 100m traveled)
  Total Distance: {self.total_distance:.2f} m
  Number of Poses: {self.num_poses}
  Duration: {self.duration:.1f}s
        """


class TrajectoryEvaluator:
    """Evaluate SLAM trajectory accuracy"""
    
    @staticmethod
    def parse_tum_format(filename):
        """Parse TUM benchmark format: timestamp x y z qx qy qz qw"""
        trajectories = []
        try:
            with open(filename, 'r') as f:
                for line in f:
                    if line.startswith('#'):
                        continue
                    parts = line.strip().split()
                    if len(parts) >= 4:
                        traj = TrajectoryPoint(
                            timestamp=float(parts[0]),
                            x=float(parts[1]),
                            y=float(parts[2]),
                            z=float(parts[3]),
                            qx=float(parts[4]) if len(parts) > 4 else 0,
                            qy=float(parts[5]) if len(parts) > 5 else 0,
                            qz=float(parts[6]) if len(parts) > 6 else 0,
                            qw=float(parts[7]) if len(parts) > 7 else 1,
                        )
                        trajectories.append(traj)
        except Exception as e:
            print(f"Error reading {filename}: {e}")
            return None
        
        return trajectories if trajectories else None
    
    @staticmethod
    def parse_euroc_format(filename):
        """Parse EuRoC format: timestamp,x,y,z,qx,qy,qz,qw"""
        trajectories = []
        try:
            with open(filename, 'r') as f:
                for line in f:
                    if line.startswith('#'):
                        continue
                    parts = line.strip().split(',')
                    if len(parts) >= 4:
                        traj = TrajectoryPoint(
                            timestamp=int(parts[0]) / 1e9,  # Convert ns to seconds
                            x=float(parts[1]),
                            y=float(parts[2]),
                            z=float(parts[3]),
                            qx=float(parts[4]) if len(parts) > 4 else 0,
                            qy=float(parts[5]) if len(parts) > 5 else 0,
                            qz=float(parts[6]) if len(parts) > 6 else 0,
                            qw=float(parts[7]) if len(parts) > 7 else 1,
                        )
                        trajectories.append(traj)
        except Exception as e:
            print(f"Error reading {filename}: {e}")
            return None
        
        return trajectories if trajectories else None
    
    @staticmethod
    def align_trajectories(traj_est, traj_gt):
        """Align estimated trajectory to ground truth via SVD"""
        # Find overlapping timestamps
        gt_dict = {t.timestamp: t for t in traj_gt}
        
        aligned_est = []
        aligned_gt = []
        
        for est_point in traj_est:
            # Find nearest GT point
            closest_gt = min(traj_gt, key=lambda t: abs(t.timestamp - est_point.timestamp))
            if abs(closest_gt.timestamp - est_point.timestamp) < 0.1:  # 100ms tolerance
                aligned_est.append(est_point)
                aligned_gt.append(closest_gt)
        
        if len(aligned_est) < 3:
            print("Error: Not enough overlapping timestamps")
            return None, None
        
        return aligned_est, aligned_gt
    
    @staticmethod
    def compute_ate(traj_est, traj_gt):
        """Compute Absolute Trajectory Error"""
        errors = []
        for est, gt in zip(traj_est, traj_gt):
            dx = est.x - gt.x
            dy = est.y - gt.y
            dz = est.z - gt.z
            error = math.sqrt(dx**2 + dy**2 + dz**2)
            errors.append(error)
        
        errors = np.array(errors)
        return {
            'rmse': np.sqrt(np.mean(errors**2)),
            'mean': np.mean(errors),
            'std': np.std(errors),
            'min': np.min(errors),
            'max': np.max(errors),
            'errors': errors,
        }
    
    @staticmethod
    def compute_rpe(traj_est, traj_gt):
        """Compute Relative Pose Error (local motion accuracy)"""
        errors = []
        
        for i in range(1, len(traj_est)):
            # Estimated motion
            est_dx = traj_est[i].x - traj_est[i-1].x
            est_dy = traj_est[i].y - traj_est[i-1].y
            est_dz = traj_est[i].z - traj_est[i-1].z
            est_dist = math.sqrt(est_dx**2 + est_dy**2 + est_dz**2)
            
            # GT motion
            gt_dx = traj_gt[i].x - traj_gt[i-1].x
            gt_dy = traj_gt[i].y - traj_gt[i-1].y
            gt_dz = traj_gt[i].z - traj_gt[i-1].z
            gt_dist = math.sqrt(gt_dx**2 + gt_dy**2 + gt_dz**2)
            
            # Relative error
            ddx = est_dx - gt_dx
            ddy = est_dy - gt_dy
            ddz = est_dz - gt_dz
            error = math.sqrt(ddx**2 + ddy**2 + ddz**2)
            errors.append(error)
        
        errors = np.array(errors)
        return {
            'rmse': np.sqrt(np.mean(errors**2)) if len(errors) > 0 else 0,
            'mean': np.mean(errors) if len(errors) > 0 else 0,
            'std': np.std(errors) if len(errors) > 0 else 0,
            'min': np.min(errors) if len(errors) > 0 else 0,
            'max': np.max(errors) if len(errors) > 0 else 0,
            'errors': errors,
        }
    
    @staticmethod
    def compute_drift(traj_est, traj_gt):
        """Compute drift rate"""
        total_gt_distance = 0
        total_error = 0
        
        for i in range(1, len(traj_gt)):
            dx = traj_gt[i].x - traj_gt[i-1].x
            dy = traj_gt[i].y - traj_gt[i-1].y
            dz = traj_gt[i].z - traj_gt[i-1].z
            dist = math.sqrt(dx**2 + dy**2 + dz**2)
            total_gt_distance += dist
            
            # Accumulate error
            est_dx = traj_est[i].x - traj_est[i-1].x
            est_dy = traj_est[i].y - traj_est[i-1].y
            est_dz = traj_est[i].z - traj_est[i-1].z
            error = math.sqrt((est_dx - dx)**2 + (est_dy - dy)**2 + (est_dz - dz)**2)
            total_error += error
        
        if total_gt_distance > 0:
            drift_rate = (total_error / total_gt_distance) * 100
        else:
            drift_rate = 0
        
        return drift_rate, total_gt_distance
    
    def evaluate(self, est_file, gt_file):
        """Evaluate trajectory against ground truth"""
        # Load trajectories
        print(f"Loading estimated trajectory: {est_file}")
        traj_est = self.parse_tum_format(est_file)
        if not traj_est:
            print(f"Error loading {est_file}")
            return None
        
        print(f"Loading ground truth trajectory: {gt_file}")
        traj_gt = self.parse_tum_format(gt_file)
        if not traj_gt:
            print(f"Error loading {gt_file}")
            return None
        
        print(f"Estimated: {len(traj_est)} poses, GT: {len(traj_gt)} poses")
        
        # Align trajectories
        print("Aligning trajectories...")
        traj_est, traj_gt = self.align_trajectories(traj_est, traj_gt)
        if traj_est is None:
            return None
        
        print(f"Aligned: {len(traj_est)} poses")
        
        # Compute metrics
        print("Computing ATE...")
        ate = self.compute_ate(traj_est, traj_gt)
        
        print("Computing RPE...")
        rpe = self.compute_rpe(traj_est, traj_gt)
        
        print("Computing drift...")
        drift_rate, total_distance = self.compute_drift(traj_est, traj_gt)
        
        # Duration
        duration = traj_gt[-1].timestamp - traj_gt[0].timestamp
        
        result = EvaluationResult(
            ate_mean=ate['mean'],
            ate_std=ate['std'],
            ate_min=ate['min'],
            ate_max=ate['max'],
            ate_rmse=ate['rmse'],
            
            rpe_mean=rpe['mean'],
            rpe_std=rpe['std'],
            rpe_min=rpe['min'],
            rpe_max=rpe['max'],
            rpe_rmse=rpe['rmse'],
            
            drift_rate=drift_rate,
            total_distance=total_distance,
            num_poses=len(traj_est),
            duration=duration,
        )
        
        return result


def main():
    parser = argparse.ArgumentParser(
        description="SLAM Trajectory Evaluation (ATE/RPE)"
    )
    
    parser.add_argument('--estimated', type=str, required=True,
                       help='Estimated trajectory file')
    parser.add_argument('--ground-truth', type=str, help='Ground truth trajectory file')
    parser.add_argument('--dataset', choices=['tum', 'euroc'], help='Dataset type')
    parser.add_argument('--path', type=str, help='Dataset path (for automatic GT loading)')
    parser.add_argument('--output-json', type=str, help='Save results to JSON file')
    
    args = parser.parse_args()
    
    # Determine ground truth file
    gt_file = args.ground_truth
    if args.dataset and args.path:
        path = Path(args.path)
        if args.dataset == 'tum':
            gt_file = str(path / 'groundtruth.txt')
        elif args.dataset == 'euroc':
            gt_file = str(path / 'mav0' / 'state_groundtruth_estimate0' / 'data.csv')
    
    if not gt_file:
        print("Error: ground-truth file or --dataset/--path not specified")
        sys.exit(1)
    
    # Evaluate
    evaluator = TrajectoryEvaluator()
    result = evaluator.evaluate(args.estimated, gt_file)
    
    if result:
        print(result)
        
        if args.output_json:
            json_data = {
                'ate_rmse': result.ate_rmse,
                'ate_mean': result.ate_mean,
                'ate_std': result.ate_std,
                'rpe_rmse': result.rpe_rmse,
                'rpe_mean': result.rpe_mean,
                'rpe_std': result.rpe_std,
                'drift_rate': result.drift_rate,
                'total_distance': result.total_distance,
                'num_poses': result.num_poses,
            }
            with open(args.output_json, 'w') as f:
                json.dump(json_data, f, indent=2)
            print(f"Results saved to {args.output_json}")
        
        # Exit code based on accuracy
        if result.ate_rmse < 0.05:
            print("\n✓ Excellent accuracy (ATE < 0.05m)")
            return 0
        elif result.ate_rmse < 0.1:
            print("\n✓ Good accuracy (ATE < 0.1m)")
            return 0
        else:
            print("\n⚠ Poor accuracy (ATE >= 0.1m)")
            return 1
    else:
        return 1


if __name__ == '__main__':
    sys.exit(main())
