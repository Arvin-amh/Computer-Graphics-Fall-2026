#include "Buildings.h"
#include "Dimensions.h"
#include "Furniture.h"
#include "HandShapes.h"

namespace team09 {
namespace {

using namespace dim;
using namespace palette;

constexpr float kHalfW = kRestHalfW;
constexpr float kFront = kRestHalfD;
constexpr float kHeight = kRestHeight;

constexpr float kAwningWidth = 14.0f;
constexpr float kAwningRise = 0.5f;
constexpr float kAwningDepth = 3.0f;
constexpr float kAwningHeight = 3.4f;
constexpr float kAwningTilt = 10.0f;

constexpr float kFinShear = 0.45f;  

void drawLeaningFins() {
    const GLfloat shear[16] = {
        1.0f, 0.0f, 0.0f, 0.0f,       // column x
        0.0f, 1.0f, kFinShear, 0.0f,  // column y
        0.0f, 0.0f, 1.0f, 0.0f,       // column z
        0.0f, 0.0f, 0.0f, 1.0f};      // column w
    for (int i = 0; i < 8; ++i) {
        glPushMatrix();
        glTranslatef(kHalfW + 0.35f, 0.0f, -7.4f + i * 1.8f);
        glMultMatrixf(shear);
        block(kOak, 0.0f, kHeight * 0.5f, 0.0f, 0.35f, kHeight, 0.18f);
        glPopMatrix();
    }
}

void drawButterflyRoof() {
    block(kWhite, 0.0f, kHeight + 0.08f, 0.0f, kHalfW * 2.0f + 0.9f, 0.16f, kFront * 2.0f + 0.9f);
    lamp(kWarmLight, 0.0f, kHeight + 0.08f, kFront + 0.47f, kHalfW * 2.0f + 0.9f, 0.08f, 0.04f);
    setColor(kCharcoal);
    for (float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * (kHalfW + 0.4f) * 0.5f, kHeight + 0.16f, 0.0f);
        glRotatef(-side * 90.0f, 0.0f, 1.0f, 0.0f);  // high edge outwards
        glScalef(kFront * 2.0f + 0.8f, 1.5f, kHalfW + 0.4f);
        drawWedge();
        glPopMatrix();
    }
}

void drawShell() {
    block(kOak, 0.0f, 0.04f, 0.0f, kHalfW * 2.0f, 0.08f, kFront * 2.0f);          // floor
    block(kCharcoal, 0.0f, 2.3f, -kFront + 0.15f, kHalfW * 2.0f, kHeight, 0.3f);  // back
    block(kCharcoal, -kHalfW + 0.15f, 2.3f, 0.0f, 0.3f, kHeight, kFront * 2.0f);  // west wall
    for (int i = -4; i <= 4; ++i)  // timber slats outside the west wall
        block(kOak, -kHalfW - 0.04f, 2.3f, i * 1.7f, 0.1f, kHeight, 0.5f);
    for (int i = 0; i <= 8; ++i)   // posts of the glass east side
        block(kCharcoal, kHalfW, 2.3f, -kFront + i * 2.0f, 0.12f, kHeight, 0.12f);
    for (float side : {-1.0f, 1.0f}) {  // glass front, either side of the door
        for (int i = 0; i <= 4; ++i)
            block(kCharcoal, side * (1.55f + i * 1.95f), 2.3f, kFront, 0.1f, kHeight, 0.14f);
        block(kStone, side * 5.5f, 0.2f, kFront, 8.0f, 0.4f, 0.2f);
    }
    block(kCharcoal, 0.0f, 3.9f, kFront, kHalfW * 2.0f, 1.4f, 0.24f);             // sign band
    for (int i = -3; i <= 3; ++i) lamp(kWarmLight, i * 0.55f, 3.9f, kFront + 0.14f, 0.3f, 0.5f, 0.04f);
}

// Wedge awning tilted about the edge that touches the wall.
// M = T(awning) * T(p) * Rx * T(-p) * S
void drawAwning() {
    const float pivotZ = -kAwningDepth * 0.5f;  // p = (0, 0, -d/2): the wall edge
    glPushMatrix();
    glTranslatef(0.0f, kAwningHeight, kFront + kAwningDepth * 0.5f);
    glTranslatef(0.0f, 0.0f, pivotZ);                    // T(p)
    glRotatef(kAwningTilt, 1.0f, 0.0f, 0.0f);            // R
    glTranslatef(0.0f, 0.0f, -pivotZ);                   // T(-p)
    setColor(kTeal);
    glScalef(kAwningWidth, kAwningRise, kAwningDepth);   // S
    drawWedge();
    glPopMatrix();
    for (int i = 0; i < 14; ++i)  // striped valance
        block(i % 2 ? kWhite : kTeal, -6.5f + i, 2.74f, kFront + 2.93f, 1.0f, 0.3f, 0.05f);
}

void drawTerrace() {
    block(kDeck, 0.0f, 0.05f, kFront + 4.5f, kHalfW * 2.0f, 0.06f, 9.0f);
    struct Table { float x, z, yaw; int chairs; };
    const Table tables[] = {{-6.2f, 3.4f, 15.0f, 4}, {-5.0f, 7.0f, 50.0f, 2},
                            {5.0f, 7.0f, -35.0f, 2}, {6.2f, 3.4f, 70.0f, 4}};
    for (const Table& t : tables) {
        glPushMatrix();
        glTranslatef(t.x, 0.08f, kFront + t.z);
        glRotatef(t.yaw, 0.0f, 1.0f, 0.0f);
        const Color& cloth = (&t - tables) % 2 ? kTeal : kCoral;
        drawTableSet(t.chairs, kCoral, &cloth);
        glPopMatrix();
    }
    block(kCharcoal, -9.1f, 0.35f, kFront + 4.5f, 0.6f, 0.6f, 8.0f);  // west planter only:
    block(kLeaf, -9.1f, 0.85f, kFront + 4.5f, 0.5f, 0.45f, 7.8f);       // the east side is the footpath
    for (int i = 0; i < 3; ++i)
        lamp(kWarmLight, -8.77f, 0.45f, kFront + 2.0f + i * 2.5f, 0.04f, 0.15f, 0.5f);
}

// dining room and kitchen
void drawBar() {
    block(kWalnut, 1.5f, 0.55f, kKitchenZ + 0.8f, 7.0f, 1.0f, 0.7f);
    block(kMarble, 1.5f, 1.09f, kKitchenZ + 0.8f, 7.2f, 0.08f, 0.9f);
    lamp(kAqua, 1.5f, 0.18f, kKitchenZ + 1.17f, 6.8f, 0.07f, 0.03f, 0.9f);
    for (int i = 0; i < 5; ++i) {  // stools
        const float x = -1.1f + i * 1.3f;
        post(kGold, x, 0.08f, kKitchenZ + 1.7f, 0.05f, 0.65f, 6);
        post(kTeal, x, 0.72f, kKitchenZ + 1.7f, 0.25f, 0.1f, 8);
    }
}

// Partition with a wide serving window and the kitchen doorway.
void drawPartition() {
    auto wall = [](float x0, float x1, float y0, float y1) {
        block(kSlate, (x0 + x1) * 0.5f, (y0 + y1) * 0.5f, kKitchenZ, x1 - x0, y1 - y0, 0.2f);
    };
    wall(-kHalfW, -6.8f, 0.0f, kHeight);
    wall(-6.8f, -5.2f, 2.5f, kHeight);  // above the door
    wall(-5.2f, -2.0f, 0.0f, kHeight);
    wall(-2.0f, 5.0f, 0.0f, 1.1f);      // below the window
    wall(-2.0f, 5.0f, 2.7f, kHeight);   // above the window
    wall(5.0f, kHalfW, 0.0f, kHeight);
    block(kGold, 1.5f, 2.68f, kKitchenZ, 7.0f, 0.08f, 0.3f);
}

void drawKitchen() {
    const float back = -kFront + 0.75f;
    block(kSteel, 1.0f, 0.5f, back, 7.0f, 0.95f, 0.8f);              // work counter
    for (float x : {-1.4f, -0.5f, 0.4f, 1.3f})                       // burners with pots
        block(kCharcoal, x, 1.0f, back, 0.55f, 0.05f, 0.55f);
    post(kCoral, -0.5f, 1.02f, back, 0.24f, 0.28f);
    post(kSteel, 1.3f, 1.02f, back, 0.2f, 0.22f);
    block(kSteel, 0.0f, 2.6f, back, 3.8f, 0.5f, 0.9f);               // hood
    block(kSteel, 0.0f, 3.6f, back - 0.2f, 0.7f, 1.6f, 0.4f);        // duct
    block(kCharcoal, 3.3f, 1.02f, back, 1.0f, 0.04f, 0.55f);         // sink
    block(kGold, 3.3f, 1.25f, back - 0.25f, 0.05f, 0.45f, 0.05f);    // tap
    block(kSteel, 8.2f, 1.1f, back, 1.4f, 2.2f, 0.8f);               // fridge
    block(kCharcoal, 8.2f, 1.1f, back + 0.42f, 0.03f, 2.1f, 0.02f);
    for (float y : {1.9f, 2.4f}) {                                   // shelves with jars
        block(kOak, 5.5f, y, back - 0.2f, 2.6f, 0.07f, 0.4f);
        for (int i = 0; i < 5; ++i) block(i % 2 ? kCoral : kSand, 4.5f + i * 0.5f, y + 0.18f, back - 0.2f, 0.22f, 0.28f, 0.22f);
    }
    glPushMatrix();
    glTranslatef(0.5f, 0.08f, -6.0f);
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f);  // the chef faces the stove
    drawPerson(kWhite);
    block(kWhite, 0.0f, 1.99f, 0.0f, 0.26f, 0.28f, 0.26f);  // chef's hat
    glPopMatrix();
}

