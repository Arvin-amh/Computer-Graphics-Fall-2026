#pragma once

#include "common/Types.h"

#include <citylab/Context.h>

namespace team03 {

void drawMainExterior(const BuildingPlacement& placement);

void registerMainExteriorColliders(citylab::Context& ctx, const BuildingPlacement& placement);

}  // namespace team03
