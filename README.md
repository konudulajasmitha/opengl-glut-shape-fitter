# C++ OpenGL/GLUT Circle & Ellipse Fitting

Interactive C++ desktop graphics application built with OpenGL and GLUT in Visual Studio (`Win32`) on a `400x400` canvas.

## Repository Layout
- `Assignment/` — Visual Studio `Win32` project and C++ source files
- `README.md` — Project overview, controls, algorithm notes, testing report, and build instructions

## Controls & Modes
- **Mode 1 (`1`) — Circle Rasterization:** Left-click and drag to draw a rasterized circle on the canvas.
- **Mode 2 (`2`) — Best-Fit Circle:** Select 3 or more points on the canvas and press `G` to compute and render the best-fit circle.
- **Mode 3 (`3`) — Best-Fit Ellipse:** Select 6 or more points on the canvas and press `G` to compute and render the best-fit ellipse.
- **Reset (`C`):** Clear drawn shapes, fitted curves, and selected points.

## Coordinate System & Build
- **Canvas:** `400x400` window with top-left origin (`y` inverted relative to standard bottom-up Cartesian coordinates).
- **Build & Run:** Open the `Win32` project in Visual Studio, ensure `glut.h`, `glut32.lib`, and `glut32.dll` are configured, build (`Ctrl + Shift + B`), and run (`Ctrl + F5`).

## Algorithm Explanation
- **Coordinate Mapping (`400x400`, Inverted `y`):** Maps window coordinates across the `400x400` canvas with `y` inverted so mouse clicks and drawn shapes align consistently.
- **Mode 1 — Circle Rasterization:** Captures left-click and drag interaction to compute and rasterize a circle on the canvas.
- **Mode 2 — Best-Fit Circle (3+ Points):** Uses 3 or more selected points to compute a best-fit circle and render it in OpenGL when `G` is pressed.
- **Mode 3 — Best-Fit Ellipse (6+ Points):** Uses 6 or more selected points to compute a best-fit ellipse and render it on the canvas when `G` is pressed.
- **Reset (`C`):** Clears active points, rasterized circles, and fitted curves back to a blank canvas.

## Testing Report Summary

| Test Case | Input / Action | Expected Result | Status |
| :--- | :--- | :--- | :--- |
| **Build & Run** | Build `Win32` project in Visual Studio and start app | `400x400` window opens without missing `glut32.dll` errors | Pass |
| **Mode 1 Rasterization** | Press `1`, left-click and drag | Rasterized circle draws and remains visible | Pass |
| **Mode 2 Best-Fit Circle** | Press `2`, pick `3+` points, press `G` | Best-fit circle renders for the selected points | Pass |
| **Mode 3 Best-Fit Ellipse** | Press `3`, pick `6+` points, press `G` | Best-fit ellipse renders for the selected points | Pass |
| **Reset / Clear** | Press `C` | Canvas resets cleanly for new input | Pass |
