#pragma once
#include <algorithm>
#include <vector>

#include "raylib.h"
#include "geometry.hpp"

using namespace std;

inline bool inside(Vector2 P, Vector2 A, Vector2 B) {
    return norm(P-A) <= norm(P-B) + EPS;
}

inline Vector2 isect(Vector2 P, Vector2 Q, Vector2 A, Vector2 B, bool& crossed) {
    Vector2 X = P-Q;
    Vector2 Y = A-B;
    Vector2 Z = A+B;

    if (abs(dot(X, Y)) < EPS) {
        crossed = false;
        return {};
    }

    float t = -(dot(Y,Z) - 2.f * dot(Y, P)) / (2.f * dot(Y, X));
    // t in [0, 1)

    if (t >= -EPS && t < 1.f - EPS) {
        t = clamp(t, 0.f, 1.f);
        crossed = true;
        return P - t*(X);
    }

    crossed = false;
    return{};
}

inline vector<Polygon> sh_voronoi(const vector<Vector2>& sites) {

    if(sites.empty()) return{};

    float left = sites[0].x; 
    float right = sites[0].x;
    float top = sites[0].y; 
    float bottom = sites[0].y;

    u64 n = sites.size();
    for(u64 i = 1; i < n; ++i) {
        left = min(left, sites[i].x);
        right = max(right, sites[i].x);
        top = min(top, sites[i].y);
        bottom = max(bottom, sites[i].y);
    }

    left   -= 10.f;
    right  += 10.f;
    top    -= 10.f;
    bottom += 10.f;

    vector<Vector2> corners {
        {left, top},
        {left, bottom},
        {right, bottom},
        {right, top},
    };

    vector<Polygon> cells(n);
    for(u64 i = 0; i < n; ++i) {
        for(auto c: corners) cells[i].push_back(c);

        for(u64 j = 0; j < n; ++j) {
            if (i == j) continue;
            u64 siz = cells[i].size();
            vector<pair<std::ptrdiff_t, Vector2>> inters{};
            inters.reserve(2);
            for(u64 k = 0; k < siz; ++k) {
                bool crossed;
                Vector2 inter = isect(cells[i][k], cells[i][(k+1)%siz], sites[i], sites[j], crossed);
                if (crossed) inters.push_back({k, inter});
            }

            if (inters.size() < 2) continue;

            auto k1 = inters[0].first;
            auto k2 = inters[1].first;
            auto P = cells[i][static_cast<u64>(k1)+1];

            bool outside = norm(P-sites[i]) > norm(P-sites[j]);

            if (outside) {
                if (cells[i][static_cast<u64>(k1)] == inters[0].second) --k1;
                cells[i].erase(cells[i].begin()+(k1+1), cells[i].begin()+(k2+1));
                cells[i].insert(cells[i].begin()+(k1+1), {inters[0].second, inters[1].second});
            } else {
                if (cells[i][static_cast<u64>(k2)] == inters[1].second) --k2;

                cells[i].erase(cells[i].begin()+(k2+1), cells[i].end());
                cells[i].erase(cells[i].begin(), cells[i].begin()+(k1+1));
                cells[i].push_back(inters[1].second);
                cells[i].push_back(inters[0].second);
            }
        }

    }

    return cells;
}
