#pragma once
#include <algorithm>
#include <vector>
#include <deque>
#include <cassert>
#include <iostream>
#include <iomanip>

#include "raylib.h"
#include "geometry.hpp"

using namespace std;

struct HalfPlane {
    Vector2 P;
    Vector2 D;
    float angle;

    HalfPlane(Vector2 P, Vector2 D) : P(P), D(D) {
        if (D.y == -0.f) {
            D.y = 0.f;
        }
        angle = atan2(D.y, D.x);
    }
};

inline HalfPlane gethp(Vector2 A, Vector2 B) {
    Vector2 P = (A+B)/2;
    Vector2 D = {A.y - B.y, B.x - A.x};
    if (cross(D, A-P) < 0) D = -D;
    return {P, D};
}

inline Vector2 isect(const HalfPlane& H1, const HalfPlane& H2) {
    auto p1 = H1.P;
    auto d1 = H1.D;
    auto p2 = H2.P;
    auto d2 = H2.D;

    auto d1xd2 = cross64(d1, d2);

#ifndef NDEBUG
    if (abs(d1xd2) < EPS) {    
        cout << setprecision(10);
        cout << "Angle1: " << H1.angle << endl;
        cout << "Angle2: " << H2.angle << endl;
        cout << "|D1 x D2|: " << d1xd2 << endl;
        assert(0);
    }
#endif

    float t = cross64(p2-p1, d2) / d1xd2;
    return p1 + t * d1;

}

inline bool outside(const Vector2& P, const HalfPlane& H) {
    return cross(H.D, P - H.P) < -EPS;
}

inline vector<Polygon> hpi_voronoi(const vector<Vector2>& sites) {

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
    #pragma omp parallel for schedule(static)
    for(u64 i = 0; i < n; ++i) {
        vector<HalfPlane> hps;
        hps.reserve(n+4);
        const auto& A = sites[i];

        // boundary half planes
        hps.push_back({{left, A.y}, {0, -1}}); // left bound
        hps.push_back({{A.x, bottom}, {-1, 0}}); // bottom bound
        hps.push_back({{right, A.y}, {0, 1}}); // right bound
        hps.push_back({{A.x, top}, {1, 0}}); // top bound

        for(u64 j = 0; j < n; ++j) {
            if (A == sites[j]) continue;
            hps.push_back(gethp(A, sites[j]));
        }

        sort(hps.begin(), hps.end(), [&](auto& L, auto& R) {
            if (L.angle == R.angle) {
                return norm(L.P-A) < norm(R.P-A);
            }
            return L.angle < R.angle;
        });

        hps.erase(
            unique(hps.begin(), hps.end(), [&](auto& L, auto& R) {return L.angle == R.angle;}),
            hps.end()
        );

        deque<HalfPlane> dq;
        for(const auto& h: hps) {
            while (dq.size() > 1 && outside(isect(dq[dq.size()-1], dq[dq.size()-2]), h))
                dq.pop_back();

            while (dq.size() > 1 && outside(isect(dq[0], dq[1]), h))
                dq.pop_front();
            
            dq.push_back(h);
        }

        while(dq.size() > 2 && outside(isect(dq[dq.size()-1], dq[dq.size()-2]), dq.front())) dq.pop_back();
        while(dq.size() > 2 && outside(isect(dq[0], dq[1]), dq.back())) dq.pop_front();

        u64 m = dq.size();
        assert(m >= 3);

        cells[i].reserve(m);
        for(u64 j = 0; j < m; ++j) {
            auto p = isect(dq[j], dq[(j+1)%m]);

#ifndef NDEBUG
            assert(isfinite(p.x) && isfinite(p.y));

            assert(p.x >= left - EPS);
            assert(p.x <= right + EPS);
            
            assert(p.y >= top - EPS);
            assert(p.y <= bottom + EPS);

            for(const auto& h: hps) {
                float d = cross(h.D, p-h.P)/ sqrt(norm(h.D));
                if (d < -0.01f) {
                    cout << "Vertex: " << p.x << ", " << p.y << endl;
                    cout << "Dist: " << d << endl;

                    assert(0);
                }
            }
#endif

            cells[i].push_back(p);
        }

        reverse(cells[i].begin(), cells[i].end());
    }
    return cells;
}