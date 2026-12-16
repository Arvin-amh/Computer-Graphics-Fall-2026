#include "Furniture.h"

#include "HandShapes.h"

namespace team09 {

using namespace palette;
namespace shapes = citylab::shapes;

void drawPerson(const Color& shirt) {
    for (float side : {-1.0f, 1.0f}) {
        block(kCharcoal, side * 0.11f, 0.42f, 0.0f, 0.17f, 0.84f, 0.2f);  // leg
        block(shirt, side * 0.30f, 1.15f, 0.0f, 0.11f, 0.62f, 0.14f);     // arm
    }
    block(shirt, 0.0f, 1.17f, 0.0f, 0.46f, 0.66f, 0.26f);                 // torso
    setColor(kSkin);
    glPushMatrix();
    glTranslatef(0.0f, 1.67f, 0.0f);
    shapes::sphere(0.17f, 8, 6);                                          // head
    glPopMatrix();
    block(kWalnut, 0.0f, 1.82f, -0.03f, 0.32f, 0.1f, 0.3f);               // hair
}

void drawPlant(float height) {
    post(kCharcoal, 0.0f, 0.0f, 0.0f, 0.3f, 0.55f);
    post(kWalnut, 0.0f, 0.55f, 0.0f, 0.05f, height * 0.5f, 6);
    setColor(kLeaf);
    for (int i = 0; i < 3; ++i) {  // three leaf blocks, each turned more
        glPushMatrix();
        glTranslatef(0.0f, 0.55f + height * (0.4f + 0.2f * i), 0.0f);
        glRotatef(30.0f * i, 0.0f, 1.0f, 0.0f);
        const float s = 0.8f - 0.18f * i;
        glScalef(s, height * 0.22f, s);
        shapes::box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
}

void drawSofa(const Color& fabric, float width) {
    block(kCharcoal, 0.0f, 0.08f, 0.0f, width, 0.16f, 0.85f);
    block(fabric, 0.0f, 0.32f, 0.04f, width, 0.32f, 0.88f);
    block(fabric, 0.0f, 0.72f, -0.34f, width, 0.52f, 0.2f);
    for (float side : {-1.0f, 1.0f})
        block(fabric, side * (width * 0.5f + 0.09f), 0.45f, 0.0f, 0.18f, 0.6f, 0.9f);
}

void drawChair(const Color& seat) {
    block(seat, 0.0f, 0.46f, 0.0f, 0.5f, 0.09f, 0.5f);
    block(seat, 0.0f, 0.82f, -0.22f, 0.5f, 0.62f, 0.07f);
    block(kCharcoal, -0.2f, 0.21f, 0.0f, 0.05f, 0.42f, 0.4f);
    block(kCharcoal, 0.2f, 0.21f, 0.0f, 0.05f, 0.42f, 0.4f);
}

void drawTableSet(int chairs, const Color& seat, const Color* parasol) {
    post(kGold, 0.0f, 0.0f, 0.0f, 0.06f, 0.72f, 6);
    post(kWhite, 0.0f, 0.72f, 0.0f, 0.62f, 0.07f, 12);
    block(kCoral, 0.0f, 0.89f, 0.0f, 0.1f, 0.2f, 0.1f);
    lamp(kWarmLight, 0.22f, 0.83f, 0.1f, 0.08f, 0.08f, 0.08f);
    if (parasol) {  // pole through the table and a revolved canopy
        post(kSteel, 0.0f, 0.79f, 0.0f, 0.035f, 1.75f, 6);
        setColor(*parasol);
        glPushMatrix();
        glTranslatef(0.0f, 2.15f, 0.0f);
        glScalef(1.5f, 1.0f, 1.5f);
        drawCanopy();
        glPopMatrix();
    }
    for (int i = 0; i < chairs; ++i) {
        glPushMatrix();
        glRotatef(i * 360.0f / chairs, 0.0f, 1.0f, 0.0f);  // turn, then step back
        glTranslatef(0.0f, 0.0f, -0.92f);
        drawChair(seat);
        glPopMatrix();
    }
}

void drawColumn(float height, float radius) {
    block(kCharcoal, 0.0f, 0.15f, 0.0f, radius * 2.8f, 0.3f, radius * 2.8f);
    post(kWhite, 0.0f, 0.3f, 0.0f, radius, height - 0.6f, 10);
    block(kGold, 0.0f, height - 0.2f, 0.0f, radius * 2.8f, 0.2f, radius * 2.8f);
    lamp(kWarmLight, 0.0f, height - 0.34f, 0.0f, radius * 2.4f, 0.06f, radius * 2.4f);
}

void drawPendant(float drop) {
    block(kCharcoal, 0.0f, -drop * 0.5f, 0.0f, 0.03f, drop, 0.03f);
    block(kGold, 0.0f, -drop, 0.0f, 0.45f, 0.12f, 0.45f);
    lamp(kWarmLight, 0.0f, -drop - 0.09f, 0.0f, 0.32f, 0.06f, 0.32f);
}

}  
