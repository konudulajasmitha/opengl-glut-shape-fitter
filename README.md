# C++ OpenGL/GLUT Circle & Ellipse Fitting

Interactive C++ desktop graphics application built with OpenGL and GLUT in Visual Studio (`Win32`) on a `400x400` canvas.

## Repository Layout
- `Assignment/` — Visual Studio `Win32` project and C++ source files
- `README.md` — Project overview, controls, and build notes

## Controls & Modes
- **Mode 1 (`1`) — Circle Rasterization:** Left-click and drag to draw a rasterized circle on the canvas.
- **Mode 2 (`2`) — Best-Fit Circle:** Select 3 or more points on the canvas and press `G` to compute and render the best-fit circle.
- **Mode 3 (`3`) — Best-Fit Ellipse:** Select 6 or more points on the canvas and press `G` to compute and render the best-fit ellipse.
- **Reset (`C`):** Clear drawn shapes, fitted curves, and selected points.

## Coordinate System & Build
- **Canvas:** `400x400` window with top-left origin (`y` inverted relative to standard bottom-up Cartesian coordinates).
- **Build & Run:** Open the `Win32` project in Visual Studio, ensure `glut.h`, `glut32.lib`, and `glut32.dll` are configured, build (`Ctrl + Shift + B`), and run (`Ctrl + F5`).
