#pragma once

#include <citylab/CityLab.h>

#include "CustomShapes.h"
#include "Layout.h"

namespace team08 {

// The ground of the whole plot (paving, lawns, paths, driveway, terrace),
// the fountain, and the street furniture: trees, lamps, benches, flowers.
void drawSite(const SiteLayout& layout, const RevolvedDome& dome);
void addSiteColliders(citylab::Context& ctx, const SiteLayout& layout);

}  // namespace team08
