#pragma once

// team11 - our own small objects. Each one is a function that draws it in its
// own local frame, standing on y = 0 at the origin; the plan decides how many
// copies there are and where (phase 1, section 4: one geometry, many
// transformations). The city's ready-made props (benches, flower beds) are
// used only to complete the surroundings.

#include "Common.h"

namespace team11 {

enum class TreeKind { Broadleaf, Conifer };

void drawTree(TreeKind kind);                // trunk and leaves, about 5 m tall
void drawRecursiveTree(const Rgb& leaves);   // branches that carry branches (bonus: recursion), about 7 m tall
void drawLampPost();                         // a 5.5 m post with an arm that leans out towards +x
void drawFlagPole(const Rgb& top, const Rgb& bottom);  // a 9 m pole with a two-colour flag towards +x
void drawColumn(float height, float radius); // base, shaft and capital
void drawModelBoard(const Rgb& panel);       // a board on two posts, facing +z
void drawStanchion();                        // a rope post (0.9 m)
void drawRope(float length);                 // a rope along +x, hanging at stanchion height, starts at the origin
void drawTyreStack(int tyres);               // black tyres piled on each other
void drawPottedPlant();                      // a pot with two cones of leaves

constexpr float kLampHeight = 5.5f;
constexpr float kLampReach = 1.4f;
constexpr float kFlagPoleHeight = 9.0f;
constexpr float kStanchionHeight = 0.9f;

}  // namespace team11
