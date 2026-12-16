#pragma once

#include <citylab/CityLab.h>

#include "PrisonTypes.h"

namespace team24 {

// Generates a seamless 256x256 procedural grass texture via Context::createTexture().
unsigned int createGrassTexture(citylab::Context& ctx);

// Draws the compound asphalt/concrete yard, walkways, textured grass lawns, and central plaza.
void drawGround(const PrisonLayout& layout);

// Draws the full perimeter iron fence, barbed wire, and flanking gate pillars.
void drawPerimeterFence(const PrisonLayout& layout);

// Draws one straight fence segment in its own local span along +x.
void drawFenceSegment(const FenceSegmentSpec& segment);

// Reusable geometry: one steel fence post with concrete collar and angled Y-arms.
void drawFencePostAssembly();

// Draws one heavy concrete-and-steel gate terminal pillar at local (0, 0, 0).
void drawGatePillar();

}  // namespace team24
