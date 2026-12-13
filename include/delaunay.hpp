#pragma once

#include "raylib.h"

#include "geometry.hpp"

#include <algorithm>
#include <vector>
#include <cassert>
#include <array>
#include <unordered_set>
#include <cstdint>
#include <functional>

using namespace std;

// super triangle padding coefficient
inline constexpr ld STCOEFF = 10000.0;

// O(N^2)
vector<Triangle> bowyer_watson_delaunay(vector<Vec2>& sites);