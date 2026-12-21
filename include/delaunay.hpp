#pragma once

#include "geometry.hpp"

#include <vector>
#include <cassert>

using namespace std;

// super triangle padding coefficient
inline constexpr ld STCOEFF = 10000.0;

// O(N^2)
vector<Triangle> bowyer_watson_delaunay(vector<Vec2>& sites);
