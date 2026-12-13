#include "geometry.hpp"
#include "voronoi.hpp"
#include "delaunay.hpp"

#include <raylib.h>

#include <vector>
#include <algorithm>
#include <iostream>
#include <array>
#include <random>
#include <chrono>

using namespace std;

const u64 N = 1000;

int main() {
    InitWindow(1280, 720, "Voronoi Diagram");
    ToggleBorderlessWindowed();

    const ld HEIGHT = GetScreenHeight();
    const ld WIDTH = GetScreenWidth();

    random_device rd;

    mt19937 rng(rd());
    SetRandomSeed(rd());

    uniform_real_distribution<ld> distX(MARGIN, WIDTH-MARGIN);
    uniform_real_distribution<ld> distY(MARGIN, HEIGHT-MARGIN);

    array<Color, N> cols;
    for(std::size_t i = 0; i < N; ++i) {
        cols[i] = Color{
            static_cast<unsigned char>(GetRandomValue(0, 255)),
            static_cast<unsigned char>(GetRandomValue(0, 255)),
            static_cast<unsigned char>(GetRandomValue(0, 255)),
            255
        };
    }

    vector<Vec2> sites{};
    vector<Polygon> polys;

    SetTargetFPS(60);
    double lastUpdate = -10.0;
    while (!WindowShouldClose()) {
        double now = GetTime();
        if (now - lastUpdate >= 2.0) {
            sites.clear();
            for(u64 i = 0; i < N; ++i) sites.push_back({distX(rng), distY(rng)});

            auto start = chrono::steady_clock::now();
            polys = hpi_via_delaunay_voronoi(sites, bowyer_watson_delaunay);
            auto end = chrono::steady_clock::now();
            double elapsed = chrono::duration<double>(end-start).count();

            cout << "Elapsed: " << elapsed << " seconds.\n";
            lastUpdate = now;
        }

        BeginDrawing();
        ClearBackground(BLACK);

        for(u64 i = 0; i < polys.size(); ++i) {
            auto &poly = polys[i];
            fillPolygon(poly, cols[i]);
            drawPolygon(poly, BLACK);

            for (const auto& p : poly)
                DrawCircleV(p, 3.0f, BLACK);
        }

        for(const auto &p: sites) {
            DrawCircleV(p, 3.0f, BLACK);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
