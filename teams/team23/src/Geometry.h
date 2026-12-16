// Low-level geometry of the logistics hub: the scaled unit box and the
// shapes we model vertex by vertex (they are not in citylab::shapes).
#pragma once

#include <vector>

#include <citylab/CityLab.h>

#include "Palette.h"

namespace team23 {

// A unit cube centred on the origin, stretched to sx x sy x sz with glScalef
// (a non-uniform scale when the three factors differ).
void scaledBox(float sx, float sy, float sz);

// Hand-made shape 1: a unit wedge (triangular prism, 5 faces).
// x from -0.5 to 0.5; the bottom is y = 0 for z in 0..1; the top slopes from
// y = 1 at z = 0 down to y = 0 at z = 1. Used for the forklift ramp and the
// dock-leveller lips.
void wedge();

// Hand-made shape 2: a sawtooth (north-light) factory roof, 5 faces per tooth.
// Unit size: x and z from -0.5 to 0.5, y from 0 to 1; the teeth repeat along z
// and their vertical glazed faces look towards +z.
void sawtoothRoof(int teeth, const Rgb& sheet, const Rgb& glazing);

// Hand-made shape 3: a closed surface of revolution. The 2D profile (r, y)
// goes from a point on the axis at the bottom to a point on the axis at the
// top; every profile point is turned about the y axis with the matrix Ry.
class RevolvedSurface {
public:
    void build(const std::vector<glm::vec2>& profile, int slices);
    void draw() const;
    int faceCount() const { return (rows_ - 1) * slices_; }

private:
    std::vector<glm::vec3> points_;   // rows_ x (slices_ + 1)
    std::vector<glm::vec3> normals_;  // the same layout
    int rows_ = 0;
    int slices_ = 0;
};

}  // namespace team23
