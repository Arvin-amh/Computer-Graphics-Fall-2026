#pragma once

#include <citylab/CityLab.h>

namespace team24 {

// Generates a crisp procedural signboard texture with bold uppercase ASCII text.
unsigned int createSignTexture(citylab::Context& ctx, const char* text, const unsigned char bgColor[3],
                               const unsigned char borderColor[3], const unsigned char textColor[3]);

// Draws a double-sided steel-framed rooftop signboard mounted on two support legs (base at y = 0).
void drawRooftopSign(unsigned int signTexture, float width, float height, float legHeight);

}  // namespace team24
