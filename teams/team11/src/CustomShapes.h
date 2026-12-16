#pragma once

// team11 - shapes that are NOT in citylab::shapes, modelled vertex by vertex
// with glBegin / glEnd (phase 1, section 5, and the "surface of revolution"
// bonus). Every shape

//   * is built in its own local frame, around a convenient origin,
//   * is closed (no visible face is missing),
//   * lists the corners of each face counter-clockwise as seen from OUTSIDE,
//     which is how OpenGL tells the front of a face from its back.
//
// Each face also gets a normal (cross product of its own edges), so that the
// city's lighting shades it correctly.

#include <vector>

#include <citylab/CityLab.h>

namespace team11::handmade {

// A box whose top is a smaller (and shifted) rectangle: the passenger cabin of
// a car, with a raked windscreen. The bottom rectangle is centred on the origin
// and lies on y = 0; the top one is centred on (topShiftX, height, 0).
// 6 faces.
void taperedBlock(float baseLength, float baseWidth, float topLength, float topWidth, float height, float topShiftX);

// A ramp (a right-angled triangular prism): it is `length` long along x and
// rises from 0 at x = -length/2 to `height` at x = +length/2. Centred on the
// origin in x and z, bottom on y = 0. 5 faces.
void wedge(float length, float height, float width);

// A factory roof with saw teeth: a flat slab `slabHeight` thick with `teeth`
// teeth on top. Every tooth has a vertical glazed side (facing -x) and a
// gentle slope. Extruded along z. Centred on the origin in x and z, bottom on
// y = 0. 7 * teeth + 2 faces.
void sawtoothRoof(float width, float depth, float slabHeight, int teeth, float toothHeight);
constexpr int sawtoothFaceCount(int teeth) { return 7 * teeth + 2; }

// A surface of revolution: the 2D profile (radius, height) is turned about the
// y axis in `segments` steps. Every vertex is made by multiplying a profile
// point with the rotation matrix Ry(angle). List the profile from the bottom
// to the top (the outside faces point away from the axis); a first point with
// radius 0 closes the bottom with a disc.
void revolvedSurface(const std::vector<glm::vec2>& profile, int segments);

}  // namespace team11::handmade
