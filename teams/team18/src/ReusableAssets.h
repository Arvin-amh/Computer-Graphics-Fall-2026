#pragma once

#include "TerminalTypes.h"

namespace team18 {

// Multi-part Y-shaped canopy column standing on y = 0 (height = 4.6 m).
void drawPlatformColumn(float radialScale);

// Multi-part modern transit street/plaza lamp standing on y = 0.
void drawTransitLamp();

void drawRecursiveTree(int depth = 4);

// Multi-part stylized tree with planter curb, trunk, and 3 foliage clusters.
void drawStylizedTree();

// Multi-part modern waiting bench with stone legs, wooden slats, and backrest.
void drawWaitingBenchUnit();

// Multi-part static coach bus standing on y = 0, facing +z (length 11 m, width 2.8 m).
void drawCoachBus(const BusPlacement& spec);

// Convenience placement loops driven by data arrays in TerminalTypes.h.
void drawAllReusableAssets();

}  // namespace team18
