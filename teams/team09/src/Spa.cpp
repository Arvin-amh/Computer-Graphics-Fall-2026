#include "Buildings.h"
#include "Dimensions.h"
#include "Furniture.h"

namespace team09 {
namespace {

using namespace dim;
using namespace palette;
namespace shapes = citylab::shapes;

constexpr float kHalfW = kSpaHalfW;
constexpr float kFront = kSpaHalfD;
constexpr float kHeight = kSpaHeight;

void drawShell() {
    block(kMarble, 0.0f, 0.04f, 0.0f, kHalfW * 2.0f, 0.08f, kFront * 2.0f);
    block(kWall, 0.0f, 2.0f, -kFront + 0.15f, kHalfW * 2.0f, kHeight, 0.3f);
    for (float side : {-1.0f, 1.0f}) {
        block(kWall, side * (kHalfW - 0.15f), 2.0f, 0.0f, 0.3f, kHeight, kFront * 2.0f);
        for (int i = 0; i <= 3; ++i)
            block(kCharcoal, side * (1.55f + i * 2.45f), 2.0f, kFront, 0.1f, kHeight, 0.14f);
    }
    block(kCharcoal, 0.0f, 3.55f, kFront, kHalfW * 2.0f, 0.9f, 0.2f);

    // Roof slab that reaches far out to the pool, with a light line.
    block(kWhite, -0.6f, kHeight + 0.2f, 0.6f, kHalfW * 2.0f + 1.4f, 0.4f, kFront * 2.0f + 1.6f);
    lamp(kAqua, -0.6f, kHeight + 0.2f, kFront + 1.42f, kHalfW * 2.0f + 1.4f, 0.1f, 0.04f, 0.9f);
    // Upper box, shifted to one side, wrapped in vertical timber louvres.
    block(kCharcoal, -2.5f, kHeight + 1.6f, -0.8f, 10.0f, 2.4f, 6.4f);
    for (int i = 0; i < 17; ++i)
        block(kOak, -7.2f + i * 0.59f, kHeight + 1.6f, 2.55f, 0.16f, 2.4f, 0.3f);
    block(kWhite, -2.5f, kHeight + 2.95f, -0.4f, 11.2f, 0.3f, 7.6f);
    for (int i = 0; i < 3; ++i) {  // roof garden on the free part
        glPushMatrix();
        glTranslatef(4.0f + i * 2.0f, kHeight + 0.4f, -1.5f + i * 1.2f);
        drawPlant(1.4f);
        glPopMatrix();
    }
}

// a massage bed with a head roll and a folded towel.
void drawMassageBed() {
    block(kOak, 0.0f, 0.3f, 0.0f, 0.8f, 0.6f, 1.7f);
    block(kWhite, 0.0f, 0.68f, 0.0f, 0.95f, 0.16f, 2.1f);
    block(kSand, 0.0f, 0.82f, -0.85f, 0.6f, 0.14f, 0.3f);
    block(kTeal, 0.0f, 0.79f, 0.55f, 0.97f, 0.07f, 0.6f);
}

void drawSpaRoom() {
    for (int i = 0; i < 3; ++i) {
        glPushMatrix();
        glTranslatef(-7.2f + i * 2.4f, 0.08f, 0.8f);
        glRotatef((i - 1) * 8.0f, 0.0f, 1.0f, 0.0f);
        drawMassageBed();
        glPopMatrix();
    }
    block(kOak, -6.7f, 1.4f, -3.4f, 3.8f, 2.7f, 2.4f);                  // sauna cabin
    lamp(kWarmLight, -6.7f, 1.2f, -2.17f, 1.0f, 2.0f, 0.04f, 0.6f);
    for (int i = 0; i < 7; ++i) block(kWalnut, -8.3f + i * 0.55f, 1.4f, -2.17f + (i == 3 ? 0.0f : 0.02f), 0.06f, 2.7f, i == 3 ? 0.0f : 0.03f);
    post(kStone, -2.4f, 0.08f, -2.8f, 1.5f, 0.55f, 16);                 // hot tub
    setGlow(kAqua, 0.45f);
    post(kAqua, -2.4f, 0.55f, -2.8f, 1.3f, 0.1f, 16);
    setGlow(kAqua, 0.0f);
    for (int i = 0; i < 6; ++i) {  // candles on a circle
        glPushMatrix();
        glTranslatef(-2.4f, 0.63f, -2.8f);
        glRotatef(i * 60.0f, 0.0f, 1.0f, 0.0f);
        lamp(kWarmLight, 1.4f, 0.1f, 0.0f, 0.1f, 0.2f, 0.1f, 0.9f);
        glPopMatrix();
    }
}

void drawTreadmill() {
    block(kCharcoal, 0.0f, 0.18f, 0.0f, 0.8f, 0.2f, 1.9f);
    block(kSlate, 0.0f, 0.29f, 0.1f, 0.55f, 0.03f, 1.6f);
    for (float side : {-1.0f, 1.0f}) {
        block(kSteel, side * 0.36f, 0.8f, -0.8f, 0.07f, 1.2f, 0.07f);
        block(kSteel, side * 0.36f, 1.15f, -0.45f, 0.06f, 0.06f, 0.7f);
    }
    block(kCharcoal, 0.0f, 1.45f, -0.82f, 0.7f, 0.35f, 0.12f);
    lamp(kAqua, 0.0f, 1.46f, -0.75f, 0.4f, 0.2f, 0.02f);
}

void drawBike() {
    block(kCharcoal, 0.0f, 0.06f, 0.0f, 0.55f, 0.1f, 1.3f);
    setColor(kCoral);
    glPushMatrix();  // flywheel: a torus turned upright
    glTranslatef(0.0f, 0.45f, -0.35f);
    glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
    shapes::torus(0.28f, 0.07f, 12, 5);
    glPopMatrix();
    glPushMatrix();  // slanted frame, turned about x
    glTranslatef(0.0f, 0.55f, 0.05f);
    glRotatef(35.0f, 1.0f, 0.0f, 0.0f);
    block(kSteel, 0.0f, 0.0f, 0.0f, 0.09f, 0.09f, 0.9f);
    glPopMatrix();
    block(kSteel, 0.0f, 0.6f, 0.35f, 0.08f, 0.8f, 0.08f);
    block(kCharcoal, 0.0f, 1.02f, 0.38f, 0.28f, 0.08f, 0.38f);   // saddle
    block(kSteel, 0.0f, 0.85f, -0.4f, 0.07f, 0.7f, 0.07f);
    block(kCharcoal, 0.0f, 1.2f, -0.4f, 0.55f, 0.06f, 0.06f);    // handle bar
}

void drawDumbbell() {
    block(kSteel, 0.0f, 0.0f, 0.0f, 0.07f, 0.07f, 0.4f);
    for (float z : {-0.17f, 0.17f}) block(kCharcoal, 0.0f, 0.0f, z, 0.2f, 0.2f, 0.09f);
}

void drawGym() {
    block(kCharcoal, 4.6f, 0.09f, 0.0f, 8.4f, 0.02f, 9.2f);               // rubber floor
    block(kGlassLight, 4.5f, 1.9f, -kFront + 0.33f, 7.6f, 2.6f, 0.05f);   // mirror
    for (int i = 0; i < 2; ++i) {
        glPushMatrix();
        glTranslatef(2.2f + i * 1.5f, 0.08f, 1.6f);
        glRotatef(180.0f, 0.0f, 1.0f, 0.0f);  // face the windows
        drawTreadmill();
        glPopMatrix();
        glPushMatrix();
        glTranslatef(5.8f + i * 1.3f, 0.08f, 1.6f);
        glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
        drawBike();
        glPopMatrix();
    }
    block(kSteel, 3.0f, 0.45f, -4.0f, 3.0f, 0.1f, 0.5f);                  // dumbbell rack
    for (float x : {1.6f, 4.4f}) block(kSteel, x, 0.25f, -4.0f, 0.1f, 0.4f, 0.4f);
    for (int i = 0; i < 6; ++i) {
        glPushMatrix();
        glTranslatef(1.8f + i * 0.48f, 0.61f, -4.0f);
        glScalef(0.8f + i * 0.08f, 0.8f + i * 0.08f, 1.0f);  // heavier to the right
        drawDumbbell();
        glPopMatrix();
    }
    block(kCoral, 6.8f, 0.5f, -2.6f, 0.5f, 0.14f, 1.5f);                  // weight bench
    block(kCharcoal, 6.8f, 0.22f, -2.6f, 0.35f, 0.44f, 1.1f);
    block(kSteel, 6.8f, 1.05f, -3.25f, 1.8f, 0.05f, 0.05f);               // barbell
    for (float x : {6.0f, 7.6f}) block(kCharcoal, x, 1.05f, -3.25f, 0.1f, 0.5f, 0.5f);
}

}  

void drawSpa(const HotelLayout& layout) {
    glPushMatrix();
    enterSpa(layout);
    drawShell();
    glPopMatrix();
}

void drawSpaInterior(const HotelLayout& layout) {
    glPushMatrix();
    enterSpa(layout);
    block(kOak, 0.0f, 2.0f, -1.5f, 0.2f, kHeight, 6.7f);  // divider between spa and gym
    drawSpaRoom();
    drawGym();
    for (float x : {-4.5f, 4.5f}) lamp(kWarmLight, x, kHeight - 0.1f, 0.0f, 5.0f, 0.05f, 0.3f);
    // Ceiling under the roof slab 
    setGlow(kWall, 0.16f);
    ceiling(kWall, -kHalfW + 0.3f, kHalfW - 0.3f, -kFront + 0.3f, kFront, kHeight - 0.06f);
    setGlow(kWall, 0.0f);
    glPopMatrix();
}

void drawSpaGlass(const HotelLayout& layout) {
    glPushMatrix();
    enterSpa(layout);
    for (float side : {-1.0f, 1.0f}) pane(side * 5.2f, 1.55f, kFront - 0.04f, 7.3f, 3.1f, 0.04f);
    glPopMatrix();
}

} 
