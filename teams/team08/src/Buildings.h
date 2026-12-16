#pragma once

#include <citylab/CityLab.h>

#include "CustomShapes.h"
#include "Layout.h"

namespace team08 {

// The three main buildings. Each is drawn in its own frame, placed by its
// Placement in the layout.
void drawMall(const SiteLayout& layout, const RevolvedDome& dome);
void drawFoodCourt(const SiteLayout& layout);
void drawGarage(const SiteLayout& layout);

// The landmark on the mall roof: drum, glass dome (surface of revolution),
// lantern and spire. Origin at the centre of the roof.
void drawDomeLandmark(const RevolvedDome& dome);

// The boom gate on the driveway. Drawn every frame (not in the display list)
// so the transform-order experiment can switch it with a key.
void drawBarrier(const SiteLayout& layout, bool swappedOrder);

// Angles of the parts that are turned about a point (fixed in phase 1).
constexpr float kDoorOpenDegrees = 40.0f;
constexpr float kBoomOpenDegrees = 70.0f;
constexpr float kAwningTiltDegrees = 15.0f;

// The food-court awning: size and where it hangs, in the food-court frame.
constexpr float kAwningWidth = kFoodCourtWidth - 1.0f;
constexpr float kAwningThickness = 0.3f;
constexpr float kAwningDepth = 2.2f;
constexpr float kAwningY = 3.4f;

void addBuildingColliders(citylab::Context& ctx, const SiteLayout& layout);

}  // namespace team08
