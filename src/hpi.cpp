#include "voronoi.hpp"

using namespace std;

Polygon hpi_intersect(Vec2 A, vector<HalfPlane>& hps) {

    // Angular sort half planes O(NlogN)
    sort(hps.begin(), hps.end(), [&](auto& L, auto& R) {
        return L.angle < R.angle;
    });

    vector<HalfPlane> filtered;
    filtered.reserve(hps.size());
    
    for(const auto& h: hps) {
        if (filtered.empty() || !h.sameDir(filtered.back())) {
            filtered.push_back(h);
        } else if (h.outside(filtered.back().P)) {
            filtered.back() = h;
        }
    }

    if (filtered.size() > 1 && filtered.front().sameDir(filtered.back())) {
        if (filtered.back().outside(filtered.front().P))
            filtered.front() = filtered.back();
        
        filtered.pop_back();
    }

    hps = move(filtered);

    // Among the ones with equal angle, keep the closest O(N)
    hps.erase(
        unique(hps.begin(), hps.end(),
        [&](auto& L, auto& R) {return L.angle == R.angle;}),
        hps.end()
    );

    // Intersect in monotonic deque O(N)
    deque<HalfPlane> dq;
    for(const auto& h: hps) {
        while (dq.size() > 1 && h.outside(dq[dq.size()-1].intersect(dq[dq.size()-2])))
            dq.pop_back();

        while (dq.size() > 1 && h.outside(dq[0].intersect(dq[1])))
            dq.pop_front();
        
        dq.push_back(h);
    }

    // Wrap around cleanup O(N)
    while(dq.size() > 2 && dq.front().outside(dq[dq.size()-1].intersect(dq[dq.size()-2]))) dq.pop_back();
    while(dq.size() > 2 && dq.back().outside(dq[0].intersect(dq[1]))) dq.pop_front();

    u64 m = dq.size();

    // Construct polygon O(N)
    Polygon poly;
    poly.reserve(m);
    for(u64 j = 0; j < m; ++j) {
        auto p = dq[j].intersect(dq[(j+1)%m]);
        poly.push_back(p);
    }
    reverse(poly.begin(), poly.end());

    return poly;
}

// O(N^2logN)
vector<Polygon> direct_hpi_voronoi(const vector<Vec2>& sites) {
    u64 n = sites.size();
    if (!n) return{};

    vector<Vec2> corners = calcBoundary(sites);

    ld left = corners[0].x;
    ld right = corners[2].x;
    ld top = corners[0].y;
    ld bottom = corners[2].y;

    vector<Polygon> cells(n);
    
    #pragma omp parallel for
    for(u64 i = 0; i < n; ++i) {
        vector<HalfPlane> hps;
        hps.reserve(n+4);
        const auto& A = sites[i];

        // boundary half planes
        hps.push_back({{left, A.y}, {0, -1}}); // left bound
        hps.push_back({{A.x, bottom}, {-1, 0}}); // bottom bound
        hps.push_back({{right, A.y}, {0, 1}}); // right bound
        hps.push_back({{A.x, top}, {1, 0}}); // top bound
    
        // Calculate all half planes O(d)
        for(u64 j = 0; j < n; ++j) {
            if (A == sites[j]) continue;
            hps.push_back(HalfPlane::calcHP(A, sites[j]));
        }

        // intersect all
        cells[i] = hpi_intersect(A, hps);
    }
    return cells;
}

vector<Polygon> hpi_via_delaunay_voronoi(vector<Vec2>& sites, DELAUNAY_FUNC delaunay) {
    u64 n = sites.size();
    if (!n) return{};

    vector<Vec2> corners = calcBoundary(sites);
    ld left = corners[0].x;
    ld right = corners[2].x;
    ld top = corners[0].y;
    ld bottom = corners[2].y;

    vector<Triangle> triangles = delaunay(sites);
    
    // collinear points or two points
    if (triangles.empty()) return direct_hpi_voronoi(sites);

    vector<Polygon> cells(n);
    vector<unordered_set<u64>> adj(n);

    for(auto& t: triangles) {
        adj[t.v[0]].insert(t.v[1]);
        adj[t.v[0]].insert(t.v[2]);
        adj[t.v[1]].insert(t.v[0]);
        adj[t.v[1]].insert(t.v[2]);
        adj[t.v[2]].insert(t.v[1]);
        adj[t.v[2]].insert(t.v[0]);
    }

    #pragma omp parallel for
    for(u64 i = 0; i < n; ++i) {
        vector<HalfPlane> hps;
        hps.reserve(adj[i].size()+4);
        const auto& A = sites[i];

        // boundary half planes
        hps.push_back({{left, A.y}, {0, -1}}); // left bound
        hps.push_back({{A.x, bottom}, {-1, 0}}); // bottom bound
        hps.push_back({{right, A.y}, {0, 1}}); // right bound
        hps.push_back({{A.x, top}, {1, 0}}); // top bound

        for(u64 j: adj[i]) {
            hps.push_back(HalfPlane::calcHP(A, sites[j]));
        }

        cells[i] = hpi_intersect(A, hps);
    }
    
    return cells;
}