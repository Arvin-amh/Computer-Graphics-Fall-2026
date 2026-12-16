#pragma once

#include <vector>

namespace team24 {

// Rectangular opening inside a wall's local (x, y) coordinates (sorted left-to-right).
struct WallOpening {
    float xMin = 0.0f;
    float xMax = 0.0f;
    float yMin = 0.0f;
    float yMax = 0.0f;
};

// Draws a solid vertical wall along local x in [-width/2, +width/2], y in [y0, y1], centered on z = 0,
// cutting clean 3D openings for windows and doorways.
void drawWallWithOpenings(float width, float y0, float y1, float thickness, const std::vector<WallOpening>& openings,
                          const float wallColor[3]);

// Draws the opaque perimeter steel frame and jail bars of a window (leaving the opening see-through).
void drawBarredWindowFrame(float width, float height, int verticalBars = 3, bool horizontalBar = true);

// Draws a single see-through tinted glass quad (call during the GL_BLEND transparent pass).
void drawWindowGlassPane(float width, float height);

// Reusable interior furniture: institutional desk and swivel chair around local (0, 0, 0), front +z.
void drawOfficeDeskSet(float deskWidth);

// Reusable interior furniture: prison cell steel bunk bed + wall desk/stool around local (0, 0, 0).
void drawPrisonCellFurniture();

// Draws a walkable straight staircase flight from (0, yStart, zStart) to (0, yEnd, zEnd),
// with handrails on one or both sides.
void drawInteriorStaircase(float width, float yStart, float zStart, float yEnd, float zEnd, int steps,
                           bool bothRails = true);

}  // namespace team24
