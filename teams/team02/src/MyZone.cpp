// team02 - Science Museum
//
// Coordinates are plot-local metres: x across the frontage, z from the back
// (-) to the gate on the street (+), y up from the ground.
//
// Nothing here assumes the plot is 80 x 100 m. The plot size is read from
// ctx.plot() once in init(); buildings, paths and trees are placed as
// fractions of the plot half-width / half-depth, so the same code works on a
// single or a double plot.
//
//     python3 tools/citylab.py run team02      build and walk straight to your plot
//     python3 tools/citylab.py check team02    the same checks the graders run

#include <citylab/CityLab.h>
#include <algorithm>
#include <cmath>
#include <vector>

namespace team02 {

using namespace citylab;

namespace {

// ===========================================================================
// Constants
// ===========================================================================
constexpr float kPi       = 3.14159265f;
constexpr float kDegToRad = kPi / 180.0f;

// ---- Plot layout (fractions of the half-size) -----------------------------
constexpr float kPlanetariumFx = -0.600f;  // planetarium centre, x
constexpr float kCafeFx        =  0.600f;  // cafe centre, x
constexpr float kRowZ          =  0.0f;    // both buildings sit on the centre line
constexpr float kAtomFx        = -0.200f;  // atom sculpture, x
constexpr float kAtomFz        =  0.620f;  // atom sculpture, z
constexpr float kWalkEndFz     = -0.380f;  // back end of the main walkway (museum steps)
constexpr float kCrossWalkFz   =  0.300f;  // z of the cross walkway
constexpr float kBackPlazaFz   = -0.210f;  // plaza at the back end of the walkway

// ---- Ground layers (different heights avoid z-fighting) -------------------
constexpr float kGrassY = 0.01f;
constexpr float kPathY  = 0.02f;
constexpr float kPlazaY = 0.03f;

constexpr float kWalkWidth      = 5.0f;
constexpr float kCrossWalkWidth = 4.0f;
constexpr float kGatePlazaWidth = 12.0f;
constexpr float kGatePlazaDepth = 8.0f;
constexpr float kForecourtZ     = 11.0f;  // forecourt centre in front of a building
constexpr float kForecourtDepth = 8.0f;
constexpr float kAtomPlazaSize  = 14.0f;

// ---- Planetarium ----------------------------------------------------------
// Everything below is derived from the wall radius, so the building can be
// resized by changing kWallRadius (and the interior/entrance follow).
// Wall ring: 12 bays of 30 degrees; bay 0 (facing +z) is the entrance.
constexpr int   kBayCount      = 12;
constexpr float kBayStepDeg    = 360.0f / kBayCount;
constexpr float kWallRadius    = 10.0f;   // centre line of the wall ring
constexpr float kBayWidth      = 2.0f * kWallRadius * 0.267949f;  // 2 R tan(15 deg)
constexpr float kWallThickness = 0.8f;
constexpr float kWallHeight    = 4.2f;
constexpr float kFloorY        = 0.35f;   // top of the foundation
constexpr float kWallTop       = kFloorY + kWallHeight;

constexpr float kFoundationRadius = kWallRadius + 2.6f;

// Dome: a hemisphere on top of the wall ring (outer shell + inner screen).
constexpr float kDomeRadius      = kWallRadius + 0.35f;
constexpr float kInnerDomeRadius = kWallRadius;  // covers the inner wall corners
constexpr int   kDomeRings       = 8;
constexpr int   kDomeSegments    = 24;
constexpr int   kGlassEvery      = 6;     // every 6th meridian is a glass band

// Stars on the inner dome (golden-angle spiral).
constexpr int   kStarCount       = 220;
constexpr float kGoldenAngle     = 2.39996f;

// Interior.
constexpr float kInteriorFloorRadius = kWallRadius - kWallThickness * 0.5f - 0.05f;
constexpr float kInteriorFloorLift   = 0.02f;
constexpr int   kAisleLightCount     = 8;

// Entrance: the doorway fills most of the empty bay.
constexpr float kPlanDoorHalfWidth = kBayWidth * 0.5f - 0.3f;
constexpr float kPlanDoorHeight    = 3.2f;
constexpr float kPlanDoorOpenDeg   = 75.0f;

// Seating: concentric arcs around the projector, aisle left open at +z.
struct SeatRow {
    float radius;
    int   count;
};
constexpr SeatRow kSeatRows[] = {{4.4f, 13}, {6.2f, 19}, {8.0f, 25}};
constexpr float kSeatArcStartDeg = 40.0f;
constexpr float kSeatArcEndDeg   = 320.0f;

// ---- Cafe (local frame: origin at the centre of the building) -------------
constexpr float kCafeWidth    = 16.0f;
constexpr float kCafeDepth    = 14.0f;
constexpr float kCafeHalfW    = kCafeWidth * 0.5f;
constexpr float kCafeHalfD    = kCafeDepth * 0.5f;
constexpr float kCafeSlab     = 0.35f;                         // floor level
constexpr float kCafeWallH    = 5.0f;
constexpr float kCafeWallT    = 0.35f;
constexpr float kCafeWallTop  = kCafeSlab + kCafeWallH;
constexpr float kCafeWallMidY = kCafeSlab + kCafeWallH * 0.5f;
constexpr float kCafeWallX    = kCafeHalfW - kCafeWallT * 0.5f; // side wall centre
constexpr float kCafeWallZ    = kCafeHalfD - kCafeWallT * 0.5f; // front/back wall centre
constexpr float kCafePierW    = 1.5f;
constexpr float kCafeBeamH    = 1.0f;
constexpr float kCafeBeamBottom = kCafeWallTop - kCafeBeamH;
constexpr float kCafeSillTop  = 1.5f;
constexpr float kCafeDoorW    = 3.0f;
constexpr float kCafeDoorH    = 2.8f;
constexpr float kCafeDoorOpenDeg = 65.0f;

constexpr float kCafeAwningWidth = 13.0f;
constexpr float kCafeAwningDepth = 2.5f;
constexpr int   kCafeAwningStripes = 12;
constexpr float kCafeAwningPostX = 6.2f;
constexpr float kCafeAwningPostZ = kCafeHalfD + 2.0f;

constexpr float kCafeCounterZ     = -4.0f;
constexpr float kCafeCounterWidth = 7.0f;
constexpr float kCafeCounterTopWidth = 7.4f;
constexpr float kCafeCounterTopDepth = 1.45f;

// Outdoor tables (offset from the cafe centre). Front row on the terrace,
// second row on the east patio; the cross walkway ends at the cafe centre.
struct TableSpec {
    float dx;
    float dz;
};
constexpr TableSpec kCafeTables[] = {
    {-10.0f, kCafeHalfD + 4.0f}, {-7.0f, kCafeHalfD + 4.0f}, {-4.0f, kCafeHalfD + 4.0f},
    {  4.0f, kCafeHalfD + 4.0f}, { 7.0f, kCafeHalfD + 4.0f}, {10.0f, kCafeHalfD + 4.0f},
    {  4.0f, kCafeHalfD + 8.5f}, { 7.0f, kCafeHalfD + 8.5f}, {10.0f, kCafeHalfD + 8.5f},
};
constexpr float kCafeChairOffsetZ   = 1.45f;
constexpr float kCafeTerraceWidth   = 24.0f;
constexpr float kPlanForecourtWidth = 12.0f;

// Warm LED strip above the counter.
constexpr float kCafeLedZ = kCafeCounterZ + 1.0f;

// ---- Park benches ---------------------------------------------------------
constexpr float kBenchHalfW   = 0.9f;    // half length of the seat
constexpr float kBenchHalfD   = 0.3f;    // half depth, used for the collider
constexpr float kBenchSeatH   = 0.45f;
constexpr float kBenchHeight  = 0.95f;   // collider height
constexpr float kWalkBenchX   = kWalkWidth * 0.5f + 0.6f;   // beside the main walkway
constexpr float kCrossBenchDz = kCrossWalkWidth * 0.5f + 0.9f;  // beside the cross walkway
constexpr float kAtomBenchOffset = 6.2f; // from the atom centre, inside its plaza

// ---- Atom sculpture -------------------------------------------------------
constexpr float kOrbitRadius = 4.5f;
constexpr float kAtomColliderHalf = 4.0f;

// ---- Science museum (local frame: origin at the centre of the footprint) ---
// Two storeys. The long side faces the street (+z) and the entrance is in the
// middle of it. Upper floor: botanical museum under a half-cylinder glass roof.
// Ground floor: info table (left), suspended solar system
// (centre), three fossils, spiral stair (right), glass cases on every wall.
constexpr float kMuseumFz      = -0.600f;  // centre z, fraction of the half-depth
constexpr float kMuseumHalfL   = 18.0f;    // half length (x)
constexpr float kMuseumHalfD   = 10.0f;    // half depth (z)
constexpr float kMuseumWallT   = 0.5f;
constexpr float kMuseumBase    = 0.35f;    // top of the foundation = floor level
constexpr float kMuseumCeil1   = 5.85f;    // underside of the upper floor slab
constexpr float kMuseumSlab2T  = 0.40f;
constexpr float kMuseumFloor2  = kMuseumCeil1 + kMuseumSlab2T;       // 6.25
constexpr float kGlassWallH    = 3.2f;     // upper floor: glass walls
constexpr float kEaveY         = kMuseumFloor2 + kGlassWallH;  // vault springs here
constexpr float kMuseumWallH   = kMuseumFloor2 - kMuseumBase;  // solid ground floor
constexpr float kMuseumWallMidY = kMuseumBase + kMuseumWallH * 0.5f;
constexpr float kMuseumWallX   = kMuseumHalfL - kMuseumWallT * 0.5f;  // side wall centre
constexpr float kMuseumWallZ   = kMuseumHalfD - kMuseumWallT * 0.5f;  // front/back wall centre
constexpr float kMuseumInnerX  = kMuseumHalfL - kMuseumWallT;
constexpr float kMuseumInnerZ  = kMuseumHalfD - kMuseumWallT;

constexpr float kMuseumDoorW       = 5.0f;
constexpr float kMuseumDoorH       = 3.6f;
constexpr float kMuseumDoorOpenDeg = 80.0f;
constexpr float kMuseumCanopyW     = 8.0f;
constexpr float kMuseumCanopyD     = 3.8f;

// Ground-floor windows.
constexpr float kWindowW        = 2.4f;
constexpr float kWindowPitch    = 3.2f;
constexpr float kWindowLowY     = 4.4f;    // clerestory, centre
constexpr float kWindowLowH     = 2.0f;

// Interior layout (x is across the building; +x is the visitor's right).
constexpr float kInfoTableX     = -12.0f;  // circular information table (left)
constexpr float kStairX         = 12.0f;   // spiral staircase (right)

// Spiral staircase.
constexpr int   kStairSteps     = 30;
constexpr float kStairStepDeg   = 18.0f;   // angle between two steps
constexpr float kStairTreadDeg  = 22.0f;   // angular width of one tread
constexpr float kStairStartDeg  = 160.0f;  // first step faces the room centre
constexpr float kStairInnerR    = 0.30f;   // also the radius of the centre column
constexpr float kStairOuterR    = 2.0f;
constexpr float kStairTreadT    = 0.15f;
constexpr float kStairRise      = (kMuseumFloor2 - kMuseumBase) / kStairSteps;
constexpr float kStairRailH     = 0.95f;
constexpr float kStairHoleHalf  = 2.15f;   // opening in the upper floor

// Suspended solar system.
constexpr float kSolarY          = 4.4f;   // height of the orbital plane
constexpr float kSunRadius       = 0.9f;
constexpr int   kOrbitLineSegments = 64;

// Display cases (glass above a cabinet).
constexpr float kCaseW      = 2.2f;
constexpr float kCaseD      = 1.0f;
constexpr float kCaseBaseH  = 0.9f;
constexpr float kCaseGlassH = 1.7f;
constexpr int   kBackCases  = 12;          // along the back wall
constexpr int   kSideCases  = 5;           // along each side wall
constexpr int   kFrontCases = 4;           // each side of the door

// Fossil hall.
constexpr int   kRexVertebrae      = 24;
constexpr int   kRexRibPairs       = 7;
constexpr int   kAmmoniteSegments  = 54;
constexpr float kAmmoniteStepDeg   = 20.0f;
constexpr float kAmmoniteR0        = 0.18f;   // radius of the spiral's first segment
constexpr float kAmmoniteCentreY   = 2.4f;
constexpr int   kTrilobiteSegments = 11;

struct Rgb {
    float r, g, b;
};

// Crystals and rocks are chosen per case by index.
constexpr Rgb kCrystalColors[] = {
    {0.62f, 0.30f, 0.82f},  // amethyst
    {0.95f, 0.78f, 0.22f},  // citrine
    {0.95f, 0.55f, 0.70f},  // rose quartz
    {0.15f, 0.70f, 0.42f},  // emerald
    {0.35f, 0.80f, 0.85f},  // aquamarine
    {0.90f, 0.93f, 0.97f},  // clear quartz
    {0.80f, 0.12f, 0.20f},  // ruby
    {0.18f, 0.32f, 0.85f},  // sapphire
};
constexpr int kCrystalColorCount = sizeof(kCrystalColors) / sizeof(kCrystalColors[0]);

constexpr Rgb kRockColors[] = {
    {0.55f, 0.54f, 0.52f},  // granite
    {0.10f, 0.10f, 0.12f},  // obsidian
    {0.78f, 0.62f, 0.40f},  // sandstone
    {0.10f, 0.45f, 0.30f},  // malachite
    {0.25f, 0.26f, 0.28f},  // basalt
    {0.78f, 0.68f, 0.25f},  // pyrite
};
constexpr int kRockColorCount = sizeof(kRockColors) / sizeof(kRockColors[0]);

// One planet of the solar system model.
struct PlanetSpec {
    float orbit;      // orbit radius (m)
    float radius;     // planet radius (m)
    Rgb   color;
    float phaseDeg;   // where on its orbit the planet hangs
    bool  ring;
};
constexpr PlanetSpec kPlanets[] = {
    {1.5f, 0.12f, {0.62f, 0.58f, 0.55f},  20.0f, false},  // Mercury
    {2.1f, 0.20f, {0.90f, 0.75f, 0.45f}, 110.0f, false},  // Venus
    {2.8f, 0.22f, {0.20f, 0.45f, 0.85f}, 200.0f, false},  // Earth
    {3.4f, 0.16f, {0.80f, 0.35f, 0.20f}, 290.0f, false},  // Mars
    {4.4f, 0.52f, {0.85f, 0.68f, 0.50f},  45.0f, false},  // Jupiter
    {5.3f, 0.44f, {0.90f, 0.82f, 0.60f}, 150.0f, true },  // Saturn
    {6.0f, 0.30f, {0.55f, 0.80f, 0.85f}, 250.0f, false},  // Uranus
    {6.6f, 0.30f, {0.25f, 0.35f, 0.80f}, 330.0f, false},  // Neptune
};

// Fossil placement on the museum floor (yaw about y, degrees).
struct FossilPose {
    float x, z, yawDeg;
};
constexpr FossilPose kRexPose       = {-5.8f, -2.0f, 35.0f};
constexpr FossilPose kAmmonitePose  = { 5.8f, -4.8f, -20.0f};
constexpr FossilPose kTrilobitePose = { 5.2f,  4.2f, 15.0f};

// Plinth half-sizes (shared by drawing and colliders).
constexpr float kRexPlinthHalfX       = 1.6f;
constexpr float kRexPlinthHalfZ       = 4.2f;
constexpr float kAmmonitePlinthHalfX  = 1.2f;
constexpr float kAmmonitePlinthHalfZ  = 0.6f;
constexpr float kTrilobitePlinthHalfX = 1.3f;
constexpr float kTrilobitePlinthHalfZ = 2.2f;

// ---- Botanical museum (upper floor, museum frame, y = 0 on its floor) -----
constexpr float kVaultR        = kMuseumWallZ;   // half-cylinder glass roof (axis = x)
constexpr int   kVaultSegments = 12;
constexpr int   kVaultRibs     = 7;
constexpr float kFountainR     = 2.2f;
constexpr float kBedH          = 0.35f;          // planter height
constexpr float kRailH         = 1.05f;

// The stair arrives on a small landing that leads off the +x side of the hole.
constexpr float kLandingX0 = kStairX + 0.40f;
constexpr float kLandingX1 = kStairX + kStairHoleHalf;
constexpr float kLandingZ0 = -0.95f;
constexpr float kLandingZ1 =  0.35f;

enum class Plant { Cactus, Tropical, Flower, Carnivorous };

struct BedSpec {
    float x, z, w, d;   // centre and size on the floor
    Plant plant;
};
// Four plant families, one per quarter: a long bed along the wall and an
// island, with the walkway running between them.
constexpr BedSpec kBeds[] = {
    {-9.2f, -7.9f, 15.4f, 2.6f, Plant::Cactus},      {-5.8f, -3.0f, 4.0f, 2.0f, Plant::Cactus},
    { 9.2f, -7.9f, 15.4f, 2.6f, Plant::Tropical},    { 5.8f, -3.0f, 4.0f, 2.0f, Plant::Tropical},
    {-9.2f,  7.9f, 15.4f, 2.6f, Plant::Flower},      {-5.8f,  3.0f, 4.0f, 2.0f, Plant::Flower},
    { 9.2f,  7.9f, 15.4f, 2.6f, Plant::Carnivorous}, { 5.8f,  3.0f, 4.0f, 2.0f, Plant::Carnivorous},
};

// How densely each family is planted. Rows run along the bed; a plant is
// never placed closer than edgeX to the short ends of the soil. Tune these
// first if `check` reports too many vertices.
struct FamilyStyle {
    float spacing;     // distance between plants along a row (m)
    int   rows;        // rows across the bed
    float edgeX;       // clear soil kept at both ends of the bed (m)
    float aisleShift;  // single-row beds: move the row towards the aisle (m)
};
constexpr FamilyStyle kFamilyStyles[] = {
    {2.10f, 2, 0.70f, 0.0f},   // Cactus
    {2.00f, 1, 1.50f, 0.3f},   // Tropical (wide crowns: keep them off the glass)
    {1.35f, 1, 0.35f, 0.0f},   // Flower (fewer instances to stay within the vertex budget)
    {2.20f, 1, 0.50f, 0.0f},   // Carnivorous
};
constexpr float kBedEdgeZ = 0.45f;   // clear soil along the long sides

// ---- Botanical museum: picture signs ---------------------------------------
// Every sign shows one picture from the team folder. Drop the image into
// assets/ using the file name listed here; until then a plain panel is drawn.
// The first four are the family labels (index = Plant enum), then the
// free-standing botany / wildlife panels.
constexpr const char* kSignImages[] = {
    "assets/sign_cactus.png",       "assets/sign_tropical.png",
    "assets/sign_flower.png",       "assets/sign_carnivorous.png",
    "assets/info_botany_1.jpg",     "assets/info_botany_2.png",
    "assets/info_botany_3.jpg",
    "assets/info_wildlife_1.png",   "assets/info_wildlife_2.jpg",
};
constexpr int kSignImageCount = sizeof(kSignImages) / sizeof(kSignImages[0]);

// Low tilted label at the aisle side of every bed.
constexpr float kBedSignW       = 1.0f;
constexpr float kBedSignH       = 0.7f;
constexpr float kBedSignLegH    = 0.55f;
constexpr float kBedSignTiltDeg = 30.0f;
constexpr float kBedSignGap     = 0.55f;   // from the kerb to the sign

// Upright panel at reading height, standing in the open floor space.
constexpr float kInfoSignW    = 1.3f;
constexpr float kInfoSignH    = 1.0f;
constexpr float kInfoSignLegH = 0.7f;      // board bottom; top is about eye height

struct InfoSignSpec {
    int   image;        // index into kSignImages
    float x, z;         // museum frame, on the upper floor
    float yawDeg;       // faces +z at 0
};
constexpr InfoSignSpec kInfoSigns[] = {
    {4, -16.1f, -3.4f,  90.0f}, {7, -16.1f,  3.4f,  90.0f},   // west wall
    {5, -11.5f, -4.6f,   0.0f}, {8, -11.5f,  4.6f, 180.0f},   // west hall
    {6,  16.3f, -4.2f, -90.0f},                               // by the stair landing
};

// Where the label of a bed stands: just outside the kerb, on the side that
// faces the middle of the hall, turned to face the visitor.
struct SignPose {
    float x, z, yawDeg;
};
// Only the long bed of each family carries a label; the island beside it
// belongs to the same family.
bool hasBedSign(const BedSpec& bed) {
    return bed.w > 10.0f;
}
SignPose bedSignPose(const BedSpec& bed) {
    const float towardsAisle = (bed.z < 0.0f) ? 1.0f : -1.0f;
    return {bed.x, bed.z + towardsAisle * (bed.d * 0.5f + kBedSignGap),
            towardsAisle > 0.0f ? 0.0f : 180.0f};
}

// Guard rail round the stair opening (centre x/z and half sizes, museum frame).
// The gap in the +x side is where the landing steps onto the floor.
struct RailSpec {
    float x, z, hx, hz;
};
constexpr float kHoleEdge = kStairHoleHalf + 0.05f;
constexpr RailSpec kRails[] = {
    {kStairX, -kHoleEdge, kHoleEdge, 0.05f},
    {kStairX,  kHoleEdge, kHoleEdge, 0.05f},
    {kStairX - kHoleEdge, 0.0f, 0.05f, kHoleEdge},
    {kStairX + kHoleEdge, (-kHoleEdge - 1.1f) * 0.5f, 0.05f, (kHoleEdge - 1.1f) * 0.5f},
    {kStairX + kHoleEdge, ( kHoleEdge + 0.4f) * 0.5f, 0.05f, (kHoleEdge - 0.4f) * 0.5f},
    {(kLandingX0 + kLandingX1) * 0.5f, kLandingZ1 + 0.05f,            // landing side
     (kLandingX1 - kLandingX0) * 0.5f, 0.05f},
};

// ---- Cafe paintings (cafe frame) ------------------------------------------
struct PaintingSpec {
    const char* file;       // picture inside the team folder
    float x, y, z, yawDeg;  // centre on the inner wall face, facing the room
    float w, h;             // picture size without the frame
};
constexpr float kArtBackZ = -kCafeHalfD + kCafeWallT + 0.06f;
constexpr float kArtSideX =  kCafeHalfW - kCafeWallT - 0.06f;
constexpr PaintingSpec kPaintings[] = {
    {"assets/painting1.jpg", -5.5f, 2.7f, kArtBackZ,   0.0f, 2.4f, 1.8f},
    {"assets/painting2.png",  0.0f, 3.4f, kArtBackZ,   0.0f, 3.2f, 2.4f},
    {"assets/painting3.png",  5.5f, 2.7f, kArtBackZ,   0.0f, 2.4f, 1.8f},
    {"assets/painting4.jpg", -kArtSideX, 2.6f, -2.5f,  90.0f, 2.4f, 1.8f},
    {"assets/painting5.png", -kArtSideX, 2.6f,  2.5f,  90.0f, 2.4f, 1.8f},
    {"assets/painting6.png",  kArtSideX, 2.6f, -2.5f, -90.0f, 2.4f, 1.8f},
    {"assets/painting7.png",  kArtSideX, 2.6f,  2.5f, -90.0f, 2.4f, 1.8f},
};
constexpr int kPaintingCount = sizeof(kPaintings) / sizeof(kPaintings[0]);

// ===========================================================================
// Plot layout and tree placement (state, not geometry)
// ===========================================================================
struct Layout {
    float halfW = 0.0f;
    float halfD = 0.0f;
    float planX = 0.0f;
    float cafeX = 0.0f;
    float atomX = 0.0f;
    float atomZ = 0.0f;
    float museumX = 0.0f;
    float museumZ = 0.0f;
};

Layout makeLayout(const PlotInfo& plot) {
    Layout l;
    l.halfW = plot.width * 0.5f;
    l.halfD = plot.depth * 0.5f;
    l.planX = kPlanetariumFx * l.halfW;
    l.cafeX = kCafeFx * l.halfW;
    l.atomX = kAtomFx * l.halfW;
    l.atomZ = kAtomFz * l.halfD;
    l.museumX = 0.0f;                    // on the main axis
    l.museumZ = kMuseumFz * l.halfD;
    return l;
}

// One bench: position on the plot and the direction it faces (yaw about y).
struct BenchSpec {
    float x, z, yawDeg;
};

// Yaw that turns a bench (modelled facing +z) towards the point (tx, tz).
float yawTowards(float x, float z, float tx, float tz) {
    return std::atan2(tx - x, tz - z) / kDegToRad;
}

// Benches sit beside the walkways, round the atom sculpture and on the plazas.
// Positions come from the layout, so they follow the plot if it changes size.
std::vector<BenchSpec> makeBenches(const Layout& l) {
    std::vector<BenchSpec> b;

    // Pairs facing each other across the main walkway.
    for (float z : {0.66f * l.halfD, 0.16f * l.halfD}) {
        b.push_back({-kWalkBenchX, z,  90.0f});
        b.push_back({ kWalkBenchX, z, -90.0f});
    }

    // Three round the atom sculpture, all facing it.
    const float a = kAtomBenchOffset;
    b.push_back({l.atomX - a, l.atomZ, yawTowards(l.atomX - a, l.atomZ, l.atomX, l.atomZ)});
    b.push_back({l.atomX, l.atomZ - a, yawTowards(l.atomX, l.atomZ - a, l.atomX, l.atomZ)});
    b.push_back({l.atomX, l.atomZ + a, yawTowards(l.atomX, l.atomZ + a, l.atomX, l.atomZ)});

    // Both sides of the cross walkway, between the planetarium and the cafe.
    const float crossZ = kCrossWalkFz * l.halfD;
    for (float x : {-0.30f * l.halfW, 0.225f * l.halfW}) {
        b.push_back({x, crossZ + kCrossBenchDz, 180.0f});
    }

    // Museum forecourt and the plaza at the back of the main axis.
    const float forecourtZ = l.museumZ + kMuseumHalfD + 3.5f;
    const float backZ      = kBackPlazaFz * l.halfD;
    b.push_back({-5.5f, forecourtZ,  90.0f});
    b.push_back({ 5.5f, forecourtZ, -90.0f});
    b.push_back({-6.5f, backZ,  90.0f});
    b.push_back({ 6.5f, backZ, -90.0f});
    return b;
}

// One tree instance: position as a fraction of the half-size, plus a scale.
// The tree geometry is defined once (drawTree) and drawn once per entry.
struct TreeSpec {
    float fx;
    float fz;
    float scale;
};

constexpr TreeSpec kTrees[] = {
    // Back rows
    {-0.850f, -0.88f, 1.2f}, {-0.425f, -0.88f, 1.0f}, { 0.000f, -0.88f, 1.3f},
    { 0.425f, -0.88f, 0.9f}, { 0.850f, -0.88f, 1.1f},
    // (the museum stands at the middle of this row, so only the flanks remain)
    {-0.850f, -0.56f, 1.0f}, {-0.620f, -0.56f, 1.1f},
    { 0.620f, -0.56f, 1.2f}, { 0.850f, -0.56f, 1.0f},
    // Beside the buildings
    {-0.960f,  0.00f, 1.0f}, { 0.960f,  0.00f, 1.0f},
    {-0.200f,  0.04f, 0.9f}, { 0.200f,  0.04f, 0.9f},
    // Front right
    { 0.250f,  0.44f, 1.1f}, { 0.600f,  0.44f, 1.0f}, { 0.900f,  0.44f, 1.2f},
    { 0.250f,  0.76f, 1.0f}, { 0.600f,  0.76f, 1.3f}, { 0.900f,  0.76f, 1.0f},
    // Front left
    {-0.550f,  0.44f, 1.0f}, {-0.850f,  0.44f, 1.2f},
    {-0.800f,  0.74f, 1.1f}, {-0.550f,  0.92f, 0.9f},
    // Added: fill the open lawns (checked against paths, plazas and buildings)
    {-0.850f,  0.64f, 1.1f}, {-0.675f,  0.88f, 1.0f},
    {-0.925f,  0.24f, 1.2f}, {-0.825f, -0.24f, 1.0f},
    { 0.750f, -0.28f, 1.1f}, { 0.925f, -0.44f, 1.2f},
    {-0.925f, -0.44f, 1.1f}, {-0.300f,  0.16f, 1.0f},
    { 0.350f,  0.60f, 1.1f}, { 0.750f,  0.92f, 1.1f},
    {-0.375f,  0.90f, 1.2f}, {-0.600f,  0.62f, 1.1f},
};

// ===========================================================================
// Small helpers
// ===========================================================================

// A box centred at (x, y, z).
void boxAt(float x, float y, float z, float w, float h, float d) {
    glPushMatrix();
    glTranslatef(x, y, z);
    shapes::box(w, h, d);
    glPopMatrix();
}

// A flat rectangle on the ground, centred at (x, z).
void flatAt(float x, float y, float z, float w, float d) {
    glPushMatrix();
    glTranslatef(x, y, z);
    shapes::plane(w, d);
    glPopMatrix();
}

// Rotate about the point p (given in the current local frame): T(p) * R * T(-p).
void rotateAboutPoint(float angleDeg, float ax, float ay, float az,
                      float px, float py, float pz) {
    glTranslatef(px, py, pz);                // T(p)
    glRotatef(angleDeg, ax, ay, az);         // R
    glTranslatef(-px, -py, -pz);             // T(-p)
}

// ===========================================================================
// Reusable geometry (always drawn in its own local frame)
// ===========================================================================

// Tree: origin on the ground. The canopy is a leaf node, so its
// non-uniform scale does not distort anything else.
void drawTree() {
    glColor3f(0.36f, 0.25f, 0.16f);
    shapes::cylinder(0.15f, 1.8f, 6, false);

    glColor3f(0.20f, 0.45f, 0.22f);
    glPushMatrix();
    glTranslatef(0.0f, 2.8f, 0.0f);
    glScalef(1.0f, 1.3f, 1.0f);               // taller than wide
    shapes::sphere(1.2f, 5, 3);
    glPopMatrix();
}

// Park bench: origin on the ground, front of the seat towards +z. The back
// rest leans away from the sitter (a rotation about x, not about y).
void drawBench() {
    glColor3f(0.30f, 0.32f, 0.36f);                       // steel side frames
    for (int side = -1; side <= 1; side += 2) {
        boxAt(side * kBenchHalfW * 0.9f, kBenchSeatH * 0.5f, 0.0f, 0.06f, kBenchSeatH, 0.46f);
    }
    glColor3f(0.58f, 0.40f, 0.24f);                       // timber
    boxAt(0.0f, kBenchSeatH, 0.0f, 2.0f * kBenchHalfW, 0.06f, 0.50f);   // seat
    glPushMatrix();
    glTranslatef(0.0f, kBenchSeatH + 0.28f, -0.23f);
    glRotatef(-10.0f, 1.0f, 0.0f, 0.0f);
    shapes::box(2.0f * kBenchHalfW, 0.40f, 0.05f);        // back rest
    glPopMatrix();
}

// Two glass door leaves, each modelled closed and swung open outwards (+z)
// about its outer edge. Origin: bottom centre of the doorway (xy-plane).
// The caller sets the colour.
void drawDoorLeaves(float doorWidth, float doorHeight, float openDeg) {
    const float leafW = doorWidth * 0.5f;
    for (int side = -1; side <= 1; side += 2) {
        const float centreX = side * leafW * 0.5f;   // closed leaf centre
        const float hingeX  = side * leafW * 0.5f;   // p: outer edge, leaf frame

        glPushMatrix();
        glTranslatef(centreX, doorHeight * 0.5f, 0.0f);
        rotateAboutPoint(side * openDeg, 0.0f, 1.0f, 0.0f, hingeX, 0.0f, 0.0f);
        shapes::box(leafW, doorHeight, 0.06f);
        glPopMatrix();
    }
}

// HAND-MADE SHAPE 1: wedge (right triangular prism, 5 faces).
// Unit size, centred on x/z, base at y = 0, sloping down towards +z.
void drawWedge() {
    // Bottom corners a b c d, top-back edge e f.
    const float a[3] = {-0.5f, 0.0f, -0.5f};
    const float b[3] = { 0.5f, 0.0f, -0.5f};
    const float c[3] = { 0.5f, 0.0f,  0.5f};
    const float d[3] = {-0.5f, 0.0f,  0.5f};
    const float e[3] = {-0.5f, 1.0f, -0.5f};
    const float f[3] = { 0.5f, 1.0f, -0.5f};

    glBegin(GL_QUADS);
    // Bottom (faces down).
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3fv(a); glVertex3fv(b); glVertex3fv(c); glVertex3fv(d);
    // Back (faces -z).
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3fv(a); glVertex3fv(e); glVertex3fv(f); glVertex3fv(b);
    // Slope (faces up and +z).
    glNormal3f(0.0f, 0.7071f, 0.7071f);
    glVertex3fv(e); glVertex3fv(d); glVertex3fv(c); glVertex3fv(f);
    glEnd();

    glBegin(GL_TRIANGLES);
    // Right side (faces +x).
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3fv(b); glVertex3fv(f); glVertex3fv(c);
    // Left side (faces -x).
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3fv(a); glVertex3fv(d); glVertex3fv(e);
    glEnd();
}

// HAND-MADE SHAPE 2: hemispherical dome shell (24 x 6 quads).
// Points come from rotating a quarter-circle profile about y.
struct DomePoint {
    float x, y, z;
};

// Ring 0 is the apex, ring == kDomeRings is the base.
DomePoint domePoint(float radius, int ring, int seg) {
    const float phi   = 0.5f * kPi * static_cast<float>(ring) / kDomeRings;
    const float theta = 2.0f * kPi * static_cast<float>(seg) / kDomeSegments;
    return {radius * std::sin(phi) * std::cos(theta),
            radius * std::cos(phi),
            radius * std::sin(phi) * std::sin(theta)};
}

// Base at y = 0, apex at y = radius. The outer shell has a chequer of silver
// panels and a few blue glass bands; the inner shell is a dark screen.
void drawDomeShell(float radius, bool facesInward) {
    const float normalSign = facesInward ? -1.0f : 1.0f;

    glBegin(GL_QUADS);
    for (int ring = 0; ring < kDomeRings; ++ring) {
        for (int seg = 0; seg < kDomeSegments; ++seg) {
            const DomePoint a = domePoint(radius, ring,     seg);
            const DomePoint b = domePoint(radius, ring + 1, seg);
            const DomePoint c = domePoint(radius, ring + 1, seg + 1);
            const DomePoint d = domePoint(radius, ring,     seg + 1);

            // Counter-clockwise as seen from the visible side.
            const DomePoint outer[4] = {a, d, c, b};
            const DomePoint inner[4] = {a, b, c, d};
            const DomePoint* quad = facesInward ? inner : outer;

            if (facesInward) {
                glColor3f(0.03f, 0.05f, 0.12f);
            } else if (seg % kGlassEvery == 0) {
                glColor3f(0.08f, 0.26f, 0.52f);
            } else if ((ring + seg) % 2 == 0) {
                glColor3f(0.84f, 0.88f, 0.92f);
            } else {
                glColor3f(0.76f, 0.80f, 0.85f);
            }

            for (int i = 0; i < 4; ++i) {
                glNormal3f(normalSign * quad[i].x / radius,
                           normalSign * quad[i].y / radius,
                           normalSign * quad[i].z / radius);
                glVertex3f(quad[i].x, quad[i].y, quad[i].z);
            }
        }
    }
    glEnd();
}

// One planetarium wall bay in its own frame: origin at the centre of the
// panel, +z pointing out of the building, +x along the wall.
// Level 3 of the hierarchy: panel, two windows, fin (4 parts).
void drawWallBay(int bay) {

    // Chrome panel (unit box, non-uniform scale).
    const float tone = (bay % 2 == 0) ? 0.72f : 0.66f;
    glColor3f(tone, tone + 0.03f, tone + 0.07f);
    glPushMatrix();
    glScalef(kBayWidth, kWallHeight, kWallThickness);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Two tall blue glass windows on the outer face.
    glColor3f(0.08f, 0.26f, 0.52f);
    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(side * kBayWidth * 0.21f, 0.0f, kWallThickness * 0.5f + 0.01f);
        glScalef(kBayWidth * 0.2f, kWallHeight * 0.76f, 0.04f);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }

