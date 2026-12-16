#pragma once

#include <citylab/CityLab.h>

namespace team21 {

struct Appearance;

void drawCivicBuildings(const Appearance& appearance);
void addCivicColliders(citylab::Context& ctx);

}  // namespace team21
