#pragma once

// team11 - the service centre: a workshop with three roller doors and a
// saw-tooth roof (a hand-made shape). Frame: origin in the middle of the
// footprint, on the ground, +z towards the street.

#include "Common.h"

namespace team11::service {

constexpr float kWidth = 12.0f;
constexpr float kDepth = 9.0f;

void draw(const Pose& pose, Pass pass);
void addColliders(citylab::Context& ctx, const Pose& pose);

}  // namespace team11::service
