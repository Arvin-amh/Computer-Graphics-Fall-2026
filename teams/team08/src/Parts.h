#pragma once

// Reusable pieces: each function draws one object in its own local frame
// (standing on y = 0 at the origin, facing +z). The scene draws them many
// times with different transforms, from the instance data in Layout.h.

namespace team08 {

// A box of the given size, made by scaling a unit box: glScalef(w, h, d).
// Centred on the origin, like shapes::box.
void scaledBox(float width, float height, float depth);

// The car palette has this many colours (CarSlot::colour picks one).
constexpr int kCarColours = 6;

void drawTree();                  // about 6 m tall
void drawCar(int colour);         // 4.2 m long, nose towards +z
void drawTableSet();              // table, four chairs and a parasol
void drawLampPost();              // 5.5 m pole, arm reaching over +z
void drawPlanter();               // a square planter with a clipped bush

// One bay of a facade: two mullions and a glass pane, `width` wide and
// `height` tall. A shop bay also gets a coloured sign band (signColour >= 0).
void drawFacadeBay(float width, float height, int signColour);

// The entrance bay of the mall: a frame, a transom and two glass door
// leaves; the right leaf stands open by `openDegrees` about its hinge.
void drawEntranceBay(float width, float height, float openDegrees);

}  // namespace team08
