#pragma once

#include <citylab/CityLab.h>

namespace team07 {

GLuint createCellConcrete(citylab::Context& ctx);
void drawCellConcrete(const glm::vec3& origin, const glm::vec3& across, const glm::vec3& up,
                      const glm::vec3& tint);

}  // namespace team07
