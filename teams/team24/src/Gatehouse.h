#pragma once

#include "PrisonTypes.h"

namespace team24 {

// Draws the opaque structure, open door, furnished interior, rooftop sign, and full-width boom barrier.
void drawSecurityGatehouse(const GatehouseSpec& spec, unsigned int signTexture);

// Draws the transparent see-through window glass panes for the Gatehouse (call during GL_BLEND pass).
void drawGatehouseGlass(const GatehouseSpec& spec);

// Draws the vehicle checkpoint boom barrier with pivot rotation around local hinge p.
void drawBoomBarrier(float angleDeg);

}  // namespace team24
