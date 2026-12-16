// team04 - Cinema Multiplex
//
// Geometry drawn in its own local frame. Each function draws one object
// around its own origin, standing on y = 0 and facing +z unless it says
// otherwise; the caller places it with a transform.

#pragma once

#include <vector>

#include "Layout.h"

namespace team04 {

// A box w x h x d standing on y = 0: a unit cube scaled non-uniformly.
void drawBlock(float w, float h, float d);

// A flat rectangle on the ground at height y (no z-fighting: each layer of
// ground gets its own small height).
void drawGroundRect(const Rect& r, float y);

// --- Reusable parts (section 4: one geometry, many instances) -------------

void drawCinemaSeat();                                   // 0.6 m wide, faces +z
void drawPosterStand(const Rgb& poster, const Rgb& accent);  // 2.6 m tall, faces +z
void drawTree(int depth);                                // recursive branches, ~7 m
void drawCar(const Rgb& paint);                          // 4.4 m long, faces +z
void drawWindow(float w, float h);                       // origin at the bottom centre

// --- Handmade shapes (section 5: vertex by vertex) -------------------------

// A curved canopy: a slab whose plan is a ring sector between radius r1 and
// r2, from -halfAngle to +halfAngle about +z, thickness t, standing on y = 0.
// The centre of the ring is the origin. 4 * segments + 2 faces.
void drawArcCanopy(float r1, float r2, float halfAngleDeg, float t, int segments);

// A wedge ramp: width w across x, rising from 0 at z = len to h at z = 0.
// 5 faces: bottom, back wall, slope and two triangular sides.
void drawRampWedge(float w, float h, float len);

// A surface of revolution (bonus): a profile in the xy plane turned about
// the y axis. The vertices are computed once, with our own Ry matrix.
struct RevolvedMesh {
    int segments = 0;               // number of steps around the axis
    int profilePoints = 0;          // points of the profile, bottom to top
    std::vector<glm::vec3> vertex;  // ring by ring: vertex[i * (segments + 1) + j]
};
struct ProfilePoint {
    float r, y;
};
RevolvedMesh makeRevolvedMesh(const std::vector<ProfilePoint>& profile, int segments);
void drawRevolvedMesh(const RevolvedMesh& mesh);

// Multiplies the current matrix by a shear: x' = x + k * y (bonus).
void multShearXByY(float k);

}  // namespace team04
