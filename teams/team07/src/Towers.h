#pragma once

#include <citylab/CityLab.h>

#include "Interiors.h"

namespace team07 {
inline constexpr float kTowerHalfWidth = 8.0f;

struct Tower {
    glm::vec3 position;
    bool north;
    ScrantonOffice scranton{};
};

void drawTower(const Tower& tower, const citylab::Frame& frame, const Finishes& finishes);
void addTowerColliders(citylab::Context& ctx, const Tower& tower);

}  // namespace team07
