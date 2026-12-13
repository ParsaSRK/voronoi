#include "delaunay.hpp"

vector<Triangle> bowyer_watson_delaunay(vector<Vec2>& sites) {
    u64 n = sites.size();
    if (!n) return {};

    vector<Vec2> corners = calcBoundary(sites);
    ld left = corners[0].x;
    ld right = corners[2].x;
    ld top = corners[0].y;
    ld bottom = corners[2].y;

    Vec2 O = {(left + right)/2, (top + bottom)/2};
    ld r = STCOEFF * max(right-left, bottom-top);

    vector<Triangle> triangles{};
    triangles.reserve(2*n+1);

    // Add super triangle
    const ld c = cos(PI/6);
    sites.push_back(O + Vec2(0, -r));
    sites.push_back(O + Vec2(c*r, r/2));
    sites.push_back(O + Vec2(-c*r, r/2));
    triangles.emplace_back(n, n+1, n+2, sites);
    
    vector<uint8_t> bad;
    for(u64 i = 0; i < n; ++i) {
        auto& p = sites[i];
        bad.assign(triangles.size(), 0);
        unordered_set<u64> edges;

        // find bad triangles and neccesary edges
        #pragma omp parallel for
        for(u64 j = 0; j < triangles.size(); ++j) {
            auto& t = triangles[j];
            bad[j] = t.incircum(p);
        }

        // erase bad triangles
        for(u64 j = triangles.size(); j-- > 0;) {
            if (bad[j]) {
                auto& v = triangles[j].v;
                array<u64, 3> e;
                e[0] = (v[0] << 32) | v[1];
                e[1] = (v[1] << 32) | v[2];
                e[2] = (v[0] << 32) | v[2];
                for(auto edge: e) {
                    if (edges.count(edge)) edges.erase(edge);
                    else edges.insert(edge);
                }
                triangles[j] = move(triangles.back());
                triangles.pop_back();
            }
        }

        // add new triangles
        for(auto e: edges) {
            auto v1 = e >> 32;
            auto v2 = (-1ull >> 32) & e;
            triangles.push_back({i, v1, v2, sites});
        }

        assert(triangles.size() == 2*(i+1)+1);
    }
    
    bad.assign(triangles.size(), 0);

    // delete triangulations with super triangle
    for(u64 j = 0; j < triangles.size(); ++j) {
        for(auto vertex: triangles[j].v) {
            if (vertex >= n) {
                bad[j] = 1;
                break;
            }
        }
    }

    // erase bad triangles
    for(u64 j = triangles.size(); j-- > 0;) {
        if (bad[j]) {
            triangles[j] = move(triangles.back());
            triangles.pop_back();
        }
    }

    // cleanup sites
    for(u64 i = 0; i < 3; ++i) sites.pop_back();

    return triangles;
};
