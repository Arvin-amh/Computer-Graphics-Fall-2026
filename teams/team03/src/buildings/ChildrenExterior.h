#pragma once

#include "common/Types.h"

#include <citylab/Context.h>

namespace team03 {

void drawChildrenExterior(const BuildingPlacement& placement);

void registerChildrenExteriorColliders(citylab::Context& ctx, const BuildingPlacement& placement);

}  // namespace team03
