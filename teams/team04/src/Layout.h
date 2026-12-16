// team04 - Cinema Multiplex
//
// Where everything stands on the plot. All positions live here, as data, so
// the design can be rearranged without touching the drawing code. Positions
// are derived from the plot size (never a hard-coded 40 or 50), so the same
// code works on a wider plot.

#pragma once

#include <vector>

#include <citylab/CityLab.h>

namespace team04 {

// ---------------------------------------------------------------------------
// Colours
// ---------------------------------------------------------------------------

struct Rgb {
    float r, g, b;
};

inline void setColour(const Rgb& c) { glColor3f(c.r, c.g, c.b); }

namespace colour {
constexpr Rgb kLawn{0.36f, 0.52f, 0.25f};
constexpr Rgb kLawnDark{0.29f, 0.44f, 0.21f};
constexpr Rgb kPaving{0.64f, 0.60f, 0.55f};
constexpr Rgb kPavingBand{0.48f, 0.44f, 0.40f};
constexpr Rgb kAsphalt{0.25f, 0.25f, 0.27f};
constexpr Rgb kGravel{0.55f, 0.50f, 0.44f};
constexpr Rgb kLineWhite{0.92f, 0.92f, 0.90f};
constexpr Rgb kCarpet{0.68f, 0.06f, 0.08f};
constexpr Rgb kGold{0.86f, 0.68f, 0.22f};
constexpr Rgb kConcrete{0.70f, 0.69f, 0.66f};
constexpr Rgb kFacade{0.20f, 0.20f, 0.24f};
constexpr Rgb kAuditorium{0.46f, 0.15f, 0.18f};
constexpr Rgb kFin{0.30f, 0.09f, 0.12f};
constexpr Rgb kGlass{0.45f, 0.62f, 0.75f};
constexpr Rgb kFrame{0.12f, 0.12f, 0.13f};
constexpr Rgb kMetal{0.60f, 0.62f, 0.65f};
constexpr Rgb kScreenWhite{0.95f, 0.95f, 0.93f};
constexpr Rgb kBulb{1.00f, 0.88f, 0.45f};
constexpr Rgb kFilm{0.08f, 0.08f, 0.09f};
constexpr Rgb kSeat{0.62f, 0.10f, 0.12f};
constexpr Rgb kWood{0.45f, 0.30f, 0.18f};
constexpr Rgb kLeaves{0.20f, 0.42f, 0.18f};
constexpr Rgb kStripeRed{0.85f, 0.15f, 0.12f};
constexpr Rgb kStripeWhite{0.96f, 0.95f, 0.92f};
}  // namespace colour

// ---------------------------------------------------------------------------
// Placement data
// ---------------------------------------------------------------------------

// An axis-aligned rectangle on the ground, in plot coordinates.
struct Rect {
    float x0, z0, x1, z1;
};

// Where one instance of a reusable part stands: position on the ground, turn
// about y in degrees and a uniform size factor.
struct Spot {
    float x, z, yawDeg, scale;
};

// A movie poster stand: where it stands and the colours of its poster.
struct PosterSpot {
    Spot spot;
    Rgb poster, accent;
};

// A parked car: where it stands and its paint.
struct CarSpot {
    Spot spot;
    Rgb paint;
};

// Sizes of the main building. Its local frame has the origin at the centre of
// the footprint on the ground, and +z pointing at the street.
namespace building {
constexpr float kWidth = 44.0f;            // across the frontage
constexpr float kPodiumHeight = 0.6f;      // the floor the building stands on
constexpr float kLobbyDepth = 12.0f;       // the glass lobby at the front
constexpr float kAuditoriumDepth = 22.0f;  // the screens behind the lobby
constexpr float kAuditoriumHeight = 16.0f;
constexpr float kStoreyHeight = 6.0f;
constexpr int kStoreys = 2;
constexpr int kBays = 10;                  // window bays across the front
constexpr float kDepth = kLobbyDepth + kAuditoriumDepth;
constexpr float kFrontZ = kDepth / 2.0f;   // the facade, in the building's frame
constexpr int kEntranceBayFirst = 4;       // bays 4 and 5 hold the doors
constexpr int kEntranceBayLast = 5;
}  // namespace building

struct Layout {
    float halfWidth = 40.0f;
    float halfDepth = 50.0f;

    // Ground surfaces.
    Rect plaza{}, gateApron{}, carpet{}, openAirGround{}, parking{};
    std::vector<float> plazaBandsZ;  // darker paving bands across the plaza
    std::vector<Rect> lawnIslands;   // planted squares in the plaza

    // Main structures.
    glm::vec3 building{};  // T_b: where the building's frame sits on the plot
    glm::vec3 kiosk{};     // ticket and popcorn kiosk
    float kioskYaw = 0.0f;
    glm::vec3 landmark{};  // the film reel on its pylon
    glm::vec3 billboard{};
    glm::vec3 screen{};    // the open-air screen (centre of its base)

    // Open-air cinema seats: a grid of rows in front of the screen.
    int seatRows = 6, seatsPerRow = 7;
    float firstRowZ = 0.0f, rowSpacing = 4.0f, seatSpacing = 1.5f, rowRise = 0.15f;

    // Parking.
    float parkingAisleX = 0.0f, barrierZ = 0.0f;
    float bayFirstZ = 0.0f, baySpacing = 3.0f;
    int bays = 11;

    // Instances of the reusable parts.
    std::vector<Spot> trees, lamps, benches, flowerBeds;
    std::vector<PosterSpot> posters;
    std::vector<CarSpot> cars;
};

Layout makeLayout(const citylab::PlotInfo& plot);

}  // namespace team04