    // Bright vertical fin on the +x edge; hides the notch between bays.
    glColor3f(0.88f, 0.90f, 0.94f);
    boxAt(kBayWidth * 0.5f, 0.0f, 0.0f, 0.26f, kWallHeight, kWallThickness + 0.16f);
}

// One reclining seat. Origin on the floor, front faces +z.
void drawSeat() {
    const float pedestalH = 0.30f;
    const float cushionH  = 0.16f;
    const float backW     = 0.90f;
    const float backH     = 0.85f;
    const float backT     = 0.14f;

    // Pedestal and cushion.
    glColor3f(0.16f, 0.18f, 0.24f);
    shapes::cylinder(0.16f, pedestalH, 6, false);

    glColor3f(0.10f, 0.22f, 0.45f);
    boxAt(0.0f, pedestalH + cushionH * 0.5f, 0.0f, 0.90f, cushionH, 0.85f);

    // Backrest, reclined about the bottom edge it is hinged on.
    glColor3f(0.12f, 0.30f, 0.58f);
    glPushMatrix();
    glTranslatef(0.0f, pedestalH + cushionH * 0.5f + backH * 0.5f, -0.40f);
    rotateAboutPoint(-18.0f, 1.0f, 0.0f, 0.0f, 0.0f, -backH * 0.5f, 0.0f);
    shapes::box(backW, backH, backT);
    glPopMatrix();
}

// A ball covered with small glowing-blue lenses (projector).
void drawLensBall(float radius) {
    glColor3f(0.30f, 0.34f, 0.42f);
    shapes::sphere(radius, 8, 6);

    const float polarDeg[] = {40.0f, 90.0f, 140.0f};
    const int   lensesPerRing = 6;

    glColor3f(0.35f, 0.80f, 1.0f);
    for (float polar : polarDeg) {
        for (int k = 0; k < lensesPerRing; ++k) {
            glPushMatrix();
            glRotatef(k * (360.0f / lensesPerRing), 0.0f, 1.0f, 0.0f);
            glRotatef(polar, 0.0f, 0.0f, 1.0f);
            glTranslatef(0.0f, radius - 0.03f, 0.0f);
            shapes::cylinder(0.05f, 0.10f, 4);
            glPopMatrix();
        }
    }
}

// Star projector: base, column and a tilted arm with a lens ball at each end.
void drawProjector() {
    const float columnH = 1.45f;
    const float armHalf = 0.80f;

    glColor3f(0.20f, 0.23f, 0.29f);
    shapes::cylinder(0.85f, 0.25f, 24);

    glColor3f(0.38f, 0.42f, 0.49f);
    shapes::cylinder(0.30f, columnH, 16);

    glPushMatrix();
    glTranslatef(0.0f, columnH, 0.0f);
    glRotatef(22.0f, 0.0f, 0.0f, 1.0f);       // tilt about z

    glColor3f(0.55f, 0.59f, 0.66f);
    glPushMatrix();
    glTranslatef(0.0f, -armHalf, 0.0f);
    shapes::cylinder(0.09f, 2.0f * armHalf, 10);
    glPopMatrix();

    for (int end = -1; end <= 1; end += 2) {
        glPushMatrix();
        glTranslatef(0.0f, end * armHalf, 0.0f);
        drawLensBall(0.42f);
        glPopMatrix();
    }
    glPopMatrix();
}

// Stars spread evenly over the inner dome. Origin: dome base centre.
// Unlit points, drawn in two passes: dim small stars, then bright big ones.
void drawStars() {
    const float starRadius = kInnerDomeRadius - 0.15f;

    glDisable(GL_LIGHTING);
    for (int pass = 0; pass < 2; ++pass) {
        const bool bright = (pass == 1);
        glPointSize(bright ? 4.0f : 2.0f);
        if (bright) glColor3f(1.0f, 0.95f, 0.80f);
        else        glColor3f(0.75f, 0.85f, 1.0f);

        glBegin(GL_POINTS);
        for (int i = 0; i < kStarCount; ++i) {
            if ((i % 9 == 0) != bright) continue;
            const float h = (i + 0.5f) / kStarCount;
            const float ringR = std::sqrt(1.0f - h * h);
            const float a = i * kGoldenAngle;
            glVertex3f(starRadius * ringR * std::cos(a),
                       starRadius * h,
                       starRadius * ringR * std::sin(a));
        }
        glEnd();
    }
    glPointSize(1.0f);
    glEnable(GL_LIGHTING);
}

// Glowing dots on both sides of the aisle. Origin: interior floor.
void drawAisleLights() {
    glDisable(GL_LIGHTING);
    glColor3f(0.25f, 0.85f, 1.0f);
    for (int i = 0; i < kAisleLightCount; ++i) {
        for (int side = -1; side <= 1; side += 2) {
            glPushMatrix();
            glTranslatef(side * 1.2f, 0.07f, 1.5f + i * 1.0f);
            shapes::sphere(0.07f, 4, 2);
            glPopMatrix();
        }
    }
    glEnable(GL_LIGHTING);
}

// Warm unlit LED strip.
void drawLedStrip(float x, float y, float z, float length) {
    glDisable(GL_LIGHTING);
    glColor3f(1.0f, 0.76f, 0.38f);
    boxAt(x, y, z, length, 0.06f, 0.06f);
    glEnable(GL_LIGHTING);
}

// One orbital ring and its electron (atom sculpture).
void drawOrbit(float azimuth, float electronAngle) {
    glPushMatrix();
    glRotatef(azimuth, 0.0f, 1.0f, 0.0f);     // spin the orbital plane
    glRotatef(35.264f, 1.0f, 0.0f, 0.0f);     // tilt it

    glColor3f(0.78f, 0.81f, 0.85f);
    shapes::torus(kOrbitRadius, 0.07f, 28, 4);

    glPushMatrix();
    glRotatef(electronAngle, 0.0f, 1.0f, 0.0f);
    glTranslatef(kOrbitRadius, 0.0f, 0.0f);
    glColor3f(0.58f, 0.62f, 0.68f);
    shapes::sphere(0.32f, 10, 6);
    glPopMatrix();

    glPopMatrix();
}

// Cafe table: origin on the ground.
void drawCafeTable() {
    glColor3f(0.28f, 0.30f, 0.34f);
    shapes::cylinder(0.13f, 0.88f, 8, false);       // pedestal
    shapes::cylinder(0.65f, 0.12f, 12);       // base

    glColor3f(0.83f, 0.80f, 0.73f);
    glPushMatrix();
    glTranslatef(0.0f, 0.88f, 0.0f);
    shapes::cylinder(0.85f, 0.12f, 16);       // top
    glPopMatrix();
}

// Cafe chair: origin on the ground, front faces +z.
void drawCafeChair() {
    glColor3f(0.27f, 0.30f, 0.35f);
    for (int x = -1; x <= 1; x += 2) {
        for (int z = -1; z <= 1; z += 2) {
            glPushMatrix();
            glTranslatef(x * 0.27f, 0.0f, z * 0.27f);
            shapes::cylinder(0.035f, 0.72f, 4, false);
            glPopMatrix();
        }
    }

    glColor3f(0.12f, 0.22f, 0.34f);
    boxAt(0.0f, 0.76f, 0.0f, 0.72f, 0.13f, 0.72f);         // seat

    glColor3f(0.75f, 0.72f, 0.66f);
    boxAt(0.0f, 1.20f, -0.32f, 0.72f, 0.78f, 0.12f);       // back
}

// ===========================================================================
// Science museum: reusable geometry (always drawn in its own local frame)
// ===========================================================================

// HAND-MADE SHAPE 3: hexagonal crystal, 18 faces (6 side quads, 6 point
// triangles, 6 base triangles). Base centre at the origin, radius 0.5, side
// height 0.7, point at y = 1.0. Scale it to get tall or squat crystals.
void drawCrystal() {
    const float radius = 0.5f;
    const float sideH  = 0.7f;
    const float tipH   = 1.0f;

    float px[7];
    float pz[7];
    for (int k = 0; k <= 6; ++k) {
        const float a = k * 60.0f * kDegToRad;
        px[k] = radius * std::cos(a);
        pz[k] = radius * std::sin(a);
    }

    glBegin(GL_QUADS);
    for (int k = 0; k < 6; ++k) {
        const float mid = (k + 0.5f) * 60.0f * kDegToRad;
        glNormal3f(std::cos(mid), 0.0f, std::sin(mid));
        glVertex3f(px[k],     0.0f,  pz[k]);
        glVertex3f(px[k],     sideH, pz[k]);
        glVertex3f(px[k + 1], sideH, pz[k + 1]);
        glVertex3f(px[k + 1], 0.0f,  pz[k + 1]);
    }
    glEnd();

    glBegin(GL_TRIANGLES);
    for (int k = 0; k < 6; ++k) {                       // pointed top
        const float mid = (k + 0.5f) * 60.0f * kDegToRad;
        glNormal3f(0.57f * std::cos(mid), 0.82f, 0.57f * std::sin(mid));
        glVertex3f(px[k],     sideH, pz[k]);
        glVertex3f(0.0f,      tipH,  0.0f);
        glVertex3f(px[k + 1], sideH, pz[k + 1]);
    }
    glNormal3f(0.0f, -1.0f, 0.0f);                      // flat base
    for (int k = 0; k < 6; ++k) {
        glVertex3f(0.0f,      0.0f, 0.0f);
        glVertex3f(px[k],     0.0f, pz[k]);
        glVertex3f(px[k + 1], 0.0f, pz[k + 1]);
    }
    glEnd();
}

// HAND-MADE SHAPE 4: fan-shaped stair tread (6 faces). Top face at y = 0,
// the slab hangs below it. Spans angle 0..spanDeg around the y axis
// (x = r cos a, z = r sin a), between innerR and outerR.
void drawTread(float innerR, float outerR, float spanDeg, float thickness) {
    const float a1 = spanDeg * kDegToRad;
    const float c1 = std::cos(a1);
    const float s1 = std::sin(a1);
    const float mid = 0.5f * a1;
    const float top = 0.0f;
    const float bot = -thickness;

    glBegin(GL_QUADS);
    // Top (faces up).
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(innerR, top, 0.0f);
    glVertex3f(innerR * c1, top, innerR * s1);
    glVertex3f(outerR * c1, top, outerR * s1);
    glVertex3f(outerR, top, 0.0f);
    // Bottom (faces down).
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(innerR, bot, 0.0f);
    glVertex3f(outerR, bot, 0.0f);
    glVertex3f(outerR * c1, bot, outerR * s1);
    glVertex3f(innerR * c1, bot, innerR * s1);
    // Outer rim.
    glNormal3f(std::cos(mid), 0.0f, std::sin(mid));
    glVertex3f(outerR, bot, 0.0f);
    glVertex3f(outerR, top, 0.0f);
    glVertex3f(outerR * c1, top, outerR * s1);
    glVertex3f(outerR * c1, bot, outerR * s1);
    // Inner rim.
    glNormal3f(-std::cos(mid), 0.0f, -std::sin(mid));
    glVertex3f(innerR, bot, 0.0f);
    glVertex3f(innerR * c1, bot, innerR * s1);
    glVertex3f(innerR * c1, top, innerR * s1);
    glVertex3f(innerR, top, 0.0f);
    // Start side.
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(innerR, bot, 0.0f);
    glVertex3f(innerR, top, 0.0f);
    glVertex3f(outerR, top, 0.0f);
    glVertex3f(outerR, bot, 0.0f);
    // End side.
    glNormal3f(-s1, 0.0f, c1);
    glVertex3f(innerR * c1, bot, innerR * s1);
    glVertex3f(outerR * c1, bot, outerR * s1);
    glVertex3f(outerR * c1, top, outerR * s1);
    glVertex3f(innerR * c1, top, innerR * s1);
    glEnd();
}

// Window with a pale frame and blue glass. Origin at its centre, faces +z.
void drawWindow(float w, float h) {
    glColor3f(0.86f, 0.88f, 0.92f);
    boxAt(0.0f, 0.0f, 0.0f, w + 0.2f, h + 0.2f, 0.12f);
    glColor3f(0.16f, 0.36f, 0.56f);
    boxAt(0.0f, 0.0f, 0.04f, w, h, 0.10f);
}

// A display case's position on the floor and the way it faces.
struct CaseSlot {
    float x, z, yawDeg;
};

// Every wall of the ground floor gets a row of cases facing into the room.
std::vector<CaseSlot> museumCaseSlots() {
    std::vector<CaseSlot> slots;
    const float backZ  = -kMuseumInnerZ + kCaseD * 0.5f + 0.02f;
    const float frontZ =  kMuseumInnerZ - kCaseD * 0.5f - 0.02f;
    const float leftX  = -kMuseumInnerX + kCaseD * 0.5f + 0.02f;

    for (int i = 0; i < kBackCases; ++i) {
        slots.push_back({(i - (kBackCases - 1) * 0.5f) * 2.8f, backZ, 0.0f});
    }
    for (int i = 0; i < kSideCases; ++i) {
        const float z = (i - (kSideCases - 1) * 0.5f) * 3.4f;
        slots.push_back({ leftX, z,  90.0f});
        slots.push_back({-leftX, z, -90.0f});
    }
    for (int i = 0; i < kFrontCases; ++i) {
        const float x = 5.7f + i * 3.2f;      // clear of the doorway
        slots.push_back({-x, frontZ, 180.0f});
        slots.push_back({ x, frontZ, 180.0f});
    }
    return slots;
}

// Solid parts of a case: cabinet, back panel, crystals, a rock and glowing
// lights. Origin: floor centre of the footprint, front faces +z. The
// crystals and the rock depend on the case index.
void drawCaseSolid(int index) {
    const Rgb& gem  = kCrystalColors[index % kCrystalColorCount];
    const Rgb& rock = kRockColors[(index * 5 + 2) % kRockColorCount];
    const float lipTop = kCaseBaseH + 0.04f;
    const float shelfY = lipTop + 0.16f;            // top of the velvet riser
    const float capY   = kCaseBaseH + kCaseGlassH + 0.04f;

    glColor3f(0.20f, 0.17f, 0.15f);                 // cabinet
    boxAt(0.0f, kCaseBaseH * 0.5f, 0.0f, kCaseW, kCaseBaseH, kCaseD);
    glColor3f(0.78f, 0.80f, 0.84f);                 // metal lip and cap
    boxAt(0.0f, kCaseBaseH + 0.02f, 0.0f, kCaseW + 0.06f, 0.04f, kCaseD + 0.06f);
    boxAt(0.0f, capY, 0.0f, kCaseW + 0.06f, 0.08f, kCaseD + 0.06f);
    glColor3f(0.06f, 0.07f, 0.14f);                 // dark back panel
    boxAt(0.0f, lipTop + kCaseGlassH * 0.5f, -kCaseD * 0.5f + 0.03f,
          kCaseW, kCaseGlassH, 0.06f);
    glColor3f(0.12f, 0.10f, 0.20f);                 // velvet riser
    boxAt(0.0f, lipTop + 0.08f, 0.0f, 1.9f, 0.16f, 0.7f);

    // Two crystals of different height, width and lean.
    glColor3f(gem.r, gem.g, gem.b);
    for (int k = 0; k < 2; ++k) {
        const float h = 0.55f + 0.12f * ((index + k * 2) % 4);
        const float w = 0.20f + 0.03f * ((index + k) % 3);
        const float lean = (k == 0 ? -8.0f : 10.0f) + (index % 3) * 3.0f;
        glPushMatrix();
        glTranslatef(-0.65f + k * 0.40f, shelfY, 0.0f);
        glRotatef(lean, 0.0f, 0.0f, 1.0f);
        glScalef(w, h, w);
        drawCrystal();
        glPopMatrix();
    }

    // A rough rock: flattened sphere, turned differently in each case.
    glColor3f(rock.r, rock.g, rock.b);
    glPushMatrix();
    glTranslatef(0.50f, shelfY + 0.18f, 0.05f);
    glRotatef(index * 37.0f, 0.0f, 1.0f, 0.0f);
    glScalef(0.36f + 0.04f * (index % 3), 0.24f, 0.30f);
    shapes::sphere(1.0f, 5, 3);
    glPopMatrix();

    // Glowing light bar, tinted by the crystal it lights.
    glDisable(GL_LIGHTING);
    glColor3f(0.5f * gem.r + 0.5f, 0.5f * gem.g + 0.5f, 0.5f * gem.b + 0.5f);
    boxAt(0.0f, lipTop + kCaseGlassH - 0.08f, 0.10f, 1.9f, 0.04f, 0.04f);
    glEnable(GL_LIGHTING);
}

// The glass front of a case (drawn in a separate, blended pass).
void drawCaseGlass() {
    glColor4f(0.70f, 0.90f, 1.0f, 0.18f);
    // Kept 5-10 mm clear of the lip, the cap and the back panel (no z-fighting).
    boxAt(0.0f, kCaseBaseH + 0.04f + (kCaseGlassH - 0.04f) * 0.5f, 0.025f,
          kCaseW - 0.1f, kCaseGlassH - 0.05f, kCaseD - 0.09f);
}

// Round information table with a glowing rim, four tilted screens and a
// sign on a pole. Origin on the floor, centre of the table.
void drawInfoTable() {
    glColor3f(0.20f, 0.24f, 0.32f);
    shapes::cylinder(0.9f, 0.95f, 24);              // drum

    glColor3f(0.88f, 0.89f, 0.92f);
    glPushMatrix();
    glTranslatef(0.0f, 0.95f, 0.0f);
    shapes::cylinder(1.7f, 0.10f, 32);              // table top
    glPopMatrix();

    glDisable(GL_LIGHTING);                         // glowing rim
    glColor3f(0.30f, 0.85f, 1.0f);
    glPushMatrix();
    glTranslatef(0.0f, 0.97f, 0.0f);
    shapes::torus(1.72f, 0.025f, 24, 3);
    glPopMatrix();
    glEnable(GL_LIGHTING);

    glColor3f(0.10f, 0.30f, 0.55f);                 // four tilted screens
    for (int k = 0; k < 4; ++k) {
        glPushMatrix();
        glRotatef(k * 90.0f + 45.0f, 0.0f, 1.0f, 0.0f);
        glTranslatef(0.0f, 1.17f, 1.1f);
        glRotatef(35.0f, 1.0f, 0.0f, 0.0f);
        shapes::box(0.6f, 0.04f, 0.4f);
        glPopMatrix();
    }

    glColor3f(0.60f, 0.63f, 0.70f);                 // pole
    glPushMatrix();
    glTranslatef(0.0f, 1.05f, 0.0f);
    shapes::cylinder(0.05f, 1.5f, 8);
    glPopMatrix();

    glColor3f(0.10f, 0.30f, 0.55f);                 // "i" sign, both sides
    boxAt(0.0f, 2.85f, 0.0f, 0.7f, 0.7f, 0.06f);
    glColor3f(1.0f, 1.0f, 1.0f);
    for (int side = -1; side <= 1; side += 2) {
        boxAt(0.0f, 2.78f, side * 0.045f, 0.09f, 0.26f, 0.02f);
        glPushMatrix();
        glTranslatef(0.0f, 3.02f, side * 0.045f);
        shapes::sphere(0.05f, 6, 4);
        glPopMatrix();
    }
}

// Dotted orbit in the xz-plane (unlit line loop).
void drawOrbitLine(float radius) {
    glDisable(GL_LIGHTING);
    glColor3f(0.45f, 0.58f, 0.90f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < kOrbitLineSegments; ++i) {
        const float a = 2.0f * kPi * i / kOrbitLineSegments;
        glVertex3f(radius * std::cos(a), 0.0f, radius * std::sin(a));
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

// Sun and eight planets hanging from the ceiling slab on thin wires.
// Origin: the building centre at floor level.
void drawSolarSystem() {
    glPushMatrix();
    glTranslatef(0.0f, kSolarY, 0.0f);

    glDisable(GL_LIGHTING);                         // the sun glows
    glColor3f(1.0f, 0.82f, 0.25f);
    shapes::sphere(kSunRadius, 14, 10);
    glEnable(GL_LIGHTING);

    glColor3f(0.35f, 0.37f, 0.42f);                 // sun wire
    glPushMatrix();
    glTranslatef(0.0f, kSunRadius, 0.0f);
    shapes::cylinder(0.02f, kMuseumCeil1 - kSolarY - kSunRadius, 6);
    glPopMatrix();

    int i = 0;
    for (const PlanetSpec& p : kPlanets) {
        const float layerY = (i - 3.5f) * 0.05f;    // orbits hang a hair apart
        glPushMatrix();
        glTranslatef(0.0f, layerY, 0.0f);
        drawOrbitLine(p.orbit);

        const float a = p.phaseDeg * kDegToRad;
        glTranslatef(p.orbit * std::cos(a), 0.0f, p.orbit * std::sin(a));
        glColor3f(p.color.r, p.color.g, p.color.b);
        shapes::sphere(p.radius, 8, 5);

        if (p.ring) {                               // tilted flat ring
            glPushMatrix();
            glRotatef(20.0f, 1.0f, 0.0f, 0.0f);
            glColor3f(0.85f, 0.78f, 0.60f);
            glTranslatef(0.0f, -0.01f, 0.0f);
            shapes::cylinder(p.radius * 2.0f, 0.02f, 24);
            glPopMatrix();
        }

        glColor3f(0.35f, 0.37f, 0.42f);             // wire up to the ceiling
        glPushMatrix();
        glTranslatef(0.0f, p.radius, 0.0f);
        shapes::cylinder(0.015f, kMuseumCeil1 - (kSolarY + layerY) - p.radius, 4, false);
        glPopMatrix();

        glPopMatrix();
        ++i;
    }
    glPopMatrix();
}

// Spine height and slope of the T. rex (hips at z = -0.5).
float rexSpineY(float z) {
    if (z < -0.5f) {
        const float d = -0.5f - z;
        return 2.3f - 0.09f * d * d;                // tail sinks
    }
    const float d = z + 0.5f;
    return 2.3f + 0.12f * d * d;                    // neck rises
}
float rexSpineSlope(float z) {
    return (z < -0.5f) ? 0.18f * (-0.5f - z) : 0.24f * (z + 0.5f);
}

// T. rex skeleton on a plinth. Origin on the floor, head towards +z.
void drawTRex() {
    glColor3f(0.24f, 0.22f, 0.20f);
    boxAt(0.0f, 0.15f, 0.0f, 2.0f * kRexPlinthHalfX, 0.3f, 2.0f * kRexPlinthHalfZ);

    glColor3f(0.90f, 0.87f, 0.76f);                 // bone

    // Spine: one vertebra shape, many placements along the curve.
    for (int i = 0; i < kRexVertebrae; ++i) {
        const float z = -4.0f + i * (6.6f / (kRexVertebrae - 1));
        const float w = (z < -0.5f) ? 0.34f - 0.24f * ((-0.5f - z) / 3.5f)
                                    : 0.34f - 0.14f * ((z + 0.5f) / 3.1f);
        glPushMatrix();
        glTranslatef(0.0f, rexSpineY(z), z);
        glRotatef(-std::atan(rexSpineSlope(z)) / kDegToRad, 1.0f, 0.0f, 0.0f);
        shapes::box(w, w, 0.32f);
        glPopMatrix();
    }

    // Rib cage: a bent rib on each side of seven vertebrae.
    for (int i = 0; i < kRexRibPairs; ++i) {
        const float z = -0.1f + i * 0.28f;
        const float len = 1.5f - 0.16f * std::fabs(i - 3.0f);
        for (int side = -1; side <= 1; side += 2) {
            glPushMatrix();
            glTranslatef(side * 0.12f, rexSpineY(z) - 0.05f, z);
            glRotatef(side * 30.0f, 0.0f, 0.0f, 1.0f);
            glTranslatef(0.0f, -len * 0.5f, 0.0f);
            shapes::box(0.06f, len, 0.07f);
            glTranslatef(0.0f, -len * 0.5f, 0.0f);   // lower, bent-in part
            glRotatef(side * -35.0f, 0.0f, 0.0f, 1.0f);
            glTranslatef(0.0f, -len * 0.3f, 0.0f);
            shapes::box(0.05f, len * 0.6f, 0.06f);
            glPopMatrix();
        }
    }

    // Hind legs: thigh, shin and foot, each in the frame of the one above.
    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(side * 0.62f, 2.3f, -0.5f);
        shapes::sphere(0.2f, 6, 4);                  // hip
        glRotatef(-25.0f, 1.0f, 0.0f, 0.0f);
        glTranslatef(0.0f, -0.55f, 0.0f);
        shapes::box(0.26f, 1.1f, 0.30f);             // thigh
        glTranslatef(0.0f, -0.55f, 0.0f);
        shapes::sphere(0.16f, 6, 4);                 // knee
        glRotatef(55.0f, 1.0f, 0.0f, 0.0f);
        glTranslatef(0.0f, -0.575f, 0.0f);
        shapes::box(0.18f, 1.15f, 0.20f);            // shin
        glTranslatef(0.0f, -0.575f, 0.0f);
        glRotatef(-30.0f, 1.0f, 0.0f, 0.0f);         // foot lies flat again
        boxAt(0.0f, 0.05f, 0.3f, 0.30f, 0.10f, 0.80f);
        glPopMatrix();
    }

    // Tiny arms.
    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(side * 0.30f, rexSpineY(1.5f) - 0.25f, 1.5f);
        glRotatef(-40.0f, 1.0f, 0.0f, 0.0f);
        glTranslatef(0.0f, -0.25f, 0.0f);
        shapes::box(0.07f, 0.5f, 0.07f);
        glPopMatrix();
    }

    // Skull: cranium, tapered snout (the wedge), lower jaw and teeth.
    glPushMatrix();
    glTranslatef(0.0f, 3.5f, 3.0f);
    glRotatef(12.0f, 1.0f, 0.0f, 0.0f);              // head nods down
    boxAt(0.0f, 0.1f, 0.0f, 0.55f, 0.6f, 0.9f);
    glPushMatrix();
    glTranslatef(0.0f, -0.28f, 0.45f);
    glScalef(0.45f, 0.5f, 0.95f);
    drawWedge();
    glPopMatrix();
    boxAt(0.0f, -0.38f, 0.4f, 0.32f, 0.12f, 1.0f);   // lower jaw
    glColor3f(0.98f, 0.97f, 0.92f);
    for (int j = 0; j < 5; ++j) {
        for (int side = -1; side <= 1; side += 2) {
            boxAt(side * 0.17f, -0.34f, 0.10f + j * 0.17f, 0.04f, 0.14f, 0.04f);
        }
    }
    glColor3f(0.08f, 0.07f, 0.06f);                   // eye sockets
    for (int side = -1; side <= 1; side += 2) {
        boxAt(side * 0.28f, 0.15f, 0.15f, 0.04f, 0.10f, 0.10f);
    }
    glPopMatrix();
}

// Giant ammonite standing on a plinth: a log spiral of box segments whose
// size doubles every turn. Origin on the floor; the shell faces +z.
void drawAmmonite() {
    glColor3f(0.24f, 0.22f, 0.20f);
    boxAt(0.0f, 0.25f, 0.0f, 2.0f * kAmmonitePlinthHalfX, 0.5f,
          2.0f * kAmmonitePlinthHalfZ);
    glColor3f(0.35f, 0.36f, 0.40f);                  // support rod behind the shell
    glPushMatrix();
    glTranslatef(0.0f, 0.5f, -0.35f);
    shapes::cylinder(0.07f, kAmmoniteCentreY - 0.5f, 8);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, kAmmoniteCentreY, 0.0f);
    for (int i = 0; i < kAmmoniteSegments; ++i) {
        const float theta = i * kAmmoniteStepDeg;
        const float r = kAmmoniteR0 * std::pow(2.0f, theta / 360.0f);
        const float tube = 0.52f * r + 0.05f;        // whorl grows with radius
        const float arc  = r * kAmmoniteStepDeg * kDegToRad * 1.25f;

        if (i % 2 == 0) glColor3f(0.78f, 0.62f, 0.38f);
        else            glColor3f(0.55f, 0.40f, 0.24f);

        glPushMatrix();
        glRotatef(theta, 0.0f, 0.0f, 1.0f);          // step round the spiral
        glTranslatef(r, 0.0f, 0.0f);
        glScalef(tube, arc, tube * 1.1f + (i % 2) * 0.012f); // radial, tangent, depth
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
    glPopMatrix();
}

// Trilobite: head shield, eleven thorax segments (axis + two pleura each),
// tail shield. Origin on the floor, head towards +z.
void drawTrilobite() {
    glColor3f(0.24f, 0.22f, 0.20f);
    boxAt(0.0f, 0.2f, 0.0f, 2.0f * kTrilobitePlinthHalfX, 0.4f,
          2.0f * kTrilobitePlinthHalfZ);
    const float base = 0.4f;

    glColor3f(0.45f, 0.40f, 0.34f);                  // head shield
    glPushMatrix();
    glTranslatef(0.0f, base + 0.1f, 1.3f);
    glScalef(1.15f, 0.38f, 0.9f);
    shapes::sphere(1.0f, 10, 6);
    glPopMatrix();

    glColor3f(0.52f, 0.46f, 0.38f);                  // central ridge
    glPushMatrix();
    glTranslatef(0.0f, base + 0.33f, 1.3f);
    glScalef(0.35f, 0.2f, 0.6f);
    shapes::sphere(1.0f, 8, 5);
    glPopMatrix();

    glColor3f(0.20f, 0.18f, 0.15f);                  // eyes
    for (int side = -1; side <= 1; side += 2) {
        glPushMatrix();
        glTranslatef(side * 0.45f, base + 0.35f, 1.45f);
        shapes::sphere(0.12f, 6, 4);
        glPopMatrix();
    }

    for (int i = 0; i < kTrilobiteSegments; ++i) {
        const float z = 0.7f - i * 0.17f;
        const float taper = 1.0f - 0.45f * i / (kTrilobiteSegments - 1);
        glColor3f(0.52f, 0.46f, 0.38f);
        boxAt(0.0f, base + 0.15f, z, 0.5f * taper, 0.3f, 0.16f);   // axis

        glColor3f(0.40f, 0.36f, 0.31f);
        const float len = 0.6f * taper;
        for (int side = -1; side <= 1; side += 2) {                // pleura
            glPushMatrix();
            glTranslatef(side * 0.25f * taper, base + 0.28f, z);
            glRotatef(-side * 25.0f, 0.0f, 0.0f, 1.0f);
            glTranslatef(side * len * 0.5f, 0.0f, 0.0f);
            shapes::box(len, 0.08f, 0.15f);
            glPopMatrix();
        }
    }

    glColor3f(0.45f, 0.40f, 0.34f);                  // tail shield
    glPushMatrix();
    glTranslatef(0.0f, base + 0.1f, -1.4f);
    glScalef(0.65f, 0.3f, 0.55f);
    shapes::sphere(1.0f, 8, 5);
    glPopMatrix();
}

// Slanted information plaque on a stem. Origin on the floor; reads from +z.
void drawPlaque() {
    glColor3f(0.40f, 0.42f, 0.48f);
    shapes::cylinder(0.04f, 0.9f, 6);
    glColor3f(0.92f, 0.90f, 0.82f);
    glPushMatrix();
    glTranslatef(0.0f, 0.95f, 0.0f);
    glRotatef(55.0f, 1.0f, 0.0f, 0.0f);              // tilt the board towards the reader
    shapes::box(0.7f, 0.04f, 0.45f);
    glPopMatrix();
}

// Helical staircase round a centre column. Origin: floor of the stair centre
// (y = 0). Each step is placed by T(rise) * Ry(angle) in the column's frame.
void drawSpiralStair() {
    glColor3f(0.55f, 0.58f, 0.64f);                  // centre column
    glPushMatrix();
    glTranslatef(0.0f, kMuseumBase, 0.0f);
    shapes::cylinder(kStairInnerR, kMuseumFloor2 + kRailH - kMuseumBase, 12);
    glPopMatrix();

    const float chord = (kStairOuterR - 0.08f) * kStairStepDeg * kDegToRad;
    const float slopeDeg = std::atan2(kStairRise, chord) / kDegToRad;
    const float midDeg = 0.5f * kStairTreadDeg;
    const float midRad = midDeg * kDegToRad;
    const float railR = kStairOuterR - 0.08f;

    for (int i = 0; i < kStairSteps; ++i) {
        const float theta = kStairStartDeg + i * kStairStepDeg;
        const float topY = kMuseumBase + (i + 1) * kStairRise;

        glPushMatrix();
        glTranslatef(0.0f, topY, 0.0f);
        glRotatef(-theta, 0.0f, 1.0f, 0.0f);

        if (i % 2 == 0) glColor3f(0.70f, 0.58f, 0.42f);
        else            glColor3f(0.62f, 0.50f, 0.36f);
        drawTread(kStairInnerR, kStairOuterR, kStairTreadDeg, kStairTreadT);

        const float bx = railR * std::cos(midRad);
        const float bz = railR * std::sin(midRad);
        glColor3f(0.20f, 0.22f, 0.26f);
        glPushMatrix();                              // baluster
        glTranslatef(bx, 0.0f, bz);
        shapes::cylinder(0.025f, kStairRailH, 4, false);
        glPopMatrix();

        glPushMatrix();                              // handrail piece
        glTranslatef(bx, kStairRailH, bz);
        glRotatef(-midDeg, 0.0f, 1.0f, 0.0f);        // along the tangent
        glRotatef(-slopeDeg, 1.0f, 0.0f, 0.0f);      // and up the slope
        shapes::box(0.07f, 0.07f, chord * 1.06f);
        glPopMatrix();

        glPopMatrix();
    }
}

// ===========================================================================
// Botanical museum: plants (origin at the foot of the plant)
// ===========================================================================

// HAND-MADE SHAPE 5: a long pointed leaf, 8 triangles. It starts at the origin,
// grows towards +x, rises and then droops. Visible from both sides.
void drawLeaf(float length, float width) {
    const float xs[5] = {0.0f, 0.25f, 0.50f, 0.75f, 1.0f};
    const float ys[5] = {0.0f, 0.16f, 0.20f, 0.12f, -0.08f};
    const float ws[5] = {0.05f, 0.45f, 0.50f, 0.36f, 0.02f};
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_TRIANGLE_STRIP);
    for (int i = 0; i < 5; ++i) {
        glVertex3f(xs[i] * length, ys[i] * length, -ws[i] * width);
        glVertex3f(xs[i] * length, ys[i] * length,  ws[i] * width);
    }
    glEnd();
}

