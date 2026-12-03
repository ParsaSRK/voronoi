#pragma once
#include <algorithm>
#include <vector>

#include "raylib.h"
#include "geometry.hpp"

using namespace std;

// bool inside(Vector2 P, Vector2 A, Vector2 B) {
//     return norm(P-A) <= norm(P-B) - EPS;
// }
// 
// Vector2 inter(Vector2 P, Vector2 Q, Vector2 A, Vector2 B, bool& crossed) {
//     if (abs(dot(P-Q, A-B)) < EPS) {
//         crossed = false;
//         return {};
//     }
// 
//     // 33.33%
// 
//     // m = -1/m' = -(Ax-Bx)/(Ay-By)
//     // PT = (A+B)/2
//     // eq: y = m * (x-PTx) + PTy
//     //
//     // m2 = (Py-Qy)/(Px-Qx)
//     // P
//     // eq2: y = m2*(x-Px) + Py
//     //
//     // m2*(x-Px) - m*(x-PTx) = PTy-Py
//     // m2*x - m*x + m*PTx - m2*Px = PTy - Py
//     // (m2 - m) * x = PTy - Py + m2*Px - m*PTx
//     // x = (PTy - Py + m2*Px - m*PTx)
//     //      ------------------------
//     //              m2-m
//     //
//     // x = PTy - Py + (Py-Qy)/(Px-Qx) * Px + (Ax-Bx)/(Ay-By) * PTx
//     //    --------------------------------------------------------
//     //                 (Py-Qy)/(Px-Qx) + (Ax-Bx)/(Ay-By)
//     //
//     // x = (PTy-Py) * (Px-Qx) * (Ay-By) + (Py-Qy) * (Ay-By) * Px + (Ax-Bx) * (Px-Qx) * PTx
//     //     -------------------------------------------------------------------------------
//     //                  (Py-Qy)*(Ay-By) + (Ax-Bx)*(Px-Qx)
// 
//     return{};
// }
// 
// inline vector<Polygon> sh_voronoi(const vector<Vector2>& sites) {
//     float left = sites[0].x; 
//     float right = sites[0].x;
//     float top = sites[0].y; 
//     float bottom = sites[0].y;
// 
//     u64 n = sites.size();
//     for(u64 i = 1; i < n; ++i) {
//         left = min(left, sites[i].x);
//         right = max(right, sites[i].x);
//         top = min(top, sites[i].y);
//         bottom = max(bottom, sites[i].y);
//     }
// 
//     vector<Vector2> corners {
//         {left, top},
//         {left, bottom},
//         {right, bottom},
//         {right, top},
//     };
// 
//     vector<Polygon> ans{
//         {corners[0], corners[1], corners[2], corners[3]}
//     };
// 
//     vector<vector<Vector2>> cells(n);
//     for(u64 i = 0; i < n; ++i) {
//         for(auto c: corners) cells[i].push_back(c);
// 
//         for(u64 j = 0; j < n; ++j) {
//             if (i == j) continue;
//             // consider the half-plane
//             // clip cells[i] polygon
//         }
//     }
// 
//     return ans;
// }
