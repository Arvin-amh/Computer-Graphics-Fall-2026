#pragma once
namespace team09::env {

struct Color {
    float r, g, b;
};

struct Rect {
    float x0, x1, z0, z1;
    constexpr float centerX() const { return 0.5f * (x0 + x1); }
    constexpr float centerZ() const { return 0.5f * (z0 + z1); }
    constexpr float width() const { return x1 - x0; }
    constexpr float depth() const { return z1 - z0; }
};

constexpr Rect kTowerFootprint{-22.0f, 22.0f, -40.0f, -16.0f};       // main tower, front at z1
constexpr Rect kRestaurantFootprint{-38.0f, -16.0f, -7.0f, 7.0f};    // west pavilion, door on z1
constexpr Rect kPoolHouseFootprint{23.0f, 37.0f, -11.0f, -1.0f};     // east pool house
constexpr Rect kPoolBasin{18.0f, 36.0f, 2.0f, 10.0f};                // water surface of the pool

constexpr float kLawnY = 0.01f;
constexpr float kPavingY = 0.02f;
constexpr float kPlazaRingY = 0.025f;
constexpr float kAsphaltY = 0.03f;
constexpr float kMarkingY = 0.04f;

}  
