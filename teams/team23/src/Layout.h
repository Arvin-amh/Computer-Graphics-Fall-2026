// Where everything on the plot goes. The drawing functions only know their
// own local frame; this file is the data that places them (state, not geometry).
// All values are plot-local metres. makeLayout() derives them from the plot
// size, so a wider plot needs no change in the code.
#pragma once

#include <vector>

#include <citylab/CityLab.h>

namespace team23 {

// An axis-aligned area on the ground.
struct Rect {
    float x0, z0, x1, z1;
    float width() const { return x1 - x0; }
    float depth() const { return z1 - z0; }
    float centerX() const { return 0.5f * (x0 + x1); }
    float centerZ() const { return 0.5f * (z0 + z1); }
};

// One copy of a reused object: position, heading about y, uniform size.
struct Placement {
    float x, y, z;
    float yawDegrees;
    float scale;
};

struct ContainerSlot {
    float x, z;
    int tier;  // 0 on the ground, 1 on top of another, ...
    float yawDegrees;
    float length;
    int colour;  // index into palette::containers
};

struct VehicleSlot {
    float x, z;
    float yawDegrees;
    int colour;
};

struct DockBay {
    bool truckDocked;
    float lipDegrees;  // dock-leveller lip about its hinge: negative lifts it onto a trailer
};

struct Warehouse {
    glm::vec3 position;  // centre of the footprint
    float width, depth, wallHeight;
    float bayPitch;
    std::vector<DockBay> bays;
    float platformDepth;  // the loading dock in front of the +z wall
    float platformHeight;
};

struct Office {
    glm::vec3 position;
    float width, depth;
    int floors;
    float floorHeight;
    float doorX;             // centre of the entrance on the +z façade
    float doorOpenDegrees;   // the left door leaf, about its hinge
};

struct Gatehouse {
    glm::vec3 position;
    float barrierOpenDegrees;  // the boom, about its pivot
};

struct GantryCrane {
    glm::vec3 position;
    float span;        // between the leg frames, along x
    float legSpacing;  // between the legs of one frame, along z
    float height;
    float trolleyX;
    float spreaderY;
    int containerColour;
};

struct WaterTower {
    glm::vec3 position;
    float legHeight;
};

struct Layout {
    float halfWidth = 40.0f, halfDepth = 50.0f;

    // Ground areas
    Rect mainRoad, truckYard, containerYard, truckParking, visitorParking;
    Rect officePlaza, sidewalk, gateIsland, lawnPath, towerPlaza;

    // Structures
    Warehouse warehouse;
    Office office;
    Gatehouse gatehouse;
    GantryCrane crane;
    WaterTower waterTower;

    // Reused objects
    std::vector<ContainerSlot> containers;
    std::vector<VehicleSlot> trucks;
    std::vector<VehicleSlot> cars;
    std::vector<Placement> trees, floodlights, pallets, benches, flowerBeds;

    // Painted lines on the ground: x0, z0, x1, z1 rectangles.
    std::vector<Rect> whiteLines, yellowLines;
};

Layout makeLayout(const citylab::PlotInfo& plot);

// World (plot) x of dock bay i.
float bayCenterX(const Warehouse& w, int i);

}  // namespace team23
