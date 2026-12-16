#pragma once

#include <array>
#include <vector>

namespace team24 {

constexpr float kPi = 3.14159265358979323846f;

// Shared palette for the Central Prison compound (realistic concrete, steel, and turf tones).
namespace palette {
constexpr float kYardAsphalt[3] = {0.31f, 0.33f, 0.36f};
constexpr float kEntryRoad[3] = {0.50f, 0.50f, 0.49f};
constexpr float kWalkwayConcrete[3] = {0.58f, 0.57f, 0.54f};
constexpr float kPlazaPaver[3] = {0.46f, 0.47f, 0.46f};
constexpr float kLawnGreen[3] = {0.29f, 0.43f, 0.24f};
constexpr float kConcrete[3] = {0.58f, 0.58f, 0.56f};
constexpr float kConcreteLight[3] = {0.72f, 0.71f, 0.68f};
constexpr float kConcreteDark[3] = {0.44f, 0.45f, 0.44f};
constexpr float kWallBeige[3] = {0.75f, 0.73f, 0.68f};
constexpr float kSteelDark[3] = {0.24f, 0.26f, 0.29f};
constexpr float kIronPicket[3] = {0.18f, 0.20f, 0.23f};
constexpr float kBarbedWire[3] = {0.72f, 0.75f, 0.79f};
constexpr float kTowerCabinWall[3] = {0.66f, 0.67f, 0.65f};
constexpr float kTowerGlass[3] = {0.15f, 0.25f, 0.35f};
constexpr float kTowerRoof[3] = {0.22f, 0.25f, 0.29f};
constexpr float kSearchlightLens[3] = {0.98f, 0.94f, 0.70f};
constexpr float kBeaconRed[3] = {0.86f, 0.16f, 0.14f};
constexpr float kSafetyYellow[3] = {0.90f, 0.70f, 0.14f};
constexpr float kSafetyRed[3] = {0.82f, 0.18f, 0.16f};
constexpr float kBarrierWhite[3] = {0.94f, 0.94f, 0.92f};
constexpr float kCourtSurface[3] = {0.56f, 0.30f, 0.24f};
constexpr float kCourtPaint[3] = {0.92f, 0.92f, 0.90f};
constexpr float kHoopOrange[3] = {0.90f, 0.36f, 0.12f};
constexpr float kInteriorFloor[3] = {0.48f, 0.49f, 0.48f};
constexpr float kInteriorWall[3] = {0.78f, 0.77f, 0.73f};
constexpr float kDeskWood[3] = {0.54f, 0.38f, 0.24f};
constexpr float kChairFabric[3] = {0.22f, 0.28f, 0.36f};
constexpr float kMattressBlue[3] = {0.26f, 0.38f, 0.54f};
constexpr float kTreeTrunk[3] = {0.40f, 0.27f, 0.16f};
constexpr float kLeafDark[3] = {0.19f, 0.40f, 0.16f};
constexpr float kLeafMid[3] = {0.25f, 0.49f, 0.20f};
constexpr float kLeafLight[3] = {0.32f, 0.56f, 0.23f};
constexpr float kTankBlue[3] = {0.14f, 0.56f, 0.84f};
constexpr float kHeliYellow[3] = {0.94f, 0.76f, 0.14f};
constexpr float kVanNavy[3] = {0.16f, 0.22f, 0.34f};
}  // namespace palette

// Dimensions in metres for the perimeter security wall and barbed wire assembly.
namespace fence_dim {
constexpr float kPlotInset = 1.05f;
constexpr float kGateClearMargin = 0.40f;
constexpr float kCurbHeight = 0.34f;
constexpr float kCurbWidth = 0.46f;
constexpr float kPostHeight = 3.80f;
constexpr float kPostSize = 0.44f;
constexpr float kPostBaySpacing = 15.50f;
constexpr float kOutriggerLength = 0.62f;
constexpr float kOutriggerAngleDeg = 38.0f;
constexpr float kCoilRadius = 0.22f;
constexpr float kCoilPitch = 4.00f;
constexpr float kCoilCenterY = 4.06f;
}  // namespace fence_dim

struct FenceSegmentSpec {
    float x0 = 0.0f;
    float z0 = 0.0f;
    float x1 = 0.0f;
    float z1 = 0.0f;
    bool includeStartPost = true;
    bool includeEndPost = true;
};

struct WatchtowerSpec {
    float x = 0.0f;
    float z = 0.0f;
    float yawDeg = 0.0f;
};

struct GatehouseSpec {
    float x = 10.2f;
    float z = 35.5f;
    float yawDeg = 0.0f;
    float barrierX = 5.30f;
    float barrierZ = 35.5f;
    float barrierAngleDeg = -42.0f;  // negative Z-rotation lifts arm extending along -x
    float doorAngleDeg = -82.0f;     // open door inward so player can walk inside
};

struct AdminBuildingSpec {
    float x = -22.0f;
    float z = 16.0f;
    float yawDeg = 90.0f;  // local +z faces +x toward the central courtyard
    float doorAngleDeg = 82.0f;
};

struct CellblockSpec {
    float x = 0.0f;
    float z = -29.0f;
    float yawDeg = 0.0f;  // local +z faces the main street entrance
    int floors = 5;
    float width = 38.0f;
    float depth = 13.0f;
    float floorHeight = 3.50f;
};

struct LawnBedSpec {
    float cx = 0.0f;
    float cz = 0.0f;
    float width = 10.0f;
    float depth = 10.0f;
    float stripeWidth = 2.4f;
    bool stripesAlongZ = true;
    bool hasCurb = true;
};

struct TreeSpec {
    float x = 0.0f;
    float z = 0.0f;
    float yawDeg = 0.0f;
    float scale = 1.0f;
};

struct SecurityLampSpec {
    float x = 0.0f;
    float z = 0.0f;
    float yawDeg = 0.0f;
    float heightScale = 1.0f;
};

// Complete static layout of the prison plot computed once in init().
struct PrisonLayout {
    float plotWidth = 80.0f;
    float plotDepth = 100.0f;
    float halfW = 40.0f;
    float halfD = 50.0f;
    float gateHalfClear = 5.4f;
    float fenceX = 38.95f;
    float fenceZ = 48.95f;

    // Plot-adaptive derived anchors computed from halfW / halfD in init() so scaling to 80x200 works seamlessly.
    float rearRoadZ = -38.8f;
    float waterTowerZ = -44.7f;
    float waterTowerHalfOffset = 22.5f;
    float yardMinX = 10.5f;
    float yardMaxX = 36.5f;
    float yardMinZ = -20.5f;
    float yardMaxZ = 24.5f;
    float checkpointZ = 9.0f;
    float shelterX = -12.6f;
    float shelterZ = 24.0f;
    float patrolBayX = 25.0f;
    float patrolBayZ = 34.0f;
    float basementCutMinX = 7.1f;
    float basementCutMaxX = 9.3f;
    float basementCutMinZ = -27.5f;
    float basementCutMaxZ = -24.0f;

    unsigned int grassTexture = 0;
    unsigned int gatehouseSignTexture = 0;
    unsigned int adminSignTexture = 0;
    unsigned int cellblockSignTexture = 0;

    std::vector<FenceSegmentSpec> fenceSegments;
    std::array<WatchtowerSpec, 4> watchtowers{};
    std::vector<LawnBedSpec> lawnBeds;
    std::array<GatehouseSpec, 2> gatehouses{};
    AdminBuildingSpec adminBuilding;
    CellblockSpec cellblock;
    std::vector<TreeSpec> trees;
    std::vector<SecurityLampSpec> securityLamps;
};

}  // namespace team24
