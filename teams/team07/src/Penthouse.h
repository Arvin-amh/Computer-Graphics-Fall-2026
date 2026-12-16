#pragma once

#include "Interiors.h"

namespace team07 {

void drawPenthouse(const Finishes& finishes, const glm::vec3& eye, float time);
void addPenthouseColliders(citylab::Context& ctx, const glm::vec3& origin);

}  // namespace team07
