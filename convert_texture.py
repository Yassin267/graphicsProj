#!/usr/bin/env python3
"""Convert gravel.jpg to gravel.ppm using pillow"""

import sys

# Try PIL
try:
    from PIL import Image
    
    try:
        img = Image.open('textures/gravel.jpg')
        # Resize to reasonable size
        img = img.resize((512, 512), Image.Resampling.LANCZOS)
        # Ensure RGB
        if img.mode != 'RGB':
            img = img.convert('RGB')
        # Save as PPM
        img.save('textures/gravel.ppm')
        print(f"✓ Converted gravel.jpg to gravel.ppm ({img.size[0]}x{img.size[1]})")
        sys.exit(0)
    except Exception as e:
        print(f"Error: {e}", file=sys.stderr)
        sys.exit(1)
except ImportError:
    print("PIL not installed", file=sys.stderr)
    sys.exit(1)
