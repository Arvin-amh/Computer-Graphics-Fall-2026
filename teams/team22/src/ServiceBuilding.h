#pragma once

#include <citylab/Context.h>

namespace team22 {
void drawWayfindingLabel(float x, float y, float z, const char* text);
void drawOfficeManager(citylab::Context& ctx, float x, float floor, float z);
void buildServiceBuilding(citylab::Context& ctx);
void drawServiceGlazing();
}
