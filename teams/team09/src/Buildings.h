#pragma once

#include "HotelPlan.h"

namespace team09 {

// Tower: the shell is always drawn; the rest only where the visitor can see it.
void drawTower(const HotelLayout& layout);                         // shell, terraces, roof
void drawTowerPanes(const HotelLayout& layout, int floor);         // dark/lit window panes of a floor
void drawTowerStairs(const HotelLayout& layout);                   // the stair core, all storeys
void drawTowerLobby(const HotelLayout& layout);                    // lobby furniture and ceiling
void drawTowerFloor(const HotelLayout& layout, int floor);         // corridor, rooms, ceiling
void drawTowerGlass(const HotelLayout& layout, int floor);         // -1: lobby front, else a floor's windows

struct TowerSpot {
    bool inside = false;   // within the tower's footprint
    bool inStair = false;  // inside the stair core, where other floors can be seen
    int floor = -1;
};
TowerSpot towerSpot(const HotelLayout& layout, const glm::vec3& eye);

void drawRestaurant(const HotelLayout& layout);
void drawRestaurantInterior(const HotelLayout& layout);
void drawRestaurantGlass(const HotelLayout& layout);

void drawSpa(const HotelLayout& layout);
void drawSpaInterior(const HotelLayout& layout);
void drawSpaGlass(const HotelLayout& layout);

void drawPoolArea(const HotelLayout& layout);
void drawPoolWater(const HotelLayout& layout);

void drawVertexMarker(const HotelLayout& layout);  // report: hand-computed vertex

void addBuildingColliders(citylab::Context& ctx, const HotelLayout& layout);

}  // namespace team09
