#pragma once

#include "PrisonTypes.h"

namespace team24 {

// Level 1 (Root): Draws the 3-story enterable Cellblock with open doors, 18 furnished cells,
// interior balconies, walkable staircases, and the rooftop CELLBLOCK signboard.
void drawCellblock(const CellblockSpec& spec, unsigned int signTexture);

// Level 2 (Child): Draws one cellblock floor, its cutout walls, interior cells, and window frames.
void drawCellblockFloor(const CellblockSpec& spec, int floorIndex);

// Draws all see-through window glass panes for the 3-story Cellblock (call during GL_BLEND pass).
void drawCellblockGlass(const CellblockSpec& spec);

}  // namespace team24