// `count` leaves spread evenly round the y axis, each lifted by liftDeg.
void drawLeafCrown(int count, float length, float width, float liftDeg) {
    for (int i = 0; i < count; ++i) {
        glPushMatrix();
        glRotatef(i * 360.0f / count, 0.0f, 1.0f, 0.0f);
        glRotatef(liftDeg + (i % 2) * 14.0f, 0.0f, 0.0f, 1.0f);
        drawLeaf(length, width);
        glPopMatrix();
    }
}

// Saguaro: trunk with two elbow arms.
void drawSaguaro() {
    glColor3f(0.24f, 0.50f, 0.28f);
    shapes::cylinder(0.22f, 2.2f, 8, false);
    glPushMatrix();
    glTranslatef(0.0f, 2.2f, 0.0f);
    shapes::sphere(0.22f, 8, 4);
    glPopMatrix();
    for (int side = -1; side <= 1; side += 2) {
        const float y = (side < 0) ? 0.9f : 1.3f;
        boxAt(side * 0.34f, y, 0.0f, 0.42f, 0.22f, 0.22f);
        glPushMatrix();
        glTranslatef(side * 0.52f, y - 0.1f, 0.0f);
        shapes::cylinder(0.13f, 0.8f, 6);
        glPopMatrix();
    }
}

