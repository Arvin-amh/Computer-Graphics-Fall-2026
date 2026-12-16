#pragma once

#include "Layout.h"

namespace team14 {

// Everything that never moves, in one call: compiled once into a display
// list by the zone (bonus 1), or drawn directly for the timing comparison.
void drawStaticScene(const SiteLayout& site);

}  // namespace team14
