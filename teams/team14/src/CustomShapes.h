#pragma once

#include <vector>

#include <citylab/CityLab.h>

// Shapes that shapes:: does not have, modelled vertex by vertex with
// glBegin/glEnd. Every face is given counter-clockwise as seen from outside.
namespace team14 {

// A barrel-vault roof shell: a circular arc of the given span and rise in the
// xy plane, extruded along z from -length/2 to +length/2, `thickness` thick.
// The arc ends sit on y = 0. Closed: outer and inner skins, two end caps and
// two edge strips, 4 * segments + 2 faces (50 with 12 segments).
void vaultRoof(float span, float rise, float length, float thickness, int segments);

// The flat glass that fills the arch under a vault (a triangle fan in the
// z = 0 plane facing +z), for the gable ends of the hall.
void archInfill(float span, float rise, int segments);

// A flight of `steps` solid steps, `width` wide, standing on y = 0. The first
// riser is at z = 0 and the steps climb towards -z. Closed, 4 * steps + 2 faces.
void steppedPrism(int steps, float stepHeight, float stepDepth, float width);

// A wedge: a box whose top slopes from backHeight (at z = -length/2) to
// frontHeight (at z = +length/2). Six faces. Used for the starting blocks and
// the kiosk awning.
void wedgePrism(float width, float length, float backHeight, float frontHeight);

// One point of a profile in the (radius, height) half plane.
struct ProfilePoint {
    float r, y;
};

// A surface of revolution: the profile is turned about the y axis in `slices`
// steps, each vertex rotated by an Ry matrix computed here (bonus 4).
void revolvedSurface(const std::vector<ProfilePoint>& profile, int slices);

}  // namespace team14
