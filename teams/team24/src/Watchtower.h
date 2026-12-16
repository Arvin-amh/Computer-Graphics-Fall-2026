#pragma once

#include "PrisonTypes.h"

namespace team24 {

// Draws a complete corner guard watchtower in its local coordinate system (base at y = 0, facing +z).
void drawWatchtower(const WatchtowerSpec& spec);

// Hand-made closed 40-face octagonal flared roof modeled vertex-by-vertex around local (0, 0, 0).
void drawOctagonalTowerRoof(float eaveRadius, float fasciaHeight, float roofHeight, float cupolaRadius,
                            float cupolaHeight, float capHeight);

// Reusable geometry: swiveled searchlight mounted on the tower catwalk railing.
void drawSearchlight(float pitchDeg, float yawDeg);

}  // namespace team24
