#pragma once

#include "Geometry.h"

namespace team07 {

inline constexpr float kFacilityStory = 3.70f;
inline constexpr float kFacilityFloor = 0.05f;
inline constexpr float kFacilityRear = -5.15f;
inline constexpr float kStairRear = -11.32f;
inline constexpr int kFacilityCells = 3;

void drawServiceAccess();
void addServiceColliders(citylab::Context& ctx, const glm::vec3& position, const glm::vec3& scale);

}  // namespace team07
