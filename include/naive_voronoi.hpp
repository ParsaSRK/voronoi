#pragma once
#include <algorithm>
#include <vector>

#include "raylib.h"
#include "geometry.hpp"

using namespace std;

inline vector<Polygon> Naive_Voronoi(const vector<Vector2>& sites) {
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

//    left -= MARGIN;
//    right += MARGIN;
//    top -= MARGIN;
//    bottom += MARGIN;

    vector<Vector2> corners {
        {left, top},
        {left, bottom},
        {right, bottom},
        {right, top},
    };

    auto check_bound = [&](Vector2 P) -> bool {
        return P.x >= left && P.x <= right && P.y >= top && P.y <= bottom;
    };

    // boundary
    vector<Polygon> ans{
        {corners[0], corners[1], corners[2], corners[3]}
    };

    vector<vector<Vector2>> cells(n);

    // Considering boundary intersections
    for(u64 i = 0; i < n; ++i) {
        for(u64 j = i+1; j < n; ++j) {
            auto& A = sites[i];
            auto& B = sites[j];

            auto a = A.x-B.x;
            auto b = A.y-B.y;
            auto f = (norm(A) - norm(B))/2;

            vector<Vector2> cand;
            if (abs(a) > 1e-6f) {
                Vector2 P1 = {(f-top*b)/a, top};
                Vector2 P2 = {(f-bottom*b)/a, bottom};
                if(check_bound(P1)) cand.push_back(P1);
                if(check_bound(P2)) cand.push_back(P2);
            }
            if (abs(b) > 1e-6f) {
                Vector2 P1 = {left, (f-left*a)/b};
                Vector2 P2 = {right, (f-right*a)/b};
                if(check_bound(P1)) cand.push_back(P1);
                if(check_bound(P2)) cand.push_back(P2);
            }

            vector<bool> alive(cand.size(), true);

            for(u64 k = 0; k < n; ++k) {
                if (k == i || k == j) continue;
                for(u64 c = 0; c < cand.size(); ++c) {
                    if (!alive[c]) continue;

                    if (norm(sites[k]-cand[c]) < norm(A-cand[c])-EPS) {
                        alive[c] = false;
                    }
                }
            }

            for(u64 c = 0; c < cand.size(); ++c) {
                if (alive[c]) {
                    cells[i].push_back(cand[c]);
                    cells[j].push_back(cand[c]);
                }
            }
        }
    }

    // Considering corners
    for(const auto& p: corners) {
        u64 best = 0;
        for(u64 i = 1; i < n; ++i) {
            if (norm(p-sites[i]) < norm(p-sites[best])) {
                best = i;
            }
        }

        cells[best].push_back(p);
    }

    for(u64 i = 0; i < n; ++i) {
        for(u64 j = i+1; j < n; ++j) {
            for(u64 k = j+1; k < n; ++k) {
                Circle circum = circumcenter(sites[i], sites[j], sites[k]);

                if (circum.o.x < left ||
                    circum.o.x > right ||
                    circum.o.y > bottom || 
                    circum.o.y < top) continue;

                bool fine = true;
                for(u64 l = 0; l < n; ++l) {
                    if (l == i || l == j || l == k) continue;
                    if (norm(sites[l] - circum.o) < circum.r - EPS) {
                        fine = false;
                        break;
                    }
                }
                if (fine) {
                    cells[i].push_back(circum.o);
                    cells[j].push_back(circum.o);
                    cells[k].push_back(circum.o);
                }
            }
        }
    }

    for(u64 i = 0; i < n; ++i) {
        sort(cells[i].begin(), cells[i].end(), [&](auto& A, auto& B){
            float T1 = atan2(A.y-sites[i].y, A.x-sites[i].x);
            float T2 = atan2(B.y-sites[i].y, B.x-sites[i].x);

            return T1 > T2;
        });

        ans.push_back(cells[i]);
    }


    return ans;
};


