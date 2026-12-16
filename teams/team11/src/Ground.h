#pragma once

// team11 - the ground of the plot (lawn, plaza, paths, circuit, carpet, pads,
// hedges) and the scenery that stands on it (trees, lamps, flags, boards,
// rope posts, benches, flower beds and the cars that stand on their own).
// Both are drawn from the data in SitePlan.

#include "Layout.h"

namespace team11 {

void drawGround(const SitePlan& plan);
void drawScenery(const SitePlan& plan);
void addSceneryColliders(citylab::Context& ctx, const SitePlan& plan);

}  // namespace team11