// Barrel cactus with a flower on top.
void drawBarrelCactus() {
    glColor3f(0.36f, 0.56f, 0.24f);
    glPushMatrix();
    glTranslatef(0.0f, 0.3f, 0.0f);
    glScalef(1.0f, 0.9f, 1.0f);
    shapes::sphere(0.36f, 10, 5);
    glPopMatrix();
    glColor3f(0.95f, 0.45f, 0.35f);
    glPushMatrix();
    glTranslatef(0.0f, 0.6f, 0.0f);
    shapes::cone(0.14f, 0.16f, 6);
    glPopMatrix();
}

void drawBananaTree() {
    glColor3f(0.45f, 0.52f, 0.22f);
    shapes::cylinder(0.14f, 1.9f, 7, false);
    glPushMatrix();
    glTranslatef(0.0f, 1.8f, 0.0f);
    glColor3f(0.22f, 0.62f, 0.22f);
    drawLeafCrown(7, 1.7f, 0.65f, 25.0f);
    glColor3f(0.95f, 0.82f, 0.20f);                  // bunch of bananas
    for (int i = 0; i < 5; ++i) {
        glPushMatrix();
        glRotatef(i * 72.0f, 0.0f, 1.0f, 0.0f);
        glTranslatef(0.2f, -0.35f, 0.0f);
        glRotatef(25.0f, 0.0f, 0.0f, 1.0f);
        shapes::box(0.08f, 0.34f, 0.08f);
        glPopMatrix();
    }
    glPopMatrix();
}

