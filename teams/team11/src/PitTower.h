#pragma once

// team11 - the pit tower of the test-drive circuit: two floors, a balcony,
// a radar dome (a surface of revolution) and an antenna. Frame: origin in the
// middle of the footprint, on the ground, +z towards the front.

#include "Common.h"

namespace team11::pit {

constexpr float kWidth = 7.0f;
constexpr float kDepth = 6.0f;

void draw(const Pose& pose, Pass pass);
void addColliders(citylab::Context& ctx, const Pose& pose);

}  // namespace team11::pit
