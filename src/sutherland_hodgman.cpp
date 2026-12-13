#include "voronoi.hpp"

using namespace std;

static bool inside(Vec2 P, Vec2 A, Vec2 B) {
    return (P-A).norm() <= (P-B).norm() + EPS;
}

static Vec2 isect(Vec2 P, Vec2 Q, Vec2 A, Vec2 B, bool& crossed) {
    Vec2 X = P-Q;
    Vec2 Y = A-B;
    Vec2 Z = A+B;

    if (abs(X.dot(Y)) < EPS) {
        crossed = false;
        return {};
    }

    ld t = -(Y.dot(Z) - 2.f * Y.dot(P)) / (2.f * Y.dot(X));
    // t in [0, 1)

    if (t >= -EPS && t < 1.f - EPS) {
        t = clamp(t, static_cast<ld>(0.0), static_cast<ld>(1.0));
        crossed = true;
        return P - t*X;
    }

    crossed = false;
    return{};
}

vector<Polygon> sutherland_hodgman_voronoi(const vector<Vec2>& sites) {
    u64 n = sites.size();
    if (!n) return {};

    vector<Vec2> corners = calcBoundary(sites);

    vector<Polygon> cells(n);
    for(u64 i = 0; i < n; ++i) {
        for(auto c: corners) cells[i].push_back(c);

        for(u64 j = 0; j < n; ++j) {
            if (i == j) continue;
            u64 siz = cells[i].size();
            vector<pair<std::ptrdiff_t, Vec2>> inters{};
            inters.reserve(2);
            for(u64 k = 0; k < siz; ++k) {
                bool crossed;
                Vec2 inter = isect(cells[i][k], cells[i][(k+1)%siz], sites[i], sites[j], crossed);
                if (crossed) inters.push_back({k, inter});
            }

            if (inters.size() < 2) continue;

            auto k1 = inters[0].first;
            auto k2 = inters[1].first;
            auto P = cells[i][(static_cast<u64>(k1)+1)%siz];

            bool outside = (P-sites[i]).norm2() > (P-sites[j]).norm2();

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