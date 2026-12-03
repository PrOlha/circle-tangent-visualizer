# Circle Tangent Visualizer

A C++ geometric solver and 2D visualizer that computes and renders all possible common tangent lines between two user-defined circles. Built using modern C++ and SFML 3[Uploading main.cpp…]()
.

## Features

* **Exact Analytic Geometry:** Computes exact points of tangency (`p1`, `p2`) and direction vectors for both external and internal common tangents.
* **Comprehensive Edge Case Handling:**
  * Separate circles (4 common tangents)
  * Externally tangent circles (3 common tangents)
  * Intersecting circles (2 common tangents)
  * Internally tangent circles (1 common tangent)
  * Nested or concentric circles (0 common tangents)
  * Identical overlapping circles (detects infinite tangents) and input validation for non-positive radii.
* **Dynamic Viewport Scaling:** Automatically calculates bounding boxes and configures the SFML `View` (with a standard mathematical bottom-up Y-axis orientation) so circles of any scale or coordinates fit neatly inside the window.
* **Visual & Console Output:** Renders circles, tangent lines, and distinct markers for each tangency point in an 800×600 window while printing precise 2-decimal coordinates to the console.

## Tech Stack

* **Language:** C++17
* **Graphics & Windowing:** SFML 3.0 (`SFML/Graphics.hpp`)
* **Build System:** CMake
<img width="792" height="631" alt="demo" src="https://github.com/user-attachments/assets/38972313-0ed9-4d5a-8887-6dcd7f75a079" />
