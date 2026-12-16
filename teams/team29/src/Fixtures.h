#pragma once

// Reusable objects of the recycling plant. Each one is defined once, in its
// own frame, and drawn many times with different transforms ("one geometry,
// many transforms"). Unless stated otherwise an object stands on y = 0,
// is centred on x and z, and faces +z.

#include "Palette.h"

namespace team29 {

// The material streams the plant separates; each has its colour code.
enum class Stream { Paper, Cardboard, Plastic, Glass, Metal, Organic, General };

Rgb streamColor(Stream stream);  // bins, skips and signs
Rgb baleColor(Stream stream);    // the pressed material itself

namespace fixtures {

// Sizes other parts of the plot need for stacking and for colliders.
inline constexpr float kBaleWidth = 1.1f, kBaleHeight = 0.8f, kBaleLength = 1.5f;
inline constexpr float kSkipLength = 6.0f, kSkipWidth = 2.4f, kSkipHeight = 1.9f;
inline constexpr float kTruckLength = 9.4f, kTruckWidth = 2.5f, kTruckHeight = 3.7f;
inline constexpr float kTruckRearOverhang = 4.8f;  // from the truck's origin to its back

// 240-litre wheelie bin; the lid opens by lidOpenDegrees about its hinge.
void recyclingBin(Stream stream, float lidOpenDegrees);
// A pressed bale tied with wire straps, long side along z.
void bale(Stream stream);
// An open skip container, long side along x, filled with its stream.
void skipContainer(Stream stream);
// A framed window centred on the origin, on a wall whose surface is z = 0.
void window(float width, float height);
// A solar module on its stand, tilted towards +z about its lower edge.
void solarPanel();
// A tree drawn by a recursive branching rule (about 6 m tall).
void tree();
// Three chasing arrows in the x-y plane around the origin, facing +z.
// `radius` is the distance from the centre to the corners of the triangle.
void recyclingSymbol(const Rgb& color, float radius);
// A refuse truck, front towards +z.
void wasteTruck(const Rgb& bodyColor);
// A yellow safety bollard.
void bollard();

}  // namespace fixtures
}  // namespace team29