// Coconut palm: a trunk of short pieces, each leaning in the frame of the one
// below, so it curves; fronds and coconuts at the top.
void drawCoconutPalm() {
    glPushMatrix();
    for (int i = 0; i < 6; ++i) {
        glColor3f(0.52f - 0.06f * (i % 2), 0.38f, 0.22f);
        shapes::cylinder(0.17f - 0.012f * i, 0.62f, 7, false);
        glTranslatef(0.0f, 0.60f, 0.0f);
        glRotatef(3.0f, 0.0f, 0.0f, 1.0f);
    }
    glColor3f(0.16f, 0.52f, 0.20f);
    drawLeafCrown(9, 1.8f, 0.42f, 18.0f);
    glColor3f(0.36f, 0.24f, 0.12f);
    for (int i = 0; i < 3; ++i) {
        glPushMatrix();
        glRotatef(i * 120.0f, 0.0f, 1.0f, 0.0f);
        glTranslatef(0.18f, -0.14f, 0.0f);
        shapes::sphere(0.15f, 5, 3);
        glPopMatrix();
    }
    glPopMatrix();
}

void drawFlower(const Rgb& petal) {
    glColor3f(0.20f, 0.50f, 0.20f);
    shapes::cylinder(0.02f, 0.55f, 4, false);
    glPushMatrix();
    glTranslatef(0.0f, 0.15f, 0.0f);
    drawLeafCrown(2, 0.24f, 0.14f, 25.0f);
    glTranslatef(0.0f, 0.40f, 0.0f);
    glColor3f(petal.r, petal.g, petal.b);
    drawLeafCrown(6, 0.22f, 0.15f, 12.0f);
    glColor3f(0.98f, 0.82f, 0.15f);
    shapes::cone(0.07f, 0.07f, 5, false);
    glPopMatrix();
}

// Venus flytrap: stalks, each ending in two open jaws with teeth.
void drawFlytrap() {
    for (int i = 0; i < 4; ++i) {
        glPushMatrix();
        glRotatef(i * 90.0f + 20.0f, 0.0f, 1.0f, 0.0f);
        glRotatef(-32.0f, 0.0f, 0.0f, 1.0f);         // stalk leans outwards (+x)
        glColor3f(0.30f, 0.58f, 0.18f);
        shapes::cylinder(0.03f, 0.55f, 4, false);
        glTranslatef(0.0f, 0.55f, 0.0f);
        for (int side = -1; side <= 1; side += 2) {  // jaws hinged at the base
            glPushMatrix();
            glRotatef(side * 38.0f, 0.0f, 0.0f, 1.0f);
            glColor3f(0.78f, 0.14f, 0.22f);
            boxAt(0.0f, 0.15f, 0.0f, 0.06f, 0.30f, 0.34f);
            glColor3f(0.85f, 0.95f, 0.60f);                  // tooth row, one bar
            boxAt(0.0f, 0.34f, 0.0f, 0.025f, 0.12f, 0.22f);
            glPopMatrix();
        }
        glPopMatrix();
    }
}

// Pitcher plant: tall tubes with a red rim and a lid.
void drawPitcherPlant() {
    for (int i = 0; i < 3; ++i) {
        const float h = 0.55f + 0.2f * i;
        glPushMatrix();
        glRotatef(i * 120.0f, 0.0f, 1.0f, 0.0f);
        glTranslatef(0.22f, 0.0f, 0.0f);
        glRotatef(-10.0f, 0.0f, 0.0f, 1.0f);
        glColor3f(0.45f, 0.62f, 0.20f);
        shapes::cylinder(0.11f, h, 8, false);
        glTranslatef(0.0f, h, 0.0f);
        glColor3f(0.70f, 0.12f, 0.16f);
        shapes::torus(0.12f, 0.03f, 8, 3);
        glTranslatef(0.14f, 0.14f, 0.0f);
        glRotatef(40.0f, 0.0f, 0.0f, 1.0f);          // lid
        shapes::box(0.30f, 0.04f, 0.24f);
        glPopMatrix();
    }
}

// One planter with its plants. Origin: floor centre of the bed.
// Plants stand in rows (kFamilyStyles) and are kept inside the soil, so the
// bed looks like a dense exhibit rather than a few scattered plants.
void drawBed(const BedSpec& bed) {
    glColor3f(0.58f, 0.55f, 0.50f);                  // stone kerb
    boxAt(0.0f, kBedH * 0.5f, 0.0f, bed.w, kBedH, bed.d);
    if (bed.plant == Plant::Cactus) glColor3f(0.84f, 0.72f, 0.46f);   // sand
    else                            glColor3f(0.30f, 0.21f, 0.13f);   // soil
    flatAt(0.0f, kBedH + 0.01f, 0.0f, bed.w - 0.24f, bed.d - 0.24f);

    const Rgb petals[] = {{0.92f, 0.20f, 0.30f}, {0.98f, 0.55f, 0.75f},
                          {0.62f, 0.35f, 0.90f}, {0.98f, 0.98f, 0.95f}};
    const FamilyStyle& style = kFamilyStyles[static_cast<int>(bed.plant)];
    const float usableW = bed.w - 2.0f * style.edgeX;
    const float usableD = bed.d - 2.0f * kBedEdgeZ;
    const float aisleDir = (bed.z < 0.0f) ? 1.0f : -1.0f;   // towards z = 0

    const int perRow = std::max(1, static_cast<int>(usableW / style.spacing) + 1);
    const float step = (perRow > 1) ? usableW / (perRow - 1) : 0.0f;

    int index = 0;
    for (int row = 0; row < style.rows; ++row) {
        const bool offsetRow = (row % 2 == 1) && perRow > 1;   // staggered rows
        const int inRow = offsetRow ? perRow - 1 : perRow;
        const float z = -usableD * 0.5f + (row + 0.5f) * usableD / style.rows
                        + (style.rows == 1 ? aisleDir * style.aisleShift : 0.0f);
        for (int k = 0; k < inRow; ++k, ++index) {
            const float x = -usableW * 0.5f + (k + (offsetRow ? 0.5f : 0.0f)) * step;
            glPushMatrix();
            glTranslatef(x, kBedH, z);
            // Cacti and palms keep their arms / lean along the bed; the rest turn freely.
            const bool alongBed = (bed.plant == Plant::Cactus || bed.plant == Plant::Tropical);
            glRotatef(alongBed ? 180.0f * (index % 2) + 17.0f * ((index % 3) - 1)
                               : index * 67.0f, 0.0f, 1.0f, 0.0f);
            const float scale = 0.85f + 0.1f * (index % 3);
            glScalef(scale, scale, scale);
            switch (bed.plant) {
            case Plant::Cactus:
                if (index % 2 == 0) drawSaguaro(); else drawBarrelCactus();
                break;
            case Plant::Tropical:
                if (index % 2 == 0) drawCoconutPalm(); else drawBananaTree();
                break;
            case Plant::Flower:
                drawFlower(petals[index % 4]);
                break;
            case Plant::Carnivorous:
                if (index % 2 == 0) drawFlytrap(); else drawPitcherPlant();
                break;
            }
            glPopMatrix();
        }
    }
}

// Round fountain: basin, two bowls and arcs of water.
void drawFountain() {
    glColor3f(0.78f, 0.76f, 0.72f);
    shapes::cylinder(kFountainR, 0.45f, 24, false);
    glPushMatrix();
    glTranslatef(0.0f, 0.45f, 0.0f);
    shapes::torus(kFountainR - 0.05f, 0.10f, 24, 6);          // rim
    glColor3f(0.20f, 0.55f, 0.80f);
    glTranslatef(0.0f, -0.03f, 0.0f);
    shapes::disk(kFountainR - 0.08f, 24);                      // water
    glPopMatrix();

    glColor3f(0.82f, 0.80f, 0.76f);
    shapes::cylinder(0.22f, 1.5f, 10, false);
    glPushMatrix();
    glTranslatef(0.0f, 1.2f, 0.0f);
    shapes::cylinder(0.8f, 0.15f, 16);
    glColor3f(0.30f, 0.65f, 0.88f);
    glTranslatef(0.0f, 0.16f, 0.0f);
    shapes::disk(0.74f, 16);
    glTranslatef(0.0f, 0.2f, 0.0f);
    shapes::sphere(0.14f, 8, 5);
    glPopMatrix();

    glDisable(GL_LIGHTING);                                    // water jets
    glColor3f(0.65f, 0.88f, 1.0f);
    glLineWidth(2.0f);
    for (int j = 0; j < 12; ++j) {
        const float a = j * 30.0f * kDegToRad;
        glBegin(GL_LINES);
        for (int k = 0; k < 8; ++k) {
            for (int e = 0; e < 2; ++e) {
                const float t = (k + e * 0.8f) / 8.0f;
                const float r = 0.1f + 1.6f * t;
                const float y = 1.6f + 2.2f * t - 3.3f * t * t;
                glVertex3f(r * std::cos(a), y, r * std::sin(a));
            }
        }
        glEnd();
    }
    glLineWidth(1.0f);
    glEnable(GL_LIGHTING);
}

