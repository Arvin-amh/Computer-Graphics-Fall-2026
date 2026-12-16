#pragma once

// Where everything on the plot goes, kept as data: positions, angles and
// sizes. SiteLayout::fromPlot() computes it once from the plot's size, and
// the drawing functions only read it. Nothing here touches OpenGL.

#include <vector>

#include <citylab/CityLab.h>

#include "Fixtures.h"

namespace team29 {

// An axis-aligned rectangle on the ground, in plot metres.
struct Rect {
    float x0 = 0.0f, x1 = 0.0f, z0 = 0.0f, z1 = 0.0f;

    float width() const { return x1 - x0; }
    float depth() const { return z1 - z0; }
    glm::vec3 center(float y = 0.0f) const { return {0.5f * (x0 + x1), y, 0.5f * (z0 + z1)}; }
};

// One copy of a reusable object.
struct Placement {
    glm::vec3 position{0.0f};
    float yaw = 0.0f;  // degrees about +y
    float scale = 1.0f;
};

struct BinPlacement {
    Placement at;
    Stream stream;
    float lidOpenDegrees;
};

struct StreamPlacement {  // a bale or a skip
    Placement at;
    Stream stream;
};

struct TruckPlacement {
    Placement at;
    Rgb bodyColor;
};

// A window in the frame of its storey.
struct WindowSpec {
    glm::vec3 position;
    float yaw;
};

struct SortingHallSpec {
    Rect footprint;
    float wallHeight = 8.0f;
    float toothHeight = 3.0f;
    int teeth = 5;
    std::vector<float> truckDoorX;  // door centres along the front, in the hall's frame
    std::vector<float> windowX;     // clerestory windows along the front, in the hall's frame
    float personDoorX = 0.0f;
    float signX = 0.0f;
    // The infeed conveyor outside the west wall.
    glm::vec3 conveyorPivot{0.0f};  // its lower end, in the plot frame
    float conveyorLength = 8.5f;
    float conveyorAngle = 30.0f;    // degrees above the ground
};

struct VisitorCenterSpec {
    glm::vec3 position{0.0f};  // centre of the footprint, on the ground
    float yaw = 0.0f;
    float width = 22.0f, depth = 12.0f, storeyHeight = 3.6f, roofThickness = 0.4f;
    int storeys = 2;
    std::vector<std::vector<WindowSpec>> windows;  // per storey
    std::vector<Placement> solarPanels;            // on the roof, in the building's frame
};

struct BaleShedSpec {
    Rect footprint;
    float frontHeight = 7.0f, backHeight = 6.0f;
    int bays = 5;
};

struct GatehouseSpec {
    Rect booth;
    glm::vec3 barrierHinge{0.0f};  // where the arm turns, in the plot frame
    float armLength = 7.0f;
    float armRaise = 80.0f;        // degrees: the barrier stands open
    Rect weighbridge;
};

struct DropOffSpec {
    Rect deck;  // the raised deck where visitors drop their waste
    float deckHeight = 1.8f;
    Rect ramp;  // up to the deck, rising towards -z
};

struct GardenSpec {
    Rect gravel;
    std::vector<Placement> compostBays;
    std::vector<Placement> flowerBeds;
    Placement infoBoard;
};

struct SiteLayout {
    float halfWidth = 40.0f, halfDepth = 50.0f;

    // Grounds, from the back of the plot to the street.
    Rect backYard, serviceRoad, promenade, forecourt, laneEntry, truckLane;
    Rect lowerYard, dropOffForecourt, visitorPath, entranceApron, binPad;
    glm::vec2 plazaCenter{0.0f};
    float plazaRadius = 7.5f;

    // The main structures.
    SortingHallSpec hall;
    VisitorCenterSpec visitorCenter;
    BaleShedSpec baleShed;
    std::vector<glm::vec3> silos;  // where each silo stands
    GatehouseSpec gatehouse;
    DropOffSpec dropOff;
    GardenSpec garden;
    glm::vec3 landmark{0.0f};

    // Copies of the reusable objects.
    std::vector<Placement> trees, streetLamps, parkLamps, benches, bollards;
    std::vector<BinPlacement> bins;
    std::vector<StreamPlacement> bales, skips;
    std::vector<TruckPlacement> trucks;

    static SiteLayout fromPlot(const citylab::PlotInfo& plot);
};

}  // namespace team29
