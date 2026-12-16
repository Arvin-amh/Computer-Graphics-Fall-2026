// Objects of our own that the hub repeats many times: one function draws one
// object in its own frame, and Layout.h holds where each copy goes.
// Every object stands on y = 0 at the origin.
#pragma once

#include "Palette.h"

namespace team23 {

// Standard ISO container sizes, in metres.
constexpr float kContainerWidth = 2.44f;
constexpr float kContainerHeight = 2.59f;
constexpr float kContainer40ft = 12.19f;
constexpr float kContainer20ft = 6.06f;

// Semi-trailer truck sizes.
constexpr float kTruckLength = 16.6f;  // from the trailer's rear doors to the front bumper
constexpr float kTruckWidth = 2.55f;
constexpr float kTrailerFloor = 1.25f;

// A shipping container; its length runs along z, the doors face +z.
void drawContainer(float length, const Rgb& colour);

// A semi-trailer truck. The origin is under the trailer's rear doors and the
// cab points to +z, so a truck backed into a dock needs only a translation.
void drawTruck(const Rgb& cab);

// A car, 4.4 m long, nose towards +z.
void drawCar(const Rgb& body);

// A 10 m yard floodlight mast with two lamp heads that face +z.
void drawFloodlight();

// A street tree, about 5 m tall.
void drawTree();

// A wrapped pallet of boxes, 1.2 x 1.0 m.
void drawPallet();

// One fence panel from x = 0 to x = length, with its post at x = 0.
void drawFenceSegment(float length);

}  // namespace team23