// HAND-MADE SHAPE 6: half-cylinder vault along x, with half-disc end walls.
// Origin: middle of the eave plane.
void drawVaultGlass(float halfLength, float radius) {
    glBegin(GL_QUADS);
    for (int k = 0; k < kVaultSegments; ++k) {
        const float a0 = kPi * k / kVaultSegments;
        const float a1 = kPi * (k + 1) / kVaultSegments;
        const float mid = 0.5f * (a0 + a1);
        glNormal3f(0.0f, std::sin(mid), std::cos(mid));
        glVertex3f(-halfLength, radius * std::sin(a0), radius * std::cos(a0));
        glVertex3f( halfLength, radius * std::sin(a0), radius * std::cos(a0));
        glVertex3f( halfLength, radius * std::sin(a1), radius * std::cos(a1));
        glVertex3f(-halfLength, radius * std::sin(a1), radius * std::cos(a1));
    }
    glEnd();
    for (int side = -1; side <= 1; side += 2) {
        glNormal3f(static_cast<float>(side), 0.0f, 0.0f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex3f(side * halfLength, 0.0f, 0.0f);
        for (int k = 0; k <= kVaultSegments; ++k) {
            const float a = kPi * (side > 0 ? k : kVaultSegments - k) / kVaultSegments;
            glVertex3f(side * halfLength, radius * std::sin(a), radius * std::cos(a));
        }
        glEnd();
    }
}

// A textured rectangle centred on the origin, facing +z, at depth z.
// texture 0 = loading failed: the fallback colour is drawn instead.
void drawPictureQuad(GLuint texture, float w, float h, float z, const Rgb& fallback) {
    if (texture != 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texture);
        glColor3f(1.0f, 1.0f, 1.0f);
    } else {
        glColor3f(fallback.r, fallback.g, fallback.b);
    }
    glNormal3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-w * 0.5f, -h * 0.5f, z);
    glTexCoord2f(1.0f, 0.0f); glVertex3f( w * 0.5f, -h * 0.5f, z);
    glTexCoord2f(1.0f, 1.0f); glVertex3f( w * 0.5f,  h * 0.5f, z);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-w * 0.5f,  h * 0.5f, z);
    glEnd();
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
}

// A framed picture. Origin at its centre, faces +z.
void drawPainting(GLuint texture, float w, float h) {
    const float f = 0.14f;                           // frame width
    glColor3f(0.55f, 0.40f, 0.14f);
    for (int side = -1; side <= 1; side += 2) {
        boxAt(0.0f, side * (h + f) * 0.5f, 0.0f, w + 2.0f * f, f, 0.12f);
        boxAt(side * (w + f) * 0.5f, 0.0f, 0.0f, f, h, 0.12f);
    }
    drawPictureQuad(texture, w, h, 0.02f, {0.45f, 0.45f, 0.50f});
}

// Picture sign on two legs. Origin on the floor, centre of the sign, faces +z.
// The board hangs from its bottom edge at legH and leans back by tiltDeg
// (a rotation about x), so low labels can be read from above.
void drawImageSign(GLuint texture, float w, float h, float legH, float tiltDeg) {
    glColor3f(0.30f, 0.28f, 0.26f);
    for (int side = -1; side <= 1; side += 2) {
        boxAt(side * (w * 0.5f - 0.08f), legH * 0.5f, 0.0f, 0.05f, legH, 0.05f);
    }
    glPushMatrix();
    glTranslatef(0.0f, legH, 0.0f);
    glRotatef(-tiltDeg, 1.0f, 0.0f, 0.0f);
    glColor3f(0.22f, 0.22f, 0.25f);
    boxAt(0.0f, h * 0.5f, 0.0f, w + 0.10f, h + 0.10f, 0.06f);        // backing / frame
    glTranslatef(0.0f, h * 0.5f, 0.0f);
    drawPictureQuad(texture, w, h, 0.035f, {0.80f, 0.82f, 0.78f});   // placeholder panel
    glPopMatrix();
}

}  // namespace

// ===========================================================================
// The zone
// ===========================================================================
class MyZone : public Zone {
public:
    void init(Context& ctx) override {
        // Read the plot size once; everything below is derived from it.
        layout_ = makeLayout(ctx.plot());

        // Pictures for the cafe walls (loaded once, only allowed in init).
        TextureOptions art;
        art.repeat = false;
        for (int i = 0; i < kPaintingCount; ++i) {
            paintings_[i] = ctx.loadTexture(kPaintings[i].file, art);
        }

        // Pictures for the botanical signs (same folder, same loader). A missing
        // file gives texture 0 and the sign shows a plain placeholder panel.
        for (int i = 0; i < kSignImageCount; ++i) {
            signTextures_[i] = ctx.loadTexture(kSignImages[i], art);
        }

        benches_ = makeBenches(layout_);

        // Everything that never moves goes into a display list, built once.
        scenery_ = glGenLists(1);
        glNewList(scenery_, GL_COMPILE);
        drawScenery();
        glEndList();

        // What the visitor cannot walk through.
        addAtomCollider(ctx);
        addTreeColliders(ctx);
        addBenchColliders(ctx);
        addPlanetariumColliders(ctx);
        addCafeColliders(ctx);
        addMuseumColliders(ctx);
        addStairColliders(ctx);
        addBotanicalColliders(ctx);

        ctx.log("hello from " + ctx.teamId() + " on plot " + ctx.plot().id);
    }

    void update(const Frame&) override {}

    void reset() override {}

    void onKey(int) override {}

    void draw(const Context&) const override {
        glCallList(scenery_);
    }

private:
    // =======================================================================
    // Scenery (plot level)
    // =======================================================================
    void drawScenery() const {
        // Some boxes below are scaled non-uniformly; keep normals unit length.
        glEnable(GL_NORMALIZE);

        drawGround();
        drawTrees();
        drawBenches();
        drawAtomLandmark();
        drawPlanetarium();
        drawCafe();
        drawMuseum();
    }

    // Grass over the whole plot, then paths and plazas on top of it.
    void drawGround() const {
        const float halfW = layout_.halfW;
        const float halfD = layout_.halfD;

        glColor3f(0.36f, 0.52f, 0.29f);
        flatAt(0.0f, kGrassY, 0.0f, 2.0f * halfW, 2.0f * halfD);

        // Walkways: main axis from the gate to the back plaza, and a cross
        // walkway joining the two side buildings.
        glColor3f(0.72f, 0.70f, 0.66f);
        const float walkEndZ = kWalkEndFz * halfD;
        flatAt(0.0f, kPathY, 0.5f * (walkEndZ + halfD),
               kWalkWidth, halfD - walkEndZ);
        flatAt(0.5f * (layout_.planX + layout_.cafeX), kPathY, kCrossWalkFz * halfD,
               layout_.cafeX - layout_.planX, kCrossWalkWidth);

        // Plazas: gate, back of the main axis, atom sculpture, and a
        // forecourt in front of each building.
        glColor3f(0.80f, 0.78f, 0.73f);
        flatAt(0.0f, kPlazaY, halfD - 0.5f * kGatePlazaDepth,
               kGatePlazaWidth, kGatePlazaDepth);
        flatAt(0.0f, kPlazaY, kBackPlazaFz * halfD, 18.0f, 7.0f);
        flatAt(layout_.atomX, kPlazaY, layout_.atomZ, kAtomPlazaSize, kAtomPlazaSize);
        flatAt(layout_.planX, kPlazaY, kRowZ + kForecourtZ, kPlanForecourtWidth, kForecourtDepth);
        flatAt(layout_.cafeX, kPlazaY, kRowZ + kForecourtZ, kCafeTerraceWidth, kForecourtDepth);
        // Museum forecourt, in front of its steps.
        flatAt(layout_.museumX, kPlazaY,
               layout_.museumZ + kMuseumHalfD + 3.0f, 14.0f, 6.0f);
        // East patio for the second row of tables.
        flatAt(layout_.cafeX + 7.5f, kPlazaY, kRowZ + kForecourtZ + 5.0f, 9.0f, 6.0f);
    }

    // One tree geometry, many placements (data in kTrees).
    void drawTrees() const {
        for (const TreeSpec& t : kTrees) {
            glPushMatrix();
            glTranslatef(t.fx * layout_.halfW, 0.0f, t.fz * layout_.halfD);
            glScalef(t.scale, t.scale, t.scale);
            drawTree();
            glPopMatrix();
        }
    }

    // One bench geometry, many placements (data from makeBenches).
    void drawBenches() const {
        for (const BenchSpec& b : benches_) {
            glPushMatrix();
            glTranslatef(b.x, 0.0f, b.z);
            glRotatef(b.yawDeg, 0.0f, 1.0f, 0.0f);
            drawBench();
            glPopMatrix();
        }
    }

    // =======================================================================
    // Atom sculpture (the landmark seen from the street)
    // =======================================================================
    void drawAtomLandmark() const {
        glPushMatrix();
        glTranslatef(layout_.atomX, 0.0f, layout_.atomZ);

        // Pedestal.
        glColor3f(0.32f, 0.35f, 0.39f);
        boxAt(0.0f, 0.25f, 0.0f, 3.2f, 0.5f, 3.2f);

        // Central support, standing on the pedestal.
        glTranslatef(0.0f, 0.5f, 0.0f);
        glColor3f(0.76f, 0.79f, 0.83f);
        shapes::cylinder(0.22f, 7.0f, 12);

        // Nucleus at the top of the support.
        glTranslatef(0.0f, 7.0f, 0.0f);
        glColor3f(0.83f, 0.85f, 0.88f);
        shapes::sphere(1.15f, 16, 10);

        // Three orbital rings, 120 degrees apart.
        for (int i = 0; i < 3; ++i) {
            drawOrbit(i * 120.0f, i * 120.0f);
        }

        glPopMatrix();
    }

    // =======================================================================
    // Planetarium
    //
    // Hierarchy (part 6):
    //   level 1  planetarium frame   T(plot position)
    //   level 2  wall bay            Ry(bay angle) * T(0, y, R)      (11 bays)
    //   level 3  panel, 2 windows, fin                               (44 parts)
    // Move or rotate only the level-1 transform and everything follows.
    // =======================================================================
    void drawPlanetarium() const {
        glPushMatrix();
        glTranslatef(layout_.planX, 0.0f, kRowZ);

        // Foundation.
        glColor3f(0.30f, 0.33f, 0.37f);
        shapes::cylinder(kFoundationRadius, kFloorY, 48);

        drawWallRing();
        drawPlanetariumEntrance();
        drawDome();
        drawInterior();

        glPopMatrix();
    }

    // One bay per 30 degrees, entrance bay skipped.
    void drawWallRing() const {
        for (int bay = 1; bay < kBayCount; ++bay) {
            glPushMatrix();
            glRotatef(bay * kBayStepDeg, 0.0f, 1.0f, 0.0f);
            glTranslatef(0.0f, kFloorY + kWallHeight * 0.5f, kWallRadius);
            drawWallBay(bay);
            glPopMatrix();
        }
    }

    // Pillars, lintel, open glass doors and a wedge canopy.
    void drawPlanetariumEntrance() const {
        const float pillarX = kPlanDoorHalfWidth + 0.2f;
        const float wallMidY = kFloorY + kWallHeight * 0.5f;

        glColor3f(0.88f, 0.90f, 0.94f);
        for (int side = -1; side <= 1; side += 2) {
            boxAt(side * pillarX, wallMidY, kWallRadius, 0.4f, kWallHeight, kWallThickness);
        }
        boxAt(0.0f, kWallTop - 0.175f, kWallRadius, 2.0f * pillarX + 0.4f, 0.35f, kWallThickness);

        // Glass doors, hinged on their outer edges.
        glColor3f(0.45f, 0.72f, 0.92f);
        glPushMatrix();
        glTranslatef(0.0f, kFloorY, kWallRadius);
        drawDoorLeaves(2.0f * kPlanDoorHalfWidth, kPlanDoorHeight, kPlanDoorOpenDeg);
        glPopMatrix();

        // Cantilevered canopy: the hand-made wedge, stretched by a
        // non-uniform scale (width, thickness 0.5, depth 2.6).
        const float canopyWidth  = 2.0f * pillarX + 1.0f;
        const float canopyDepth  = 2.6f;
        const float canopyFrontZ = kWallRadius + 0.4f + canopyDepth;
        glColor3f(0.78f, 0.82f, 0.88f);
        glPushMatrix();
        glTranslatef(0.0f, kWallTop - 0.40f, kWallRadius + 0.4f + canopyDepth * 0.5f);
        glScalef(canopyWidth, 0.5f, canopyDepth);
        drawWedge();
        glPopMatrix();

        // Two slim supports under the front corners (they reach the ground).
        glColor3f(0.82f, 0.85f, 0.90f);
        for (int side = -1; side <= 1; side += 2) {
            glPushMatrix();
            glTranslatef(side * (canopyWidth * 0.5f - 0.3f), 0.03f, canopyFrontZ - 0.1f);
            shapes::cylinder(0.07f, kWallTop - 0.40f - 0.03f, 10);
            glPopMatrix();
        }
    }

    // Outer shell, inner screen and a small crown.
    void drawDome() const {
        glPushMatrix();
        glTranslatef(0.0f, kWallTop, 0.0f);

        drawDomeShell(kDomeRadius, false);
        drawDomeShell(kInnerDomeRadius, true);
        drawStars();

        // Crown: mast with a ball on top.
        glColor3f(0.85f, 0.88f, 0.92f);
        glTranslatef(0.0f, kDomeRadius - 0.1f, 0.0f);
        shapes::cylinder(0.12f, 1.5f, 12);
        glTranslatef(0.0f, 1.5f, 0.0f);
        shapes::sphere(0.22f, 10, 8);

        glPopMatrix();
    }

    // Floor, seats and projector. The origin is moved onto the floor.
    void drawInterior() const {
        glPushMatrix();
        glTranslatef(0.0f, kFloorY + kInteriorFloorLift, 0.0f);

        glColor3f(0.10f, 0.11f, 0.16f);
        shapes::disk(kInteriorFloorRadius, 48);

        drawSeats();
        drawProjector();
        drawAisleLights();

        glPopMatrix();
    }

    // One seat geometry, placed on concentric arcs (angle measured from +z).
    void drawSeats() const {
        for (const SeatRow& row : kSeatRows) {
            for (int i = 0; i < row.count; ++i) {
                const float t = (row.count > 1)
                    ? static_cast<float>(i) / (row.count - 1) : 0.5f;
                const float angleDeg =
                    kSeatArcStartDeg + t * (kSeatArcEndDeg - kSeatArcStartDeg);
                const float rad = angleDeg * kDegToRad;

                glPushMatrix();
                glTranslatef(row.radius * std::sin(rad), 0.0f,
                             row.radius * std::cos(rad));
                // A seat's front is +z; turn it to face the room centre.
                glRotatef(angleDeg + 180.0f, 0.0f, 1.0f, 0.0f);
                drawSeat();
                glPopMatrix();
            }
        }
    }

    // =======================================================================
    // Cafe (local frame: origin at the centre of the building)
    // =======================================================================
    void drawCafe() const {
        glPushMatrix();
        glTranslatef(layout_.cafeX, 0.0f, kRowZ);

        drawCafeShell();
        drawCafeFront();
        drawCafeAwning();
        drawCafeCounter();
        drawLedStrip(0.0f, kCafeWallTop - 0.17f, kCafeLedZ, kCafeCounterWidth);
        drawCafeSeating();
        drawCafePaintings();

        glPopMatrix();
    }

    // One framed-picture shape, placed from data (kPaintings).
    void drawCafePaintings() const {
        for (int i = 0; i < kPaintingCount; ++i) {
            const PaintingSpec& p = kPaintings[i];
            glPushMatrix();
            glTranslatef(p.x, p.y, p.z);
            glRotatef(p.yawDeg, 0.0f, 1.0f, 0.0f);
            drawPainting(paintings_[i], p.w, p.h);
            glPopMatrix();
        }
    }

