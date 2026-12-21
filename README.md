# Voronoi
Implementation and visualization of four Voronoi diagram construction algorithms in C++ using raylib.

![Voronoi Diagram](report/figures/readme-picture.png)

## Algorithms
- Brute-Force Circumcircles - O(N^4)
- Sutherland-Hodgman Polygon Clipping - O(N^3)
- Fast Half-Plane Intersection - O(N^2 log(N))
- Half-Plane Intersection via Bowyer-Watson Delaunay Triangulation - O(N^2)

## Build and Run

Requires C++17 compiler, CMake 3.22+, and raylib's platform dependencies.
Raylib is included in the repository.
```
git clone https://github.com/ParsaSR/voronoi.git
cd voronoi

cmake --preset release
cmake --build build/release
./build/release/voronoi
```

## Report
The `report/` directory contains a detailed explanation of the algorithms,
their mathematical foundations, pseudocode, and time complexity analysis.
