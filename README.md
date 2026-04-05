# Midpoint Ellipse Rasterizer

Implements the midpoint ellipse algorithm to rasterize an ellipse defined by (x/16)² + (y/8)² = 45² onto a 1500x1500 BMP canvas. Only the right half (x ≥ 0) is rendered.

Built for COSC 4370 (Computer Graphics) at the University of Houston.

## Concepts
- Midpoint ellipse algorithm
- Decision parameter-based pixel plotting
- BMP file generation from scratch
- Symmetry-based rasterization

## Files
- `main.cpp` — Ellipse rasterization logic
- `BMP.h` — BMP image creation utilities
- `Report.pdf` — Implementation writeup with output

## Output
![Ellipse rasterization](result.png)