    // Slab, walls, front piers and beam, roof.
    void drawCafeShell() const {
        glColor3f(0.34f, 0.36f, 0.40f);
        boxAt(0.0f, kCafeSlab * 0.5f, 0.0f,
              kCafeWidth + 0.4f, kCafeSlab, kCafeDepth + 0.4f);

        glColor3f(0.83f, 0.82f, 0.77f);
        // Back wall and the two side walls.
        boxAt(0.0f, kCafeWallMidY, -kCafeWallZ, kCafeWidth, kCafeWallH, kCafeWallT);
        for (int side = -1; side <= 1; side += 2) {
            boxAt(side * kCafeWallX, kCafeWallMidY, 0.0f,
                  kCafeWallT, kCafeWallH, kCafeDepth);
            // Front pier at each corner.
            boxAt(side * (kCafeHalfW - kCafePierW * 0.5f), kCafeWallMidY, kCafeWallZ,
                  kCafePierW, kCafeWallH, kCafeWallT);
        }
        // Beam above the windows and door.
        boxAt(0.0f, kCafeWallTop - kCafeBeamH * 0.5f, kCafeWallZ,
              kCafeWidth, kCafeBeamH, kCafeWallT);

        // Roof slab.
        glColor3f(0.30f, 0.33f, 0.38f);
        boxAt(0.0f, kCafeWallTop + 0.175f, 0.0f,
              kCafeWidth + 0.5f, 0.35f, kCafeDepth + 0.5f);
    }

    // Front: sills, windows, transom, side windows, doors and steps.
    void drawCafeFront() const {
        const float doorHalf = kCafeDoorW * 0.5f;
        const float sillW    = kCafeHalfW - kCafePierW - doorHalf;   // 5 m
        const float sillX    = doorHalf + sillW * 0.5f;
        const float sillH    = kCafeSillTop - kCafeSlab;
        const float glassH   = kCafeBeamBottom - kCafeSillTop;
        const float glassMidY = kCafeSillTop + glassH * 0.5f;

        // Low walls under the windows, one each side of the door.
        glColor3f(0.83f, 0.82f, 0.77f);
        for (int side = -1; side <= 1; side += 2) {
            boxAt(side * sillX, kCafeSlab + sillH * 0.5f, kCafeWallZ,
                  sillW, sillH, kCafeWallT);
        }

        // Blue glass: front windows, transom above the door, side windows.
        glColor3f(0.18f, 0.38f, 0.56f);
        for (int side = -1; side <= 1; side += 2) {
            boxAt(side * sillX, glassMidY, kCafeWallZ, sillW, glassH, 0.08f);
            boxAt(side * (kCafeHalfW + 0.04f), 2.8f, 0.0f, 0.08f, 2.5f, 8.0f);
        }
        const float transomBottom = kCafeSlab + kCafeDoorH;
        const float transomH      = kCafeBeamBottom - transomBottom;
        boxAt(0.0f, transomBottom + transomH * 0.5f, kCafeWallZ,
              kCafeDoorW, transomH, 0.08f);

        // Glass doors, hinged on their outer edges.
        glColor3f(0.30f, 0.55f, 0.72f);
        glPushMatrix();
        glTranslatef(0.0f, kCafeSlab, kCafeWallZ);
        drawDoorLeaves(kCafeDoorW, kCafeDoorH, kCafeDoorOpenDeg);
        glPopMatrix();

        // Two steps going down away from the door.
        glColor3f(0.56f, 0.57f, 0.59f);
        boxAt(0.0f, 0.12f, kCafeHalfD + 0.65f, 4.5f, 0.24f, 1.0f);
        boxAt(0.0f, 0.06f, kCafeHalfD + 1.35f, 4.5f, 0.12f, 0.7f);
    }

    // Striped awning on two posts.
    void drawCafeAwning() const {
        const float stripeW = kCafeAwningWidth / kCafeAwningStripes;
        const float awningZ = kCafeHalfD + kCafeAwningDepth * 0.5f - 0.25f;

        for (int i = 0; i < kCafeAwningStripes; ++i) {
            if (i % 2 == 0) glColor3f(0.08f, 0.16f, 0.30f);   // navy
            else            glColor3f(0.91f, 0.86f, 0.74f);   // cream
            boxAt(-kCafeAwningWidth * 0.5f + stripeW * (i + 0.5f),
                  kCafeBeamBottom, awningZ, stripeW, 0.16f, kCafeAwningDepth);
        }

        // Posts reach the ground and end under the awning.
        const float postH = kCafeBeamBottom - 0.08f;
        glColor3f(0.45f, 0.48f, 0.53f);
        for (int side = -1; side <= 1; side += 2) {
            boxAt(side * kCafeAwningPostX, postH * 0.5f, kCafeAwningPostZ,
                  0.12f, postH, 0.12f);
        }
    }

    void drawCafeCounter() const {
        glColor3f(0.27f, 0.20f, 0.16f);
        boxAt(0.0f, kCafeSlab + 0.55f, kCafeCounterZ, kCafeCounterWidth, 1.1f, 1.2f);

        glColor3f(0.78f, 0.76f, 0.70f);
        boxAt(0.0f, 1.50f, kCafeCounterZ,
              kCafeCounterTopWidth, 0.16f, kCafeCounterTopDepth);
    }

    // One table geometry and one chair geometry, placed from data (kCafeTables).
    void drawCafeSeating() const {
        for (const TableSpec& t : kCafeTables) {
            glPushMatrix();
            glTranslatef(t.dx, 0.0f, t.dz);
            drawCafeTable();

            // Two chairs, one each side, both facing the table.
            for (int side = -1; side <= 1; side += 2) {
                glPushMatrix();
                glTranslatef(0.0f, 0.0f, side * kCafeChairOffsetZ);
                glRotatef(side < 0 ? 0.0f : 180.0f, 0.0f, 1.0f, 0.0f);
                drawCafeChair();
                glPopMatrix();
            }
            glPopMatrix();
        }
    }

    // =======================================================================
    // Science museum (local frame: origin at the centre of the footprint)
    //
    // Hierarchy: museum frame -> floor / stair / fossil / case frames -> parts.
    // Move or rotate only the first translate and everything follows.
    // =======================================================================
    void drawMuseum() const {
        glPushMatrix();
        glTranslatef(layout_.museumX, 0.0f, layout_.museumZ);

        drawMuseumShell();
        drawMuseumWindows();
        drawMuseumEntrance();
        drawUpperFloor();
        drawBotanicalHall();
        drawMuseumInterior();

        glPushMatrix();                              // spiral stair, right side
        glTranslatef(kStairX, 0.0f, 0.0f);
        drawSpiralStair();
        glPopMatrix();

        glPushMatrix();                              // info table, left side
        glTranslatef(kInfoTableX, kMuseumBase, 0.0f);
        drawInfoTable();
        glPopMatrix();

        drawSolarSystem();
        drawFossils();

        // All solid cases first, then the transparent glass on top of them.
        drawDisplayCases(false);
        drawDisplayCases(true);

        drawUpperGlass();          // transparent, so drawn after everything solid

        glPopMatrix();
    }

    // Foundation, walls and the doorway in the middle of the front wall.
    void drawMuseumShell() const {
        glColor3f(0.34f, 0.36f, 0.40f);
        boxAt(0.0f, kMuseumBase * 0.5f, 0.0f,
              2.0f * kMuseumHalfL + 0.8f, kMuseumBase, 2.0f * kMuseumHalfD + 0.8f);

        glColor3f(0.86f, 0.85f, 0.80f);
        boxAt(0.0f, kMuseumWallMidY, -kMuseumWallZ,
              2.0f * kMuseumHalfL, kMuseumWallH, kMuseumWallT);          // back
        for (int side = -1; side <= 1; side += 2) {
            boxAt(side * kMuseumWallX, kMuseumWallMidY, 0.0f,
                  kMuseumWallT, kMuseumWallH, 2.0f * kMuseumHalfD);      // sides
        }

        // Front wall: a pier each side of the doorway and a beam above it.
        const float doorHalf = kMuseumDoorW * 0.5f;
        const float pierW = kMuseumHalfL - doorHalf;
        for (int side = -1; side <= 1; side += 2) {
            boxAt(side * (doorHalf + pierW * 0.5f), kMuseumWallMidY, kMuseumWallZ,
                  pierW, kMuseumWallH, kMuseumWallT);
        }
        const float beamH = kMuseumFloor2 - (kMuseumBase + kMuseumDoorH);
        boxAt(0.0f, kMuseumFloor2 - beamH * 0.5f, kMuseumWallZ,
              kMuseumDoorW, beamH, kMuseumWallT);

        // Band between the two storeys on the street side.
        glColor3f(0.30f, 0.33f, 0.38f);
        boxAt(0.0f, kMuseumFloor2 - 0.2f, kMuseumHalfD + 0.1f,
              2.0f * kMuseumHalfL + 0.4f, 0.5f, 0.3f);
    }

    // One window shape, many placements on the four walls.
    void drawMuseumWindows() const {
        // Ground floor: a clerestory each side of the door.
        for (int i = 0; i < kFrontCases; ++i) {
            const float x = 5.7f + i * kWindowPitch;
            for (int side = -1; side <= 1; side += 2) {
                glPushMatrix();
                glTranslatef(side * x, kWindowLowY, kMuseumHalfD);
                drawWindow(kWindowW, kWindowLowH);
                glPopMatrix();
            }
        }
    }

    // Steps, open glass doors, sloping canopy (the hand-made wedge) and posts.
    void drawMuseumEntrance() const {
        glColor3f(0.56f, 0.57f, 0.59f);
        boxAt(0.0f, 0.12f, kMuseumHalfD + 0.65f, 7.0f, 0.24f, 1.0f);
        boxAt(0.0f, 0.06f, kMuseumHalfD + 1.35f, 7.0f, 0.12f, 0.7f);

        glColor3f(0.45f, 0.72f, 0.92f);
        glPushMatrix();
        glTranslatef(0.0f, kMuseumBase, kMuseumWallZ);
        drawDoorLeaves(kMuseumDoorW, kMuseumDoorH, kMuseumDoorOpenDeg);
        glPopMatrix();

        const float canopyY = kMuseumBase + kMuseumDoorH + 0.5f;
        glColor3f(0.78f, 0.82f, 0.88f);
        glPushMatrix();
        glTranslatef(0.0f, canopyY, kMuseumHalfD + kMuseumCanopyD * 0.5f);
        glScalef(kMuseumCanopyW, 0.7f, kMuseumCanopyD);
        drawWedge();
        glPopMatrix();

        glColor3f(0.82f, 0.85f, 0.90f);
        for (int side = -1; side <= 1; side += 2) {
            glPushMatrix();
            glTranslatef(side * (kMuseumCanopyW * 0.5f - 0.4f), 0.03f,
                         kMuseumHalfD + kMuseumCanopyD - 0.6f);
            shapes::cylinder(0.16f, canopyY - 0.03f, 12);
            glPopMatrix();
        }
    }

    // Upper floor slab with an opening for the stair, and the stair landing.
    void drawUpperFloor() const {
        const float yMid = kMuseumCeil1 + kMuseumSlab2T * 0.5f;
        // The slab edges stop inside the walls: flush with the outer faces
        // they would z-fight with them all round the building.
        const float inset = 0.05f;
        const float x0 = -kMuseumHalfL + inset;
        const float x1 =  kMuseumHalfL - inset;
        const float z0 = -kMuseumHalfD + inset;
        const float z1 =  kMuseumHalfD - inset;
        const float hx0 = kStairX - kStairHoleHalf;     // hole edges
        const float hx1 = kStairX + kStairHoleHalf;
        const float hz  = kStairHoleHalf;

        glColor3f(0.70f, 0.60f, 0.46f);
        boxAt(0.5f * (x0 + hx0), yMid - 0.005f, 0.0f, hx0 - x0, kMuseumSlab2T, z1 - z0);
        boxAt(0.5f * (hx1 + x1), yMid - 0.005f, 0.0f, x1 - hx1, kMuseumSlab2T, z1 - z0);
        boxAt(kStairX, yMid - 0.005f, 0.5f * (hz + z1), hx1 - hx0, kMuseumSlab2T, z1 - hz);
        boxAt(kStairX, yMid - 0.005f, -0.5f * (hz + z1), hx1 - hx0, kMuseumSlab2T, z1 - hz);

        glColor3f(0.62f, 0.50f, 0.36f);                 // landing
        boxAt((kLandingX0 + kLandingX1) * 0.5f, kMuseumFloor2 - 0.075f,
              (kLandingZ0 + kLandingZ1) * 0.5f,
              kLandingX1 - kLandingX0, 0.15f, kLandingZ1 - kLandingZ0);
    }

    // Botanical museum. Level 2: the upper-floor frame; beds, fountain, rails
    // and the glass-house frame are placed inside it.
    void drawBotanicalHall() const {
        glPushMatrix();
        glTranslatef(0.0f, kMuseumFloor2, 0.0f);

        for (const BedSpec& bed : kBeds) {
            glPushMatrix();
            glTranslatef(bed.x, 0.0f, bed.z);
            drawBed(bed);
            glPopMatrix();
        }

        drawFountain();
        drawBotanicalSigns();

        glColor3f(0.25f, 0.27f, 0.32f);                 // stair guard rail
        for (const RailSpec& r : kRails) {
            boxAt(r.x, kRailH, r.z, 2.0f * r.hx, 0.08f, 2.0f * r.hz);
            const bool alongX = r.hx > r.hz;
            const float half = alongX ? r.hx : r.hz;
            for (int k = -1; k <= 1; ++k) {
                boxAt(r.x + (alongX ? k * half : 0.0f), kRailH * 0.5f,
                      r.z + (alongX ? 0.0f : k * half), 0.07f, kRailH, 0.07f);
            }
        }

        drawGlassHouseFrame();
        glPopMatrix();
    }

    // Picture signs on the upper floor (frame: floor of the botanical hall).
    // A low label beside every bed, and upright panels in the open floor space.
    void drawBotanicalSigns() const {
        for (const BedSpec& bed : kBeds) {
            if (!hasBedSign(bed)) continue;
            const SignPose p = bedSignPose(bed);
            glPushMatrix();
            glTranslatef(p.x, 0.0f, p.z);
            glRotatef(p.yawDeg, 0.0f, 1.0f, 0.0f);
            drawImageSign(signTextures_[static_cast<int>(bed.plant)],
                          kBedSignW, kBedSignH, kBedSignLegH, kBedSignTiltDeg);
            glPopMatrix();
        }
        for (const InfoSignSpec& s : kInfoSigns) {
            glPushMatrix();
            glTranslatef(s.x, 0.0f, s.z);
            glRotatef(s.yawDeg, 0.0f, 1.0f, 0.0f);
            drawImageSign(signTextures_[s.image], kInfoSignW, kInfoSignH, kInfoSignLegH, 0.0f);
            glPopMatrix();
        }
    }

    // White steel: posts, sill and eave beams, curved ribs and purlins.
    void drawGlassHouseFrame() const {
        const float length = 2.0f * kMuseumHalfL;
        glColor3f(0.92f, 0.94f, 0.96f);

        for (int side = -1; side <= 1; side += 2) {
            for (float y : {0.06f, kGlassWallH}) {
                boxAt(0.0f, y, side * kMuseumWallZ, length, 0.14f, 0.18f);
                boxAt(side * kMuseumWallX, y, 0.0f, 0.18f, 0.14f, 2.0f * kVaultR);
            }
            for (int i = 0; i <= 10; ++i) {              // posts, long walls
                boxAt(-kMuseumWallX + i * 2.0f * kMuseumWallX / 10.0f,
                      kGlassWallH * 0.5f, side * kMuseumWallZ, 0.12f, kGlassWallH, 0.12f);
            }
            for (int i = 1; i < 5; ++i) {                // posts, end walls
                const float z = -kVaultR + i * 2.0f * kVaultR / 5.0f;
                const float h = kGlassWallH + std::sqrt(kVaultR * kVaultR - z * z);
                boxAt(side * kMuseumWallX, h * 0.5f, z, 0.12f, h, 0.12f);
            }
        }

        glPushMatrix();
        glTranslatef(0.0f, kGlassWallH, 0.0f);
        const float chord = 2.0f * kVaultR * std::sin(0.5f * kPi / kVaultSegments);
        const float mid = kVaultR * std::cos(0.5f * kPi / kVaultSegments);
        for (int i = 0; i < kVaultRibs; ++i) {
            const float x = -kMuseumWallX + i * 2.0f * kMuseumWallX / (kVaultRibs - 1);
            for (int k = 0; k < kVaultSegments; ++k) {
                glPushMatrix();
                glTranslatef(x, 0.0f, 0.0f);
                glRotatef(-90.0f + (k + 0.5f) * 180.0f / kVaultSegments, 1.0f, 0.0f, 0.0f);
                boxAt(0.0f, mid, 0.0f, 0.14f, 0.14f, chord);
                glPopMatrix();
            }
        }
        for (int k = 2; k < kVaultSegments; k += 2) {    // purlins along the roof
            const float a = kPi * k / kVaultSegments;
            boxAt(0.0f, kVaultR * std::sin(a), kVaultR * std::cos(a),
                  2.0f * kMuseumWallX, 0.08f, 0.08f);
        }
        glPopMatrix();
    }

