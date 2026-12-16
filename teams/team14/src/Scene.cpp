#include "Scene.h"

#include "Structures.h"

namespace team14 {

void drawStaticScene(const SiteLayout& site) {
    drawGrounds(site);
    drawOutdoorPools(site);
    drawAquaticHall(site);
    drawLockerPavilion(site);
    drawSlideTower(site);
    drawKiosk(site);
    drawDivingTower(site);
    drawPumpHouse(site);
    drawFountain(site);
    drawWaveSign(site);
    drawLandscape(site);
}

}  // namespace team14
