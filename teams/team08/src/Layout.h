#pragma once

// Where everything stands on the plot. This is the "state" of the scene:
// positions, angles and sizes kept as data, separate from the drawing code
// (which only draws each object in its own local frame).

#include <vector>

#include <citylab/CityLab.h>

namespace team08 {

// ---- Building dimensions (metres) ------------------------------------------
constexpr float kMallWidth = 48.0f;
constexpr float kMallDepth = 28.0f;
constexpr float kMallFloorHeight = 4.5f;
constexpr int kMallFloors = 3;
constexpr int kMallFrontBays = 8;  // shop bays across the front, per floor
constexpr int kMallSideBays = 4;   // window bays on each side, per floor
constexpr float kMallRoofY = kMallFloorHeight * kMallFloors;

constexpr float kDomeRadius = 7.5f;
constexpr float kDomeHeight = 7.0f;
constexpr float kDrumHeight = 1.6f;

constexpr float kGarageWidth = 24.0f;
constexpr float kGarageDepth = 30.0f;
constexpr float kGarageDeckHeight = 3.2f;
constexpr int kGarageUpperDecks = 2;  // decks above the ground level
constexpr float kRampWidth = 4.6f;

constexpr float kFoodCourtWidth = 22.0f;
constexpr float kFoodCourtDepth = 14.0f;
constexpr float kFoodCourtWallHeight = 5.0f;
constexpr int kFoodCourtVaults = 3;

constexpr float kBoulevardHalfWidth = 5.0f;
constexpr float kPlazaRadius = 9.0f;

// ---- Instance data ------------------------------------------------------------
// One entry per copy of a reusable object: the same geometry, drawn many
// times with a different transform.
struct Placement {
    float x = 0.0f, y = 0.0f, z = 0.0f;
    float yaw = 0.0f;    // degrees about +y
    float scale = 1.0f;  // uniform size factor
};

struct CarSlot {
    Placement at;
    int colour = 0;  // index into the car palette
};

struct Rect {  // an axis-aligned area on the ground
    float x0, z0, x1, z1;
};

struct SiteLayout {
    explicit SiteLayout(const citylab::PlotInfo& plot);

    float halfWidth;   // plot.width / 2
    float halfDepth;   // plot.depth / 2
    float gateHalf;    // plot.gateWidth / 2

    // Building frames: the centre of each footprint on the ground. Each
    // building is drawn in its own frame, so moving one is one change here.
    Placement mall;
    Placement garage;
    Placement foodCourt;
    Placement fountain;
    Placement barrier;  // the boom gate on the garage driveway

    float mallFrontZ;     // z of the mall facade (plot frame)
    float driveX;         // centre line of the car driveway
    float driveHalfWidth;
    float crossPathZ;     // the path linking garage, boulevard and terrace

    std::vector<Rect> lawns;
    std::vector<Placement> trees;
    std::vector<Placement> lamps;
    std::vector<Placement> benches;
    std::vector<Placement> flowerBeds;
    std::vector<Placement> tables;  // food-court terrace (garage frame-free, plot frame)
    std::vector<CarSlot> cars;      // in the garage frame
};

}  // namespace team08
