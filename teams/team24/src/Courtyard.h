#pragma once

#include "PrisonTypes.h"

namespace team24 {

// Draws the fenced prisoners' exercise yard: basketball court, bleachers, gym equipment,
// perimeter yard fence, and the protected caged corridor from the Cellblock prisoner exit.
void drawExerciseYard(const PrisonLayout& layout);

// Draws one custom basketball hoop assembly in local coordinates (base at y = 0, facing +z).
void drawBasketballHoop();

// Reusable geometry: 3-tier wooden bleacher seating bench around local (0, 0, 0), facing +z.
void drawWoodenBleachers(float length);

// Reusable geometry: custom recursive L-system fractal prison-grounds tree around local (0, 0, 0).
void drawPrisonTree(float scale);

// Draws a cantilevered security waiting shelter using a custom 4x4 glMultMatrixf shear matrix.
void drawShearedSecurityShelter();

// Draws a steel-lattice elevated checkered water tower using a manual Ry surface of revolution tank.
void drawWaterTower();

// Draws a fenced security enclosure with open gate around a symmetric water tower at (cx, cz).
void drawWaterTowerCompound(float cx, float cz);

// Reusable geometry: security compound floodlight pole around local (0, 0, 0), arm towards +z.
void drawSecurityLampPost(float heightScale);

// Draws the fenced exercise yard, compound security lamps, and varied lawn trees.
void drawCourtyardDetails(const PrisonLayout& layout);

// Draws translucent tempered security glass panels between all exercise yard & corridor fence posts.
void drawCourtyardGlass(const PrisonLayout& layout);

}  // namespace team24
