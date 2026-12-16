#pragma once

#include <citylab/CityLab.h>

namespace team22 {
void drawBranchingTree(citylab::Context& ctx, float x, float z, float heading);
void drawWaterTank(citylab::Context& ctx, float x, float z);
void drawMixedPlanting(float x, float y, float z, float width, float depth, unsigned theme);
}