void drawDiningRoom() {
    const Spot tables[] = {{-6.4f, 4.8f}, {-6.4f, 0.8f}, {-3.0f, 2.8f}, {3.0f, 2.8f}, {6.4f, 4.8f}, {6.4f, 0.8f}};
    for (const Spot& t : tables) {
        glPushMatrix();
        glTranslatef(t.x, 0.08f, t.z);
        glRotatef(45.0f, 0.0f, 1.0f, 0.0f);
        drawTableSet(4, kTeal);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(t.x, kHeight, t.z);
        drawPendant(1.7f);
        glPopMatrix();
    }
    block(kCoral, 0.0f, 0.09f, 3.5f, 2.0f, 0.02f, 8.5f);               // runner from the door
    block(kWalnut, -kHalfW + 0.36f, 1.9f, 2.0f, 0.1f, 2.6f, 7.0f);     // art wall
    for (int i = 0; i < 3; ++i)
        lamp(i == 1 ? kCoral : kAqua, -kHalfW + 0.45f, 2.0f, -0.2f + i * 2.2f, 0.06f, 1.2f, 1.4f, 0.4f);
}

// ceiling and lights 
void drawCeilingAndLights() {
    const float y = kHeight - 0.03f;
    setGlow(kWall, 0.16f);
    ceiling(kWall, -kHalfW + 0.3f, kHalfW, -kFront + 0.3f, kFront, y);
    setGlow(kWall, 0.0f);
    lamp(kWarmLight, -kHalfW + 0.36f, y - 0.12f, 0.0f, 0.04f, 0.06f, kFront * 2.0f - 0.8f, 0.9f);  // cove line, west
    lamp(kWarmLight, 0.0f, y - 0.12f, kKitchenZ + 0.13f, kHalfW * 2.0f - 0.8f, 0.06f, 0.04f, 0.9f);  // cove line, partition
    for (int i = -2; i <= 2; ++i)  // bright downlights over the kitchen counters
        lamp(kWhite, i * 3.2f + 1.0f, y - 0.02f, -6.0f, 0.5f, 0.04f, 0.5f, 0.9f);
    for (float z : {1.0f, 3.8f, 6.6f})  // downlights along the entrance runner
        lamp(kWarmLight, 0.0f, y - 0.02f, z, 0.4f, 0.04f, 0.4f, 0.8f);
}

} 

void drawRestaurant(const HotelLayout& layout) {
    glPushMatrix();
    enterRestaurant(layout);
    drawShell();
    drawButterflyRoof();
    drawLeaningFins();
    drawAwning();
    drawTerrace();
    glPopMatrix();
}

void drawRestaurantInterior(const HotelLayout& layout) {
    glPushMatrix();
    enterRestaurant(layout);
    drawDiningRoom();
    drawBar();
    drawPartition();
    drawKitchen();
    drawCeilingAndLights();
    glPopMatrix();
}

void drawRestaurantGlass(const HotelLayout& layout) {
    glPushMatrix();
    enterRestaurant(layout);
    for (float side : {-1.0f, 1.0f}) pane(side * 5.5f, 1.8f, kFront - 0.04f, 8.0f, 2.8f, 0.04f);
    pane(kHalfW - 0.04f, 2.3f, 0.0f, 0.04f, kHeight, kFront * 2.0f);
    glPopMatrix();
}

void drawVertexMarker(const HotelLayout&) {
    setColor({0.0f, 1.0f, 0.1f});
    glPushMatrix();
    glTranslatef(-20.0f, 3.8924f, 9.0868f);
    citylab::shapes::sphere(0.18f, 10, 8);
    glPopMatrix();
}

}  
