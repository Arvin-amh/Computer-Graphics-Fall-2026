#pragma once

#include <citylab/CityLab.h>

namespace team14 {

// An RGBA colour; alpha below 1 is only used by the glass and water passes.
struct Color {
    float r, g, b, a = 1.0f;
};

inline void setColor(const Color& c) { glColor4f(c.r, c.g, c.b, c.a); }

// Every colour of the plot in one place, so the look stays consistent.
namespace palette {
constexpr Color kLawn{0.30f, 0.46f, 0.22f};
constexpr Color kPaving{0.64f, 0.62f, 0.58f};
constexpr Color kPlaza{0.74f, 0.72f, 0.67f};
constexpr Color kDeck{0.66f, 0.48f, 0.32f};      // teak pool deck
constexpr Color kCoping{0.95f, 0.95f, 0.93f};    // white stone pool edge
constexpr Color kPoolTile{0.62f, 0.84f, 0.92f};  // basin walls and floor
constexpr Color kLaneLine{0.10f, 0.22f, 0.45f};
constexpr Color kWater{0.18f, 0.58f, 0.85f, 0.62f};
constexpr Color kGlass{0.62f, 0.80f, 0.90f, 0.38f};
constexpr Color kConcrete{0.82f, 0.82f, 0.80f};
constexpr Color kWhiteWall{0.94f, 0.94f, 0.92f};
constexpr Color kAccentBlue{0.12f, 0.42f, 0.70f};
constexpr Color kAccentTeal{0.10f, 0.62f, 0.62f};
constexpr Color kRoof{0.72f, 0.76f, 0.80f};
constexpr Color kFrame{0.25f, 0.28f, 0.32f};     // dark aluminium window frames
constexpr Color kSteel{0.62f, 0.64f, 0.66f};
constexpr Color kRopeRed{0.85f, 0.18f, 0.16f};
constexpr Color kRopeBlue{0.15f, 0.35f, 0.85f};
constexpr Color kSlide{0.98f, 0.62f, 0.10f};
constexpr Color kSlideTrim{0.95f, 0.85f, 0.20f};
constexpr Color kCanvasRed{0.86f, 0.24f, 0.22f};
constexpr Color kCanvasWhite{0.96f, 0.95f, 0.90f};
constexpr Color kCanvasYellow{0.98f, 0.80f, 0.22f};
constexpr Color kTrunk{0.48f, 0.36f, 0.24f};
constexpr Color kPalmLeaf{0.22f, 0.52f, 0.22f};
constexpr Color kTreeLeaf{0.30f, 0.55f, 0.25f};
constexpr Color kSeatBlue{0.10f, 0.36f, 0.78f};
constexpr Color kSolarPanel{0.10f, 0.14f, 0.30f};
constexpr Color kDoor{0.55f, 0.36f, 0.22f};
constexpr Color kDarkOpening{0.12f, 0.12f, 0.14f};
constexpr Color kMarker{1.00f, 0.45f, 0.05f};
constexpr Color kHedge{0.24f, 0.44f, 0.22f};
}  // namespace palette

}  // namespace team14