    // See-through walls and roof, blended and without writing depth.
    void drawUpperGlass() const {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        glColor4f(0.65f, 0.85f, 1.0f, 0.16f);

        const float x = kMuseumWallX;
        const float z = kMuseumWallZ;
        const float y0 = kMuseumFloor2;
        const float corners[5][2] = {{-x, -z}, {x, -z}, {x, z}, {-x, z}, {-x, -z}};
        glNormal3f(0.0f, 1.0f, 0.0f);
        glBegin(GL_QUAD_STRIP);
        for (const auto& c : corners) {
            glVertex3f(c[0], y0, c[1]);
            glVertex3f(c[0], kEaveY, c[1]);
        }
        glEnd();

        glPushMatrix();
        glTranslatef(0.0f, kEaveY, 0.0f);
        drawVaultGlass(x, kVaultR);
        glPopMatrix();

        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
    }

    // Ground-floor floor finish, space-blue inlay under the planets, lights.
    void drawMuseumInterior() const {
        glColor3f(0.82f, 0.80f, 0.76f);
        flatAt(0.0f, kMuseumBase + 0.01f, 0.0f, 2.0f * kMuseumInnerX, 2.0f * kMuseumInnerZ);

        glPushMatrix();
        glTranslatef(0.0f, kMuseumBase + 0.02f, 0.0f);
        glColor3f(0.08f, 0.10f, 0.22f);
        shapes::disk(7.4f, 48);
        glPopMatrix();

        for (int row = -1; row <= 1; row += 2) {
            for (int i = 0; i < 5; ++i) {
                drawLedStrip(-12.0f + i * 6.0f, kMuseumCeil1 - 0.05f, row * 5.0f, 3.0f);
            }
        }
    }

    // Three fossils on plinths, each with a plaque in front of it.
    void drawFossils() const {
        glPushMatrix();
        glTranslatef(0.0f, kMuseumBase, 0.0f);

        glPushMatrix();
        glTranslatef(kRexPose.x, 0.0f, kRexPose.z);
        glRotatef(kRexPose.yawDeg, 0.0f, 1.0f, 0.0f);
        drawTRex();
        glTranslatef(0.0f, 0.0f, kRexPlinthHalfZ + 0.6f);
        drawPlaque();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(kAmmonitePose.x, 0.0f, kAmmonitePose.z);
        glRotatef(kAmmonitePose.yawDeg, 0.0f, 1.0f, 0.0f);
        drawAmmonite();
        glTranslatef(0.0f, 0.0f, kAmmonitePlinthHalfZ + 0.6f);
        drawPlaque();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(kTrilobitePose.x, 0.0f, kTrilobitePose.z);
        glRotatef(kTrilobitePose.yawDeg, 0.0f, 1.0f, 0.0f);
        drawTrilobite();
        glTranslatef(0.0f, 0.0f, kTrilobitePlinthHalfZ + 0.6f);
        drawPlaque();
        glPopMatrix();

        glPopMatrix();
    }

    // The solid pass draws cabinets and contents; the glass pass draws the
    // see-through panes last, without writing depth, so nothing behind them
    // is hidden.
    void drawDisplayCases(bool glassPass) const {
        const std::vector<CaseSlot> slots = museumCaseSlots();

        if (glassPass) {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glDepthMask(GL_FALSE);
        }

        int index = 0;
        for (const CaseSlot& s : slots) {
            glPushMatrix();
            glTranslatef(s.x, kMuseumBase, s.z);
            glRotatef(s.yawDeg, 0.0f, 1.0f, 0.0f);
            if (glassPass) drawCaseGlass();
            else           drawCaseSolid(index);
            glPopMatrix();
            ++index;
        }

        if (glassPass) {
            glDepthMask(GL_TRUE);
            glDisable(GL_BLEND);
        }
    }

    // =======================================================================
    // Colliders (built from the same data the scenery is drawn with)
    // =======================================================================
    void addAtomCollider(Context& ctx) const {
        const float h = kAtomColliderHalf;
        ctx.addCollider({layout_.atomX - h, 0.0f, layout_.atomZ - h},
                        {layout_.atomX + h, 8.0f, layout_.atomZ + h});
    }

    void addTreeColliders(Context& ctx) const {
        for (const TreeSpec& t : kTrees) {
            const float x = t.fx * layout_.halfW;
            const float z = t.fz * layout_.halfD;
            ctx.addCollider({x - 0.3f, 0.0f, z - 0.3f}, {x + 0.3f, 3.0f, z + 0.3f});
        }
    }

    void addBenchColliders(Context& ctx) const {
        for (const BenchSpec& b : benches_) {
            const float a = b.yawDeg * kDegToRad;
            const float ex = std::fabs(std::cos(a)) * kBenchHalfW + std::fabs(std::sin(a)) * kBenchHalfD;
            const float ez = std::fabs(std::sin(a)) * kBenchHalfW + std::fabs(std::cos(a)) * kBenchHalfD;
            ctx.addCollider({b.x - ex, 0.0f, b.z - ez}, {b.x + ex, kBenchHeight, b.z + ez});
        }
    }

    // Each wall bay is split into three short pieces; the doorway stays open.
    void addPlanetariumColliders(Context& ctx) const {
        const float cx0 = layout_.planX;
        const float cz0 = kRowZ;

        for (int bay = 1; bay < kBayCount; ++bay) {
            const float angle = bay * kBayStepDeg * kDegToRad;
            const float s = std::sin(angle);
            const float c = std::cos(angle);

            for (int piece = -1; piece <= 1; ++piece) {
                // Offset along the wall tangent (c, -s).
                const float along = piece * kBayWidth / 3.0f;
                const float cx = cx0 + kWallRadius * s + along * c;
                const float cz = cz0 + kWallRadius * c - along * s;

                // Half extents of the axis-aligned box around the piece.
                const float hx = std::fabs(c) * kBayWidth / 6.0f
                               + std::fabs(s) * kWallThickness * 0.5f;
                const float hz = std::fabs(s) * kBayWidth / 6.0f
                               + std::fabs(c) * kWallThickness * 0.5f;

                ctx.addCollider({cx - hx, 0.0f, cz - hz},
                                {cx + hx, kWallTop, cz + hz});
            }
        }

        // Door pillars.
        for (int side = -1; side <= 1; side += 2) {
            const float px = cx0 + side * (kPlanDoorHalfWidth + 0.2f);
            ctx.addCollider({px - 0.2f, 0.0f, cz0 + kWallRadius - 0.4f},
                            {px + 0.2f, kWallTop, cz0 + kWallRadius + 0.4f});
        }

        // Star projector in the middle of the room.
        ctx.addCollider({cx0 - 0.9f, 0.0f, cz0 - 0.9f},
                        {cx0 + 0.9f, 2.7f, cz0 + 0.9f});
    }

    void addCafeColliders(Context& ctx) const {
        const float cx = layout_.cafeX;
        const float cz = kRowZ;
        const float top = kCafeWallTop;

        // Back wall.
        ctx.addCollider({cx - kCafeHalfW, 0.0f, cz - kCafeHalfD},
                        {cx + kCafeHalfW, top, cz - kCafeHalfD + kCafeWallT});

        const float doorHalf = kCafeDoorW * 0.5f;
        for (int side = -1; side <= 1; side += 2) {
            // Side wall.
            const float wallInner = kCafeHalfW - kCafeWallT;
            const float x0 = cx + (side < 0 ? -kCafeHalfW : wallInner);
            ctx.addCollider({x0, 0.0f, cz - kCafeHalfD},
                            {x0 + kCafeWallT, top, cz + kCafeHalfD});

            // Front pier and the low wall under the windows (door gap between).
            const float frontZ0 = cz + kCafeHalfD - kCafeWallT;
            const float frontZ1 = cz + kCafeHalfD;
            const float pierInner = kCafeHalfW - kCafePierW;
            const float a = side < 0 ? -kCafeHalfW : pierInner;
            const float b = side < 0 ? -pierInner  : kCafeHalfW;
            ctx.addCollider({cx + a, 0.0f, frontZ0}, {cx + b, top, frontZ1});

            const float sa = side < 0 ? -pierInner : doorHalf;
            const float sb = side < 0 ? -doorHalf  : pierInner;
            ctx.addCollider({cx + sa, 0.0f, frontZ0}, {cx + sb, kCafeSillTop, frontZ1});

            // Awning post.
            const float px = cx + side * kCafeAwningPostX;
            ctx.addCollider({px - 0.1f, 0.0f, cz + kCafeAwningPostZ - 0.1f},
                            {px + 0.1f, kCafeBeamBottom, cz + kCafeAwningPostZ + 0.1f});
        }

        // Floor slab and door steps, so the visitor stands on them.
        ctx.addCollider({cx - kCafeHalfW - 0.2f, 0.0f, cz - kCafeHalfD - 0.2f},
                        {cx + kCafeHalfW + 0.2f, kCafeSlab, cz + kCafeHalfD + 0.2f});
        ctx.addCollider({cx - 2.25f, 0.0f, cz + kCafeHalfD + 0.15f},
                        {cx + 2.25f, 0.24f, cz + kCafeHalfD + 1.15f});

        // Counter.
        ctx.addCollider({cx - kCafeCounterTopWidth * 0.5f, kCafeSlab,
                         cz + kCafeCounterZ - kCafeCounterTopDepth * 0.5f},
                        {cx + kCafeCounterTopWidth * 0.5f, 1.6f,
                         cz + kCafeCounterZ + kCafeCounterTopDepth * 0.5f});
    }

    // Axis-aligned box around a rectangle turned by yawDeg (museum frame).
    void addMuseumBox(Context& ctx, float cx, float cz, float hx, float hz,
                      float yawDeg, float height, float bottom = 0.0f) const {
        const float a = yawDeg * kDegToRad;
        const float ex = std::fabs(std::cos(a)) * hx + std::fabs(std::sin(a)) * hz;
        const float ez = std::fabs(std::sin(a)) * hx + std::fabs(std::cos(a)) * hz;
        const float x = layout_.museumX + cx;
        const float z = layout_.museumZ + cz;
        ctx.addCollider({x - ex, bottom, z - ez}, {x + ex, height, z + ez});
    }

    void addMuseumColliders(Context& ctx) const {
        const float top = kEaveY;
        const float t = kMuseumWallT;
        const float doorHalf = kMuseumDoorW * 0.5f;

        // Walls; the doorway in the front wall stays open.
        addMuseumBox(ctx, 0.0f, -kMuseumWallZ, kMuseumHalfL, t * 0.5f, 0.0f, top);
        for (int side = -1; side <= 1; side += 2) {
            addMuseumBox(ctx, side * kMuseumWallX, 0.0f, t * 0.5f, kMuseumHalfD, 0.0f, top);
            const float pierW = kMuseumHalfL - doorHalf;
            addMuseumBox(ctx, side * (doorHalf + pierW * 0.5f), kMuseumWallZ,
                         pierW * 0.5f, t * 0.5f, 0.0f, top);
        }

        // Display cases.
        for (const CaseSlot& s : museumCaseSlots()) {
            addMuseumBox(ctx, s.x, s.z, kCaseW * 0.5f, kCaseD * 0.5f, s.yawDeg, 2.7f);
        }

        // Information table, stair column, fossils.
        addMuseumBox(ctx, kInfoTableX, 0.0f, 1.7f, 1.7f, 0.0f, 1.1f);
        addMuseumBox(ctx, kStairX, 0.0f, kStairInnerR, kStairInnerR, 0.0f,
                     kMuseumFloor2 + kRailH);
        addMuseumBox(ctx, kRexPose.x, kRexPose.z, kRexPlinthHalfX, kRexPlinthHalfZ,
                     kRexPose.yawDeg, 4.0f);
        addMuseumBox(ctx, kAmmonitePose.x, kAmmonitePose.z, kAmmonitePlinthHalfX,
                     kAmmonitePlinthHalfZ, kAmmonitePose.yawDeg, 4.2f);
        addMuseumBox(ctx, kTrilobitePose.x, kTrilobitePose.z, kTrilobitePlinthHalfX,
                     kTrilobitePlinthHalfZ, kTrilobitePose.yawDeg, 1.2f);

        // Ground floor and entrance steps, so the visitor stands on them.
        addMuseumBox(ctx, 0.0f, 0.0f, kMuseumHalfL + 0.4f, kMuseumHalfD + 0.4f,
                     0.0f, kMuseumBase);
        addMuseumBox(ctx, 0.0f, kMuseumHalfD + 0.65f, 3.5f, 0.5f, 0.0f, 0.24f);
    }

    // Each tread gets three small thin boxes along its middle. Their rise
    // (about 0.2 m) is below the walker's step height, so they can be climbed.
    void addStairColliders(Context& ctx) const {
        for (int i = 0; i < kStairSteps; ++i) {
            const float a = (kStairStartDeg + i * kStairStepDeg
                             + 0.5f * kStairTreadDeg) * kDegToRad;
            const float top = kMuseumBase + (i + 1) * kStairRise;
            for (float r : {0.7f, 1.15f, 1.6f}) {
                addMuseumBox(ctx, kStairX + r * std::cos(a), r * std::sin(a),
                             0.2f, 0.2f, 0.0f, top, top - kStairTreadT);
            }
        }
    }

    // Upper floor: slab, landing, rails, front wall over the door, beds, fountain.
    void addBotanicalColliders(Context& ctx) const {
        const float y = kMuseumFloor2;
        const float hx0 = kStairX - kStairHoleHalf;
        const float hx1 = kStairX + kStairHoleHalf;
        const float hz  = kStairHoleHalf;
        const float sideZ = 0.5f * (hz + kMuseumHalfD);
        const float sideD = 0.5f * (kMuseumHalfD - hz);

        // The floor: four boxes round the stair opening.
        addMuseumBox(ctx, 0.5f * (hx0 - kMuseumHalfL), 0.0f,
                     0.5f * (hx0 + kMuseumHalfL), kMuseumHalfD, 0.0f, y, kMuseumCeil1);
        addMuseumBox(ctx, 0.5f * (hx1 + kMuseumHalfL), 0.0f,
                     0.5f * (kMuseumHalfL - hx1), kMuseumHalfD, 0.0f, y, kMuseumCeil1);
        for (int side = -1; side <= 1; side += 2) {
            addMuseumBox(ctx, kStairX, side * sideZ, kStairHoleHalf, sideD,
                         0.0f, y, kMuseumCeil1);
        }
        addMuseumBox(ctx, (kLandingX0 + kLandingX1) * 0.5f, (kLandingZ0 + kLandingZ1) * 0.5f,
                     (kLandingX1 - kLandingX0) * 0.5f, (kLandingZ1 - kLandingZ0) * 0.5f,
                     0.0f, y, y - 0.15f);

        for (const RailSpec& r : kRails) {
            addMuseumBox(ctx, r.x, r.z, r.hx, r.hz, 0.0f, y + kRailH, y);
        }
        // Above the ground-floor doorway the glass wall must be solid too.
        addMuseumBox(ctx, 0.0f, kMuseumWallZ, kMuseumDoorW * 0.5f, kMuseumWallT * 0.5f,
                     0.0f, kEaveY, y);
        for (const BedSpec& b : kBeds) {
            addMuseumBox(ctx, b.x, b.z, b.w * 0.5f, b.d * 0.5f, 0.0f, y + 1.2f, y);
        }
        // Picture signs: bed labels and free-standing panels.
        for (const BedSpec& b : kBeds) {
            if (!hasBedSign(b)) continue;
            const SignPose p = bedSignPose(b);
            addMuseumBox(ctx, p.x, p.z, kBedSignW * 0.5f, 0.2f, p.yawDeg,
                         y + kBedSignLegH + kBedSignH * 0.8f, y);
        }
        for (const InfoSignSpec& s : kInfoSigns) {
            addMuseumBox(ctx, s.x, s.z, kInfoSignW * 0.5f, 0.15f, s.yawDeg,
                         y + kInfoSignLegH + kInfoSignH, y);
        }
        // Two crossed boxes follow the round basin.
        addMuseumBox(ctx, 0.0f, 0.0f, kFountainR, kFountainR * 0.6f, 0.0f, y + 1.2f, y);
        addMuseumBox(ctx, 0.0f, 0.0f, kFountainR * 0.6f, kFountainR, 0.0f, y + 1.2f, y);
    }

    Layout layout_;
    GLuint scenery_ = 0;
    GLuint paintings_[kPaintingCount] = {};
    GLuint signTextures_[kSignImageCount] = {};
    std::vector<BenchSpec> benches_;
};

}  // namespace team02

CITYLAB_REGISTER_ZONE(team02::MyZone);