#pragma once

#include <vector>

#include <citylab/CityLab.h>

// Where everything stands on the plot, kept as data apart from the drawing
// code. buildLayout() computes it once in init() from the plot size, so the
// drawing functions only read it.
namespace team14 {

// The place, heading and size of one object in its parent's frame.
struct Placement {
    glm::vec3 position{0.0f};
    float yawDeg = 0.0f;  // about +y
    glm::vec3 scale{1.0f};
};

// glTranslatef, glRotatef and glScalef for a Placement, in that order.
void applyPlacement(const Placement& p);

// An axis-aligned rectangle on the ground, in plot coordinates.
struct Rect {
    float x0, z0, x1, z1;
};

// A sunken pool: `center` is the middle of the water at ground level, the
// length runs along x.
struct PoolSpec {
    glm::vec3 center{0.0f};
    float length = 10.0f, width = 5.0f, depth = 1.5f;
    int lanes = 0;  // lane lines painted on the floor
    Rect hole() const {
        return {center.x - length * 0.5f, center.z - width * 0.5f, center.x + length * 0.5f, center.z + width * 0.5f};
    }
};

struct LoungerSpec {
    Placement place;
    float backrestDeg = 30.0f;  // how far the backrest is raised about its hinge
};

// One straight piece of the water slide, already chained to the previous one.
struct SlideSegment {
    glm::vec3 start{0.0f}, middle{0.0f};  // middle: where its support post stands
    float yawDeg = 0.0f, pitchDeg = 0.0f, length = 1.0f;
};

// Sizes of the structures in their own frames (metres).
namespace dims {
// Aquatic hall
constexpr float kHallWidth = 44.0f, kHallDepth = 30.0f;
constexpr float kPodiumHeight = 1.6f, kWallHeight = 8.0f, kWallThickness = 0.4f;
constexpr float kVaultRise = 4.5f, kVaultThickness = 0.4f;
constexpr float kIndoorPoolLength = 25.0f, kIndoorPoolWidth = 12.5f, kIndoorPoolZ = 2.0f;
constexpr int kEntranceSteps = 5;
constexpr float kEntranceStepHeight = kPodiumHeight / kEntranceSteps, kEntranceStepDepth = 0.35f;
constexpr float kEntranceWidth = 8.0f, kDoorWidth = 4.0f, kDoorHeight = 3.0f;
// Locker and changing pavilion
constexpr float kLockerWidth = 16.0f, kLockerDepth = 10.0f, kStorey = 3.6f;
// Kiosk
constexpr float kKioskWidth = 6.0f, kKioskDepth = 4.0f, kKioskHeight = 3.0f;
// Slide tower
constexpr float kSlideTowerSize = 4.0f, kSlideTopDeck = 8.6f;
// Diving tower
constexpr float kDivingTowerWidth = 4.0f, kDivingTowerDepth = 4.0f, kDivingTopHeight = 10.0f;
}  // namespace dims

struct SiteLayout {
    float halfWidth = 40.0f, halfDepth = 50.0f, gateHalfWidth = 5.0f;

    Placement hall, locker, kiosk, slideTower, divingTower, pumpHouse, fountain, waveSign;
    PoolSpec leisurePool, divingPool, splashPool;

    std::vector<LoungerSpec> loungers;
    std::vector<Placement> umbrellas, palms, branchingTrees, benches, flowerBeds, tables;
    std::vector<glm::vec3> lamps;
    std::vector<SlideSegment> slide;

    Rect plaza{};
    std::vector<Rect> paths;
};

SiteLayout buildLayout(const citylab::PlotInfo& plot);

}  // namespace team14
