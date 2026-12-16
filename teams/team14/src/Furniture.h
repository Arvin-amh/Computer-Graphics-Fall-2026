#pragma once

#include <citylab/CityLab.h>

// Reusable objects of our own. Each is defined once, in its own frame
// (standing on y = 0, facing +z), and drawn many times with different
// transforms from the layout data.
namespace team14 {

// A sun lounger, 2 m long along z; the backrest is at the -z end and is
// raised by backrestDeg about its hinge.
void sunLounger(float backrestDeg);

// A beach umbrella with a weighted base, about 2.6 m high.
void beachUmbrella();

// A palm tree, about 6.5 m high, with a slightly curved trunk and drooping fronds.
void palmTree();

// A swimming starting block: a sloped wedge on a pedestal; the swimmer dives towards +z.
void startingBlock();

// One spectator seat, facing +z.
void spectatorSeat();

// A window bay: a dark frame around a glass pane, in the z = 0 plane.
void windowBay(float width, float height);

// A small round café table with two stools.
void cafeTable();

// A tree drawn by recursion: every branch draws three smaller branches in
// its own frame (bonus 3). depth 0 draws only leaves.
void branchingTree(int depth);

}  // namespace team14
