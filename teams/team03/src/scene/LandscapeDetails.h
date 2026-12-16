#pragma once

#include "Ground.h"
#include "Landscaping.h"
#include "Layout.h"

#include <citylab/Context.h>
#include <vector>

namespace team03 {

void drawLandscapeDetails(const SceneLayout& layout, const GroundPlan& ground, const std::vector<GardenBed>& gardens);

void registerLandscapeDetailColliders(citylab::Context& ctx, const SceneLayout& layout);

}  // namespace team03
