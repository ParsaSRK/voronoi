#pragma once

#include "raylib.h"
#include <vector>
#include <cmath>

using namespace std;

const float MARGIN = 50.f;
const float EPS = 1e-5f;
using u64 = std::size_t;

using Polygon = vector<Vector2>;

struct Circle {
    Vector2 o;
    float r;
};

inline void drawPolygon(const Polygon& p, Color color) {
    if (p.size() < 2) return;

    for (size_t i = 0; i < p.size(); ++i) {
        DrawLineEx(p[i], p[(i + 1) % p.size()], 1.0f, color);
    }
}

inline void fillPolygon(const Polygon& p, Color color) {
    if (p.size() < 3) return;

    DrawTriangleFan(p.data(), static_cast<int>(p.size()), color);
}

inline float norm(Vector2 v) {
    return v.x*v.x + v.y*v.y;
}

inline float cross(Vector2 u, Vector2 v) {
    return u.x*v.y - u.y*v.x;
}

inline double cross64(Vector2 u, Vector2 v) {
    return static_cast<double>(u.x) * v.y - static_cast<double>(u.y) * v.x;
}

inline float dot(Vector2 u, Vector2 v) {
    return u.x*v.x + u.y*v.y;
}

inline Vector2 operator-(Vector2 u, Vector2 v) {
    return {u.x-v.x, u.y-v.y};
}

inline Vector2 operator+(Vector2 u, Vector2 v) {
    return {u.x+v.x, u.y+v.y};
}

inline Vector2 operator*(Vector2 u, float s) {
    return {u.x*s, u.y*s};
}

inline Vector2 operator*(float s, Vector2 u) {
    return {u.x*s, u.y*s};
}

inline Vector2 operator/(Vector2 u, float s) {
    return u * (1/s);
}

inline bool operator==(Vector2 u, Vector2 v) {
    return abs(u.x-v.x) < EPS && abs(u.y-v.y) < EPS;
}

inline Vector2 operator-(Vector2 u) {
    return {-u.x, -u.y};
}

inline Circle circumcenter(Vector2 A, Vector2 B, Vector2 C) {
    auto u = A-B;
    auto v = B-C;

    auto det = cross(u, v);
    if (abs(det) < 1e-6f) return {{-1.f, -1.f}, 0.f};
    auto e = (norm(A) - norm(B)) / 2.f;
    auto f = (norm(B) - norm(C)) / 2.f;

    auto x = (e*v.y - u.y*f)/det;
    auto y = (u.x*f - e*v.x)/det;

    Vector2 O{x, y};

    return {O, norm(A-O)};
}
