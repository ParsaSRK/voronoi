#include <raylib.h>
#include <vector>
#include <algorithm>
#include <iostream>
#include <array>
#include <random>

#include "geometry.hpp"
#include "naive_voronoi.hpp"
#include "sutherland_hodgman.hpp"

using namespace std;

const float HEIGHT = 2060;
const float WIDTH = 3840;
const u64 N = 1000;

int main(int argc, char* argv[]) {

    if (argc > 2) {
        cout << "Usage: " << argv[0] << " {csv_file_path}\n";
        return 1;
    }

    random_device rd;
    vector<Vector2> sites = {};
    mt19937 rng(rd());
    float aspect = (HEIGHT - 2.f * MARGIN)/(WIDTH - 2.f*MARGIN);
    uniform_real_distribution<float> distX(-1.f, 1.f);
    uniform_real_distribution<float> distY(-aspect, aspect);

    array<Color, N> cols;
    SetRandomSeed(rd());
    for(std::size_t i = 0; i < N; ++i) {
        cols[i] = Color{
            static_cast<unsigned char>(GetRandomValue(50, 255)),
            static_cast<unsigned char>(GetRandomValue(50, 255)),
            static_cast<unsigned char>(GetRandomValue(50, 255)),
            255
        };
    }

    InitWindow(WIDTH, HEIGHT, "Voronoi Diagram");
    SetTargetFPS(60);

    vector<Polygon> polys;
    double lastUpdate = -1.0;
    while (!WindowShouldClose()) {
        double now = GetTime();
        if (now - lastUpdate >= 1.0) {
            sites.clear();
            for(u64 i = 0; i < N; ++i) sites.push_back({distX(rng), distY(rng)});
            float xmin = sites[0].x;
            float xmax = sites[0].x;
            float ymin = sites[0].y;
            float ymax = sites[0].y;
            for(u64 i = 1; i < sites.size(); ++i) {
                xmin = min(xmin, sites[i].x);
                xmax = max(xmax, sites[i].x);
                ymin = min(ymin, sites[i].y);
                ymax = max(ymax, sites[i].y);
            }

            float scale = 1.f/max((xmax-xmin)/(WIDTH-2*MARGIN), (ymax-ymin)/(HEIGHT-2*MARGIN));
            Vector2 Center{(xmin+xmax)/2, (ymin+ymax)/2};

            for(u64 i = 0; i < sites.size(); ++i) {
                sites[i].x = scale * (sites[i].x-Center.x) + WIDTH/2;
                sites[i].y = scale * (sites[i].y-Center.y) + HEIGHT/2;
            }

            polys = sh_voronoi(sites);
            lastUpdate = now;
        }

        BeginDrawing();
        ClearBackground(BLACK);

        for(std::size_t i = 0; i < polys.size(); ++i) {
            auto &poly = polys[i];
            fillPolygon(poly, cols[i]);
            drawPolygon(poly, BLACK);

            for (const auto& p : poly) {
                DrawCircleV(p, 3.0f, BLACK);
            }
        }

        for(const auto &p: sites) {
            DrawCircleV(p, 3.0f, BLACK);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
