#pragma once

#include "raylib.h"

#include <vector>
#include <cmath>
#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>

using namespace std;

using u64 = std::size_t;
using ld = double;

inline constexpr ld MARGIN = 50;
inline constexpr ld PADDING = 10;
inline constexpr ld EPS = 1e-6;

struct Vec2{
    ld x;
    ld y;

    Vec2(ld x, ld y) : x{x}, y{y} {};
    Vec2() : x{0.0L}, y{0.0L} {};

    ld dot(Vec2 v) const {
        return x*v.x + y*v.y;
    }
    ld norm2() const {
        return dot(*this);
    }
    ld norm() const {
        return sqrt(norm2());
    }
    ld cross(Vec2 v) const {
        return x*v.y - v.x*y;
    }
    Vec2 operator+(Vec2 v) const {
        return {x + v.x, y + v.y};
    }
    Vec2 operator-() const {
        return {-x, -y};
    }
    Vec2 operator-(Vec2 v) const {
        return *this + (-v);
    }
    Vec2 operator*(ld s) const {
        return {s*x, s*y};
    }
    Vec2 operator/(ld s) const {
        return *this * (1/s);
    }
    bool operator==(Vec2 v) const {
        return (*this-v).norm2() <= EPS*EPS;
    }

    friend Vec2 operator*(ld s, Vec2 v) {
        return v * s;
    }

    operator Vector2() const{
        return {static_cast<float>(x), static_cast<float>(y)};
    }

    friend ostream& operator<<(ostream& out, Vec2 v) {
        out << "(" << v.x << ", " << v.y << ")";
        return out;
    }
};

using Polygon = vector<Vec2>;

struct Circle {
    Vec2 o;     // origin
    ld r2;      // radius^2

    Circle(Vec2 o, ld r2) : o{o}, r2{r2} {}

    Circle(Vec2 A, Vec2 B, Vec2 C) {
        Vec2 u = B-A;
        Vec2 v = C-A;

        ld det = 2 * u.cross(v);
        assert(det != 0);

        ld e = B.norm2() - A.norm2();
        ld f = C.norm2() - A.norm2();

        o = {
            (e*v.y - u.y*f) / det,
            (u.x*f - e*v.x) / det
        };
        r2 = (o-A).norm2();
    }

    bool contains(Vec2 p) const {
        return (p-o).norm2() < r2;
    }
};

struct Triangle {
    array<u64, 3> v;    // sorted indices of points in sites
    Circle circum;      // circumcircle of the triangle

    Triangle(u64 a, u64 b, u64 c, const vector<Vec2>& sites) : v{a, b, c}, circum(sites[a], sites[b], sites[c]) {
        sort(v.begin(), v.end());
    }

    bool incircum(Vec2 P) const {
        return circum.contains(P);
    }
};

struct HalfPlane {
    Vec2 P;     // a point on the edge
    Vec2 D;     // direction of the vector on the edge
    ld angle;   // angle of the direction

    HalfPlane(Vec2 P, Vec2 D) : P(P), D(D) {
        ld len = D.norm();
        assert(len > 0);

        D = D / len;
        angle = atan2(D.y, D.x);
    }

    // finds the halfplane between points A and B
    // closer to point A is considered inside
    static HalfPlane calcHP(Vec2 A, Vec2 B) {
        Vec2 P = (A+B)/2;
        Vec2 D = {A.y - B.y, B.x - A.x};
        if (D.cross(A-P) < 0) D = -D;
        return {P, D};
    }

    bool sameDir(const HalfPlane& h) const {
        return parallel(h) && D.dot(h.D) > 0;
    }

    bool parallel(const HalfPlane& h) const {
        return abs(D.cross(h.D)) <= EPS;
    }

    bool outside(Vec2 A) const {
        return D.cross(A-P) < -EPS;
    }

    Vec2 intersect(const HalfPlane& other) const {
        auto d1xd2 = D.cross(other.D);

        assert(!parallel(other));

        ld t = (other.P-P).cross(other.D) / d1xd2;
        return P + t * D;
    }
};

// draws polygon edge with color.
// points have to be in counter-clockwise order in raylib representation
// (p2-p1).cross(p3-p1) < 0
inline void drawPolygon(const Polygon& p, Color color) {
    if (p.size() < 2) return;

    for (size_t i = 0; i < p.size(); ++i) {
        DrawLineEx(p[i], p[(i + 1) % p.size()], 3.0f, color);
    }
}

// fills polygon with color
// points have to be in counter-clockwise order in raylib representation
// (p2-p1).cross(p3-p1) < 0
inline void fillPolygon(const Polygon& p, Color color) {
    if (p.size() < 3) return;
    vector<Vector2> vertices(p.begin(), p.end());
    DrawTriangleFan(vertices.data(), static_cast<int>(vertices.size()), color);
}

inline Polygon calcBoundary(const vector<Vec2>& sites) {
    if(sites.empty()) return{};

    ld left = sites[0].x; 
    ld right = sites[0].x;
    ld top = sites[0].y; 
    ld bottom = sites[0].y;

    for(u64 i = 1; i < sites.size(); ++i) {
        left = min(left, sites[i].x);
        right = max(right, sites[i].x);
        top = min(top, sites[i].y);
        bottom = max(bottom, sites[i].y);
    }

    left   -= PADDING;
    right  += PADDING;
    top    -= PADDING;
    bottom += PADDING;

    return {
        {left, top},
        {left, bottom},
        {right, bottom},
        {right, top},
    };
}
