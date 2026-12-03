#include <raylib.h>
#include <vector>
#include <algorithm>
#include <iostream>
#include <fstream>
#include <random>

#include "geometry.hpp"
#include "naive_voronoi.hpp"

using namespace std;

const float HEIGHT = 800;
const float WIDTH = 1200;

random_device rd;
mt19937 rng(rd());
uniform_real_distribution<float> dist(-1.f, 1.f);

int main(int argc, char* argv[]) {

    if (argc > 2) {
        cout << "Usage: " << argv[0] << " {csv_file_path}\n";
        return 1;
    }

    vector<Vector2> sites = {};
    if (argc == 2) {
        ifstream in(argv[1]);

        float x, y;
        while (in >> x) {
            char c;
            in >> c;
            in >> y;

            sites.push_back({x, y});
        }

        if (sites.empty()) return 0;
    } else {
        for(u64 i = 0; i < 1000; ++i) {
            sites.push_back({dist(rng), dist(rng)});
        }
    }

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

    vector<Polygon> polys = Naive_Voronoi(sites);

    vector<Color> cols;
    cols.reserve(polys.size());
    for(std::size_t i = 0; i < polys.size(); ++i) {
        cols.push_back(Color{
            static_cast<unsigned char>(GetRandomValue(50, 255)),
            static_cast<unsigned char>(GetRandomValue(50, 255)),
            static_cast<unsigned char>(GetRandomValue(50, 255)),
            255
        });
    }

    InitWindow(WIDTH, HEIGHT, "Voronoi Diagram");
    SetTargetFPS(60);


    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        for(std::size_t i = 0; i < polys.size(); ++i) {
            auto &poly = polys[i];
            fillPolygon(poly, cols[i]);
            drawPolygon(poly, BLACK);

            for (const auto& p : poly) {
                if (i == 0)
                    DrawCircleV(p, 2.0f, BLACK);
                else
                    DrawCircleV(p, 2.0f, RED);
            }
        }

        for(const auto &p: sites) {
            DrawCircleV(p, 2.0f, BLACK);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
