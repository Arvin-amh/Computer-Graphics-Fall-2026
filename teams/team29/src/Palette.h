#pragma once

// Named colours of the recycling plant. Every surface gets its colour from
// here, so the whole plot keeps one palette.

#include <citylab/CityLab.h>

namespace team29 {

struct Rgb {
    float r, g, b;
};

inline void paint(const Rgb& c) { glColor3f(c.r, c.g, c.b); }

// The same colour, darker (k < 1) or lighter (k > 1).
inline Rgb shade(const Rgb& c, float k) {
    auto clamp01 = [](float v) { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); };
    return {clamp01(c.r * k), clamp01(c.g * k), clamp01(c.b * k)};
}

namespace palette {

// Grounds
inline constexpr Rgb kLawn{0.28f, 0.42f, 0.19f};
inline constexpr Rgb kAsphalt{0.22f, 0.23f, 0.25f};
inline constexpr Rgb kConcreteYard{0.50f, 0.50f, 0.48f};
inline constexpr Rgb kPavers{0.60f, 0.57f, 0.50f};
inline constexpr Rgb kPaverBorder{0.40f, 0.39f, 0.37f};
inline constexpr Rgb kGravel{0.54f, 0.49f, 0.40f};
inline constexpr Rgb kLineWhite{0.80f, 0.80f, 0.77f};
inline constexpr Rgb kLineYellow{0.82f, 0.66f, 0.12f};

// Buildings
inline constexpr Rgb kCladding{0.90f, 0.91f, 0.89f};
inline constexpr Rgb kPlinth{0.62f, 0.62f, 0.60f};
inline constexpr Rgb kRoof{0.44f, 0.47f, 0.50f};
inline constexpr Rgb kGlass{0.45f, 0.64f, 0.76f};
inline constexpr Rgb kFrame{0.22f, 0.24f, 0.26f};
inline constexpr Rgb kWhiteRender{0.96f, 0.95f, 0.91f};
inline constexpr Rgb kTimber{0.70f, 0.50f, 0.30f};
inline constexpr Rgb kRollerDoor{0.74f, 0.76f, 0.78f};
inline constexpr Rgb kSteel{0.60f, 0.62f, 0.65f};
inline constexpr Rgb kSteelDark{0.28f, 0.30f, 0.33f};
inline constexpr Rgb kConcrete{0.80f, 0.79f, 0.76f};
inline constexpr Rgb kSiloWhite{0.93f, 0.94f, 0.95f};
inline constexpr Rgb kSolarBlue{0.14f, 0.22f, 0.40f};

// Safety and vehicles
inline constexpr Rgb kSafetyYellow{0.98f, 0.78f, 0.10f};
inline constexpr Rgb kSafetyRed{0.86f, 0.16f, 0.14f};
inline constexpr Rgb kRubber{0.12f, 0.12f, 0.13f};
inline constexpr Rgb kCabWhite{0.95f, 0.95f, 0.94f};

// The recycling theme
inline constexpr Rgb kRecycleGreen{0.12f, 0.62f, 0.33f};
inline constexpr Rgb kRecycleGreenDark{0.07f, 0.42f, 0.23f};

// Plants
inline constexpr Rgb kBark{0.40f, 0.29f, 0.19f};
inline constexpr Rgb kLeaves{0.28f, 0.53f, 0.23f};
inline constexpr Rgb kLeavesLight{0.40f, 0.63f, 0.28f};
inline constexpr Rgb kCompost{0.31f, 0.22f, 0.14f};

}  // namespace palette
}  // namespace team29
