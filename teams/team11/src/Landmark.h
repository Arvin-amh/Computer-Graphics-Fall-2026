#pragma once

// team11 - the landmark: a giant wheel sculpture, 11 m tall, that tells the
// street what this plot is. Frame: origin on the ground in the middle of its
// plinth; the wheel faces +z.

#include "Common.h"

namespace team11::landmark {

constexpr float kPlinthRadius = 4.2f;
constexpr float kWheelOuterRadius = 5.2f;

void draw(const Pose& pose);
void addColliders(citylab::Context& ctx, const Pose& pose);

}  // namespace team11::landmark
