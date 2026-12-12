# C++ OpenGL/GLUT Circle & Ellipse Fitting

An interactive C++ desktop graphics application built with OpenGL and GLUT in Visual Studio (`Win32`) on a `400x400` canvas for drawing and fitting geometric shapes.

## Features

- **Mode 1 — Circle Rasterization (`1`):** Click and drag with the left mouse button to draw a circle and keep it displayed on screen until cleared.
- **Mode 2 — Best-Fit Circle (`2`):** Select 3 or more points on the `400x400` grid/canvas and press `G` (or `g`) to compute and render the fitted circle (`CircleFitter`).
- **Mode 3 — Best-Fit Ellipse (`3`):** Select 6 or more points on the grid/canvas and press `G` (or `g`) to compute and render a rotated fitted ellipse (`EllipseFitter`) using parametric line segments (`GL_LINE_LOOP`).
- **Canvas Controls:**
  - `1` — Switch to Mode 1 (Circle Rasterization)
  - `2` — Switch to Mode 2 (Best-Fit Circle)
  - `3` — Switch to Mode 3 (Best-Fit Ellipse)
  - `G` / `g` — Run circle or ellipse fitting for the selected points
  - `C` / `c` — Clear selected points and drawn/fitted shapes
  - `ESC` — Exit the application

## Coordinate System & Project Structure

- **Coordinate Origin:** The canvas origin `(0, 0)` is at the top-left, so `y` coordinates are inverted (`_height - y`) when rendering in OpenGL.
- **Key Files:**
  - `main.cpp` — Application entry point and GLUT loop setup
  - `Canvas.h` / `Canvas.cpp` — Base canvas abstraction and drawing helpers
  - `MyCanvas.h` / `MyCanvas.cpp` — Mode management, input handling, and persistent shape rendering
  - `GridModel.h` / `GridModel.cpp` — `400x400` grid representation and point selection
  - `CircleFitter.h` / `CircleFitter.cpp` — Circle fitting logic (`FittedCircle`)
  - `EllipseFitter.h` / `EllipseFitter.cpp` — Ellipse fitting logic (`FittedEllipse`)

## Build & Run (Visual Studio, Win32)

1. Open the solution/project in Visual Studio with the platform set to **Win32**.
2. Ensure `glut32.lib` / `opengl32.lib` / `glu32.lib` are linked and `glut32.dll` is accessible in the output/executable directory.
3. Build with **Build > Build Solution** (`Ctrl + Shift + B`) and run with **Start Without Debugging** (`Ctrl + F5`).
