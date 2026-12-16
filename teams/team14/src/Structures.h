#pragma once

#include <citylab/CityLab.h>

#include "Layout.h"

// The parts of the plot. Each function draws one structure or area of the
// site, placed from the layout data; none of them keeps state.
namespace team14 {

// Grounds.cpp: lawn with holes for the pools, plaza, paths, decks, fence.
void drawGrounds(const SiteLayout& site);

// AquaticHall.cpp: the indoor hall (hierarchy: hall -> grandstand -> row -> seat).
void drawAquaticHall(const SiteLayout& site);

// Pools.cpp: the three sunken outdoor pools.
void drawOutdoorPools(const SiteLayout& site);

// DivingTower.cpp: the 10 m diving tower, the landmark seen from the street.
void drawDivingTower(const SiteLayout& site);

// LockerPavilion.cpp: the two-storey changing rooms with the half-open door.
void drawLockerPavilion(const SiteLayout& site);

// SlideTower.cpp: the slide tower, the slide and the snack kiosk.
void drawSlideTower(const SiteLayout& site);
void drawKiosk(const SiteLayout& site);
// The kiosk's serving awning, hinged at its back edge. With swapOrder the
// hinge translations are swapped with the rotation (the report experiment).
void drawKioskAwning(const SiteLayout& site, bool swapOrder);

// Landscape.cpp: loungers, umbrellas, trees and the city props.
void drawLandscape(const SiteLayout& site);

// Bonus.cpp: the revolved fountain, the sheared sign, the pump house.
void drawFountain(const SiteLayout& site);
void drawWaveSign(const SiteLayout& site);
void drawPumpHouse(const SiteLayout& site);

// Colliders.cpp: the solid parts, from the same layout data.
void addSiteColliders(citylab::Context& ctx, const SiteLayout& site);

}  // namespace team14
