#pragma once

#include "Geometry.h"

namespace team07 {

inline constexpr float kRideDuration = 40.f;
void drawAircraft(const glm::vec3& position, GLuint signs, GLuint skyline, float seconds);
void addAircraftColliders(citylab::Context& ctx, const glm::vec3& position);

}  // namespace team07
