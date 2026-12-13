#include "voronoi.hpp"

using namespace std;

vector<Polygon> Naive_Voronoi(const vector<Vec2>& sites) {
    u64 n = sites.size();
    if (!n) return {};

    vector<Vec2> corners = calcBoundary(sites);

    ld left = corners[0].x;
    ld right = corners[2].x;
    ld top = corners[0].y;
    ld bottom = corners[2].y;
    
    auto check_bound = [&](Vec2 P) -> bool {
        return P.x >= left && P.x <= right && P.y >= top && P.y <= bottom;
    };

    // boundary
    vector<Polygon> ans{
        {corners[0], corners[1], corners[2], corners[3]}
    };

    vector<Polygon> cells(n);

    // Considering boundary intersections
    for(u64 i = 0; i < n; ++i) {
        for(u64 j = i+1; j < n; ++j) {
            auto& A = sites[i];
            auto& B = sites[j];

            auto a = A.x-B.x;
            auto b = A.y-B.y;
            auto f = (A.norm2() - B.norm2())/2;

            vector<Vec2> cand;
            if (abs(a) > EPS) {
                Vec2 P1 = {(f-top*b)/a, top};
                Vec2 P2 = {(f-bottom*b)/a, bottom};
                if(check_bound(P1)) cand.push_back(P1);
                if(check_bound(P2)) cand.push_back(P2);
            }
            if (abs(b) > EPS) {
                Vec2 P1 = {left, (f-left*a)/b};
                Vec2 P2 = {right, (f-right*a)/b};
                if(check_bound(P1)) cand.push_back(P1);
                if(check_bound(P2)) cand.push_back(P2);
            }

            vector<bool> alive(cand.size(), true);

            for(u64 k = 0; k < n; ++k) {
                if (k == i || k == j) continue;
                for(u64 c = 0; c < cand.size(); ++c) {
                    if (!alive[c]) continue;

                    if ((sites[k]-cand[c]).norm2() < (A-cand[c]).norm2()-EPS) {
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
            if ((p-sites[i]).norm2() < (p-sites[best]).norm2()) {
                best = i;
            }
        }

        cells[best].push_back(p);
    }

    for(u64 i = 0; i < n; ++i) {
        for(u64 j = i+1; j < n; ++j) {
            for(u64 k = j+1; k < n; ++k) {
                Circle circum(sites[i], sites[j], sites[k]);

                if (circum.o.x < left ||
                    circum.o.x > right ||
                    circum.o.y > bottom || 
                    circum.o.y < top) continue;

                bool fine = true;
                for(u64 l = 0; l < n; ++l) {
                    if (l == i || l == j || l == k) continue;
                    if ((sites[l] - circum.o).norm2() < circum.r2 - EPS) {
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
            ld T1 = atan2(A.y-sites[i].y, A.x-sites[i].x);
            ld T2 = atan2(B.y-sites[i].y, B.x-sites[i].x);

            return T1 > T2;
        });

        ans.push_back(cells[i]);
    }


    return ans;
};