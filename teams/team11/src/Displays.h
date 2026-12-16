#pragma once

// team11 - the two outdoor displays on the plaza: a hill-climb ramp that is
// tilted about its hinge (with an SUV on it) and a round turntable platform.

#include "Common.h"

namespace team11::displays {

constexpr float kRampBaseWidth = 18.0f, kRampBaseDepth = 10.0f;
constexpr float kTurntableBaseRadius = 7.0f;
constexpr float kRampTiltDegrees = 15.0f;

void drawHillClimb(const Pose& pose);
void drawOutdoorTurntable(const Pose& pose);
void addColliders(citylab::Context& ctx, const Pose& ramp, const Pose& turntable);

}  // namespace team11::displays
