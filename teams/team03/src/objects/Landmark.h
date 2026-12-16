#pragma once

#include "common/Types.h"

#include <citylab/Context.h>

namespace team03 {

void drawLandmark(const BuildingPlacement& placement);

void registerLandmarkColliders(citylab::Context& ctx, const BuildingPlacement& placement);

}  // namespace team03
