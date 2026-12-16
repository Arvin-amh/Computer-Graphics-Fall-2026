#pragma once
#include "Interiors.h"

namespace team07 {
void drawConcourse(const Finishes& finishes, float time);
void addConcourseColliders(citylab::Context& ctx, const glm::vec3& origin);
}  // namespace team07
