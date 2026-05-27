#!/usr/bin/env python3
"""
Generate a high-quality checkerboard calibration pattern.
Saves as PNG for printing.
"""

from PIL import Image
from pathlib import Path


def generate_checkerboard(width, height, square_size_px=100, filename_prefix='checkerboard'):
    """
    Generate a checkerboard calibration pattern.
    
    Args:
        width: Number of corners horizontally
        height: Number of corners vertically
        square_size_px: Size of each square in pixels
        filename_prefix: Output filename prefix
    """
    # Calculate image size
    img_width = (width - 1) * square_size_px
    img_height = (height - 1) * square_size_px
    
    # Create image with white border
    bordered_width = img_width + 200
    bordered_height = img_height + 200
    image = Image.new('RGB', (bordered_width, bordered_height), color='white')
    pixels = image.load()
    
    # Draw checkerboard
    for i in range(width - 1):
        for j in range(height - 1):
            x_start = 100 + i * square_size_px
            y_start = 100 + j * square_size_px
            x_end = x_start + square_size_px
            y_end = y_start + square_size_px
            
            # Alternate black and white
            if (i + j) % 2 == 0:
                color = (0, 0, 0)  # Black
                for x in range(x_start, x_end):
                    for y in range(y_start, y_end):
                        pixels[x, y] = color
    
    # Save PNG
    png_path = Path(filename_prefix + ".png")
    png_path.parent.mkdir(parents=True, exist_ok=True)
    image.save(str(png_path), dpi=(300, 300))
    print(f"✓ Saved: {png_path}")
    print(f"  Size: {bordered_width}x{bordered_height} pixels ({width}x{height} corners)")
    
    return image


if __name__ == "__main__":
    print("Generating 9x7 checkerboard pattern (standard size for camera calibration)...")
    generate_checkerboard(width=9, height=7, square_size_px=100, 
                          filename_prefix='gazebo_models/checkerboard_9x7')
    print("\nTo use:")
    print("1. Print the PNG at high quality (300 DPI recommended)")
    print("2. Mount on a rigid white board or foam board")
    print("3. Run calibration:")
    print("   python3 scripts/calibrate_camera.py --camera-index 0 --num-images 20")
