#pragma once

#include "BuildingParts.h"

namespace team03 {

SecondaryBuildingModel createReadingPavilion(const BuildingPlacement& placement);

void drawReadingPavilion(const SecondaryBuildingModel& model);

void registerReadingPavilionColliders(citylab::Context& ctx, const SecondaryBuildingModel& model);

}  // namespace team03
