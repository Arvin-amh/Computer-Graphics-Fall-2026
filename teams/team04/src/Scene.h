// team04 - Cinema Multiplex
//
// The structures of the plot. Each draws itself in plot coordinates, using
// the positions in Layout.

#pragma once

#include "Layout.h"
#include "Parts.h"

namespace team04 {

// Everything the drawing needs, computed once in init().
struct Scene {
    Layout layout;
    RevolvedMesh popcornBucket;  // on the kiosk roof
    RevolvedMesh popcornTop;
};

Scene makeScene(const citylab::PlotInfo& plot);

// Building.cpp: the cinema, a hierarchy of local frames (section 6).
void drawBuilding(const Layout& L);

// Site.cpp: the ground and everything else on the plot.
void drawGround(const Layout& L);
void drawKiosk(const Scene& scene);
void drawLandmark(const Layout& L);
void drawBillboard(const Layout& L);
void drawOpenAirCinema(const Layout& L);
void drawParking(const Layout& L);
void drawPlazaDetails(const Layout& L);
void drawLamps(const Layout& L, float glow);  // drawn every frame: they light up at night

// Everything that never moves, in one call (it goes into a display list).
void drawStaticScene(const Scene& scene);

// The solid parts of the plot, for the walking visitor.
void addColliders(citylab::Context& ctx, const Layout& L);

}  // namespace team04
