#pragma once

#include "PrisonTypes.h"

namespace team24 {

// Draws the opaque structure, open door, furnished 2-story interior, staircase, and ADMINISTRATION sign.
void drawAdminBuilding(const AdminBuildingSpec& spec, unsigned int signTexture);

// Draws all see-through window glass and the visitation room glass divider (call during GL_BLEND pass).
void drawAdminBuildingGlass(const AdminBuildingSpec& spec);

// Hand-made closed 18-face stepped concrete porch modeled vertex-by-vertex (Section 5).
void drawSteppedPorch(float width, int stepCount, float stepRise, float stepRun, float landingDepth);

// Draws the front entrance door pivoted open around its vertical hinge p (Section 3).
void drawPivotedEntryDoor(float doorAngleDeg);

}  // namespace team24
