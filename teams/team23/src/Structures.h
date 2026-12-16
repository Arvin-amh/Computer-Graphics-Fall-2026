// The main structures of the logistics hub. Each function places its
// structure with the data in Layout.h and draws its parts in nested frames.
#pragma once

#include "Geometry.h"
#include "Layout.h"

namespace team23 {

// Cross-dock warehouse: warehouse -> dock bay -> bay parts (3 levels).
void drawWarehouse(const Warehouse& w);

// Three-storey office: building -> floor -> window parts.
void drawOffice(const Office& o);

// Security gatehouse with the boom barrier over the inbound lane.
void drawGatehouse(const Gatehouse& g);

// Rail-mounted gantry crane over the container stacks (the landmark).
void drawGantryCrane(const GantryCrane& c);

// Water tower; its tank is a surface of revolution built in init().
void drawWaterTower(const WaterTower& t, const RevolvedSurface& tank);

}  // namespace team23
