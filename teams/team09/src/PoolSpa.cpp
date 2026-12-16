#include "Buildings.h"
#include "Furniture.h"

namespace team09 {
namespace {

using namespace palette;
namespace shapes = citylab::shapes;

constexpr float kPoolDepth = 1.6f;
constexpr float kWaterLevel = -0.22f;
constexpr float kShutterAngle = 65.0f;

void drawLadder() {
    for (float x : {-0.3f, 0.3f}) {
        post(kSteel, x, -1.2f, 0.0f, 0.04f, 2.1f);
        block(kSteel, x, 0.9f, 0.25f, 0.08f, 0.08f, 0.55f);
    }
    for (int i = 0; i < 4; ++i) block(kSteel, 0.0f, -1.0f + i * 0.3f, 0.0f, 0.6f, 0.05f, 0.12f);
}

void drawBasin(const Area& pool) {
    const float hw = pool.w * 0.5f, hd = pool.d * 0.5f;
    block(kAqua, 0.0f, -kPoolDepth - 0.1f, 0.0f, pool.w, 0.2f, pool.d);
    for (float side : {-1.0f, 1.0f}) {
        block(kGlassLight, side * (hw + 0.1f), -kPoolDepth * 0.5f, 0.0f, 0.2f, kPoolDepth, pool.d + 0.4f);
        block(kGlassLight, 0.0f, -kPoolDepth * 0.5f, side * (hd + 0.1f), pool.w, kPoolDepth, 0.2f);
        block(kWhite, side * (hw + 0.2f), 0.09f, 0.0f, 0.4f, 0.14f, pool.d + 0.8f);  // coping
        block(kWhite, 0.0f, 0.09f, side * (hd + 0.2f), pool.w, 0.14f, 0.4f);
        for (int i = -2; i <= 2; ++i)                                                // underwater lamps
            lamp(kAqua, side * (hw - 0.02f), -0.9f, i * 2.0f, 0.04f, 0.2f, 0.5f, 1.0f);
    }
    for (int i = -2; i <= 2; ++i)
        block(kSolar, i * 2.4f, -kPoolDepth + 0.01f, 0.0f, 0.15f, 0.02f, pool.d - 1.6f);
    for (int i = 0; i < 4; ++i)  // entry steps
        block(kWhite, -hw + 1.0f, -0.4f - i * 0.4f, -hd + 0.25f + i * 0.45f, 2.0f, 0.12f, 0.5f);
    glPushMatrix();
    glTranslatef(hw - 0.15f, 0.0f, 2.0f);
    glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);
    drawLadder();
    glPopMatrix();
}

// Platform behind the pool with a board over the water
void drawDivingPlatform() {
    block(kWhite, 0.0f, 0.55f, -1.2f, 1.6f, 1.1f, 1.2f);
    for (int i = 0; i < 3; ++i)  // steps up from behind
        block(kStone, 0.0f, 0.14f + i * 0.14f, -2.65f + i * 0.35f, 1.2f, 0.28f + i * 0.28f, 0.35f);
    block(kTeal, 0.0f, 1.17f, 0.2f, 0.7f, 0.09f, 3.4f);   // spring board
    block(kWhite, 0.0f, 1.22f, 0.2f, 0.5f, 0.02f, 3.3f);
    for (float side : {-1.0f, 1.0f}) {
        block(kSteel, side * 0.75f, 2.05f, -1.2f, 0.06f, 0.06f, 1.2f);
        for (float z : {-1.75f, -0.65f}) block(kSteel, side * 0.75f, 1.58f, z, 0.06f, 0.95f, 0.06f);
    }
}

void drawStand(const Color& main) {
    block(kOak, 0.0f, 0.05f, 0.0f, 3.2f, 0.1f, 2.2f);
    block(main, 0.0f, 0.6f, 0.9f, 3.2f, 1.1f, 0.3f);                       // counter front
    block(kMarble, 0.0f, 1.18f, 0.95f, 3.4f, 0.08f, 0.5f);
    block(main, 0.0f, 1.45f, -1.0f, 3.2f, 2.8f, 0.2f);                     // back wall
    for (float side : {-1.0f, 1.0f}) {
        block(main, side * 1.55f, 0.6f, 0.0f, 0.12f, 1.1f, 1.8f);
        block(kWhite, side * 1.55f, 1.95f, 0.98f, 0.1f, 1.5f, 0.1f);
    }
    block(kWhite, 0.0f, 2.85f, 0.0f, 3.6f, 0.18f, 2.5f);                   // roof
    const float depth = 0.9f, pivotZ = -depth * 0.5f;                     // p: the roof edge
    glPushMatrix();
    glTranslatef(0.0f, 2.8f, 1.25f + depth * 0.5f);
    glTranslatef(0.0f, 0.0f, pivotZ);                                     // T(p)
    glRotatef(90.0f - kShutterAngle, 1.0f, 0.0f, 0.0f);                   // R
    glTranslatef(0.0f, 0.0f, -pivotZ);                                    // T(-p)
    for (int i = 0; i < 6; ++i)
        block(i % 2 ? kWhite : main, -1.5f + i * 0.6f, 0.0f, 0.0f, 0.6f, 0.06f, depth);
    glPopMatrix();
}

void drawTowelBooth() {
    drawStand(kTeal);
    for (float y : {1.3f, 1.8f}) {
        block(kOak, 0.0f, y, -0.75f, 2.8f, 0.06f, 0.35f);
        for (int i = 0; i < 6; ++i)
            block(i % 3 ? kWhite : kAqua, -1.15f + i * 0.46f, y + 0.12f, -0.75f, 0.36f, 0.18f, 0.28f);
    }
    for (int i = 0; i < 3; ++i) block(kWhite, 0.8f, 1.27f + i * 0.1f, 0.95f, 0.5f, 0.09f, 0.35f);
    lamp(kAqua, 0.0f, 2.45f, -0.86f, 1.4f, 0.3f, 0.04f);
}

void drawIceCreamStand() {
    drawStand(kCoral);
    const Color flavours[] = {{0.95f, 0.55f, 0.65f}, {0.55f, 0.35f, 0.2f}, {0.95f, 0.9f, 0.7f}, {0.5f, 0.8f, 0.55f}};
    for (int i = 0; i < 4; ++i) block(flavours[i], -1.05f + i * 0.5f, 1.28f, 0.9f, 0.38f, 0.12f, 0.35f);
    glPushMatrix();  // the seller stands inside, behind the counter
    glTranslatef(0.7f, 0.1f, 0.2f);
    drawPerson(kWhite);
    block(kCoral, 0.0f, 1.93f, 0.0f, 0.3f, 0.12f, 0.3f);  // cap
    glPopMatrix();
    glPushMatrix();  // giant cone sign on the roof
    glTranslatef(0.0f, 3.95f, 0.0f);
    setColor(kSand);
    glPushMatrix();
    glRotatef(180.0f, 1.0f, 0.0f, 0.0f);  // point down
    shapes::cone(0.42f, 1.0f, 10);
    glPopMatrix();
    for (int i = 0; i < 2; ++i) {
        setColor(flavours[i * 2]);
        glPushMatrix();
        glTranslatef(0.0f, 0.18f + i * 0.5f, 0.0f);
        shapes::sphere(0.44f - i * 0.08f, 10, 8);
        glPopMatrix();
    }
    glPopMatrix();
}

}  // namespace

void drawPoolArea(const HotelLayout& layout) {
    const Area& pool = layout.pool;
    glPushMatrix();
    glTranslatef(pool.x, 0.0f, pool.z);
    drawBasin(pool);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(pool.x, 0.0f, pool.z - pool.d * 0.5f);
    drawDivingPlatform();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(layout.towelBooth.x, 0.0f, layout.towelBooth.z);
    drawTowelBooth();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(layout.iceCream.x, 0.0f, layout.iceCream.z);
    drawIceCreamStand();
    glPopMatrix();
}

void drawPoolWater(const HotelLayout& layout) {
    glColor4f(0.12f, 0.65f, 0.88f, 0.52f);
    glPushMatrix();
    glTranslatef(layout.pool.x, kWaterLevel, layout.pool.z);
    shapes::plane(layout.pool.w, layout.pool.d);
    glPopMatrix();
}

}  // namespace team09
