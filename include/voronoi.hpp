#pragma once

#include "geometry.hpp"

#include "raylib.h"

#include <algorithm>
#include <vector>
#include <deque>
#include <cassert>
#include <unordered_set>
#include <functional>

using DELAUNAY_FUNC = function<vector<Triangle> (vector<Vec2>&)>;

// intersects all the half planes in hps around point A. O(NlogN)
Polygon hpi_intersect(Vec2 A, vector<HalfPlane>& hps);

// O(N^4)
vector<Polygon> naive_voronoi(const vector<Vec2>& sites);

// O(N^3)
vector<Polygon> sutherland_hodgman_voronoi(const vector<Vec2>& sites);

// O(N^2LogN)
vector<Polygon> direct_hpi_voronoi(const vector<Vec2>& sites);

// O(NlogN + O(Delaunay))
// O(N^2logN) for collinear points
vector<Polygon> hpi_via_delaunay_voronoi(vector<Vec2>& sites, DELAUNAY_FUNC delaunay);