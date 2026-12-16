#pragma once

namespace team22::planting {
constexpr float minValue(float a, float b) { return a < b ? a : b; }
constexpr float maxValue(float a, float b) { return a > b ? a : b; }
struct Layout {
    bool alongZ;
    float length;
    float breadth;
    float spacing;
    float radius;
};
constexpr Layout makeLayout(float w, float d) {
    if (w <= .25f || d <= .25f) return {false, 0.f, 0.f, 0.f, 0.f};
    constexpr float rimClearance = .12f;
    const float length = maxValue(w, d) - 2 * rimClearance;
    const float breadth = minValue(w, d) - 2 * rimClearance;
    const float spacing = length * .30f;
    const float radius = minValue(minValue(spacing * .48f, breadth * .43f),
                                  length * .5f - spacing);
    return {d > w, length, breadth, spacing, radius};
}
static_assert(makeLayout(.20f, 1.f).radius == 0.f, "Reject undersized beds");
constexpr bool fits(const Layout& l) {
    return l.radius > 0.f && 2.f * l.radius < l.spacing
        && l.spacing + l.radius <= l.length * .5f
        && l.radius <= l.breadth * .5f;
}
static_assert(fits(makeLayout(1.14f, 2.65f)), "Walkway bed clearance");
static_assert(fits(makeLayout(2.25f, 1.12f)), "Entry bed clearance");
static_assert(fits(makeLayout(1.75f, .72f)), "Terrace bed clearance");
static_assert(makeLayout(1.14f, 2.65f).alongZ, "Walkway beds run along Z");
static_assert(!makeLayout(2.25f, 1.12f).alongZ, "Entry beds run along X");
static_assert(!makeLayout(1.75f, .72f).alongZ, "Terrace beds run along X");
}
