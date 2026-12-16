// Colours of the logistics hub, in one place.
#pragma once

#include <citylab/CityLab.h>

namespace team23 {

struct Rgb {
    float r, g, b;
};

inline void paint(const Rgb& c) { glColor3f(c.r, c.g, c.b); }

namespace palette {
// Ground
constexpr Rgb lawn{0.34f, 0.50f, 0.25f};
constexpr Rgb hedge{0.24f, 0.46f, 0.22f};
constexpr Rgb asphalt{0.27f, 0.28f, 0.30f};
constexpr Rgb yardConcrete{0.56f, 0.56f, 0.54f};
constexpr Rgb paving{0.80f, 0.77f, 0.71f};
constexpr Rgb curb{0.86f, 0.86f, 0.84f};
constexpr Rgb markingWhite{0.95f, 0.95f, 0.92f};
constexpr Rgb markingYellow{0.97f, 0.80f, 0.16f};
// Buildings
constexpr Rgb cladding{0.86f, 0.88f, 0.90f};
constexpr Rgb plinth{0.58f, 0.59f, 0.60f};
constexpr Rgb roofMetal{0.70f, 0.72f, 0.74f};
constexpr Rgb officeWhite{0.94f, 0.94f, 0.92f};
constexpr Rgb glass{0.42f, 0.60f, 0.74f};
constexpr Rgb darkGlass{0.20f, 0.30f, 0.38f};
constexpr Rgb frame{0.25f, 0.27f, 0.30f};
// Brand colours of the hub
constexpr Rgb brandBlue{0.10f, 0.36f, 0.66f};
constexpr Rgb brandOrange{0.96f, 0.52f, 0.12f};
// Metal and rubber
constexpr Rgb steel{0.58f, 0.61f, 0.65f};
constexpr Rgb darkSteel{0.28f, 0.30f, 0.33f};
constexpr Rgb rubber{0.09f, 0.09f, 0.10f};
constexpr Rgb craneYellow{0.97f, 0.76f, 0.10f};
constexpr Rgb warningRed{0.85f, 0.14f, 0.12f};
constexpr Rgb white{0.96f, 0.96f, 0.96f};
// Nature and goods
constexpr Rgb trunk{0.42f, 0.30f, 0.20f};
constexpr Rgb leaves{0.27f, 0.52f, 0.24f};
constexpr Rgb leavesLight{0.40f, 0.62f, 0.28f};
constexpr Rgb palletWood{0.72f, 0.56f, 0.36f};
constexpr Rgb cardboard{0.76f, 0.62f, 0.42f};
constexpr Rgb wrapFilm{0.88f, 0.90f, 0.92f};

// Shipping-container colours, picked by index.
constexpr Rgb containers[] = {
    {0.72f, 0.16f, 0.12f},  // red
    {0.12f, 0.34f, 0.62f},  // blue
    {0.18f, 0.52f, 0.34f},  // green
    {0.92f, 0.55f, 0.14f},  // orange
    {0.55f, 0.57f, 0.60f},  // grey
    {0.10f, 0.50f, 0.58f},  // teal
};
constexpr int kContainerColours = sizeof(containers) / sizeof(containers[0]);

// Car colours, picked by index.
constexpr Rgb cars[] = {
    {0.92f, 0.92f, 0.92f}, {0.15f, 0.16f, 0.18f}, {0.70f, 0.12f, 0.12f},
    {0.20f, 0.36f, 0.62f}, {0.62f, 0.64f, 0.66f}, {0.85f, 0.70f, 0.25f},
};
constexpr int kCarColours = sizeof(cars) / sizeof(cars[0]);
}  // namespace palette

}  // namespace team23
