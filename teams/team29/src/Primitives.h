#pragma once

// Geometry building blocks of the plot.
//
//   * block():   the SDK unit box under a non-uniform glScalef; every wall,
//                slab and beam of the plot is one of these leaves.
//   * hand-made shapes, modelled vertex by vertex with glBegin/glEnd. Each one
//     is closed and the corners of every face run counter-clockwise when seen
//     from outside; the normal of each face follows from that winding.
//   * a surface of revolution whose vertices are computed once with Ry.

#include <vector>

#include <citylab/CityLab.h>

#include "Palette.h"

namespace team29::prim {

// Box centred on the origin.
void block(float width, float height, float depth);
// The same box standing on y = 0.
void blockOnGround(float width, float height, float depth);

// Factory roof: `teeth` triangular prisms side by side along x. Each tooth
// slopes up towards +x and drops back with a vertical glazed face that looks
// towards +x. Base on y = 0, centred on x and z. 4 * teeth + 1 faces.
void sawtoothRoof(float width, float depth, float toothHeight, int teeth, const Rgb& roof, const Rgb& glazing);

// Ramp: a right-angled wedge, `height` tall at z = -length/2 and level with
// the ground at z = +length/2. Base on y = 0, centred on x and z. 5 faces.
void wedge(float width, float height, float length);

// A trapezoid in the x-y plane (bottom edge on y = 0) extruded along z:
// a skip container when the top is longer, a hopper when it is the bottom
// that is shorter. Centred on x and z. 6 faces.
void trapezoidPrism(float bottomLength, float topLength, float height, float width);

// Arrow head: an isosceles triangle in the x-y plane with its base on x = 0
// and its tip at x = length, extruded along z. 5 faces.
void arrowHead(float baseWidth, float length, float thickness);

// A beam that narrows from its root (x = +length/2) to its tip
// (x = -length/2). Centred on the origin. 6 faces.
void taperedBeam(float length, float rootHeight, float rootWidth, float tipHeight, float tipWidth);

// Surface of revolution: a profile of (radius, height) points, from the
// bottom of the shape to its top, turned about the y axis.
struct RevolvedMesh {
    int slices = 0;
    int rings = 0;                     // one ring per profile point
    std::vector<glm::vec3> positions;  // rings * (slices + 1), ring after ring
    std::vector<glm::vec3> normals;
};

// Computes every vertex as Ry(theta) * (r, y, 0). Call it once, in init().
RevolvedMesh revolve(const std::vector<glm::vec2>& profile, int slices);
void drawRevolved(const RevolvedMesh& mesh);

}  // namespace team29::prim
