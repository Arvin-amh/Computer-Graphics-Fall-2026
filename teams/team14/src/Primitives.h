#pragma once

#include <citylab/CityLab.h>

#include "Palette.h"

// Small building blocks shared by every structure. Each one draws in its own
// local frame; the caller places it with a transform.
namespace team14 {

// A box of size w x h x d standing on y = 0, centred in x and z. It is a unit
// cube stretched with a non-uniform glScalef, so walls, slabs and beams all
// reuse the same geometry.
void block(float w, float h, float d);

// The same block, with its bottom centre at `base`.
void blockAt(const glm::vec3& base, float w, float h, float d);

// A flat horizontal rectangle from (x0, z0) to (x1, z1) at height y, facing +y.
void patch(float x0, float z0, float x1, float z1, float y);

// A railing along +x, centred on the origin: posts every `spacing` metres and a top rail.
void railing(float length, float height, float spacing);

// A ladder in the xy plane, standing on y = 0: two rails and a rung every 0.3 m.
void ladder(float height, float width);

// Glass and water: blended, and they do not write depth, so objects behind
// them still show whatever order they are drawn in.
void beginTransparent(const Color& c);
void endTransparent();

}  // namespace team14
