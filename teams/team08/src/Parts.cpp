#include "Parts.h"

#include <citylab/CityLab.h>

namespace team08 {

using namespace citylab;

namespace {
struct Rgb {
    float r, g, b;
};
void colour(const Rgb& c) { glColor3f(c.r, c.g, c.b); }

const Rgb kFrame{0.22f, 0.24f, 0.27f};
const Rgb kGlass{0.42f, 0.60f, 0.72f};
const Rgb kDoorGlass{0.55f, 0.72f, 0.80f};
const Rgb kSignColours[] = {{0.85f, 0.25f, 0.30f}, {0.20f, 0.55f, 0.80f}, {0.95f, 0.70f, 0.15f},
                            {0.30f, 0.65f, 0.40f}, {0.60f, 0.35f, 0.70f}, {0.95f, 0.50f, 0.20f}};
const Rgb kCarPaint[kCarColours] = {{0.80f, 0.12f, 0.12f}, {0.92f, 0.92f, 0.94f}, {0.12f, 0.14f, 0.18f},
                                      {0.15f, 0.35f, 0.70f}, {0.65f, 0.67f, 0.70f}, {0.95f, 0.75f, 0.20f}};

constexpr float kMullion = 0.24f;  // width of a facade mullion
}  // namespace

void scaledBox(float width, float height, float depth) {
    glPushMatrix();
    glScalef(width, height, depth);  // non-uniform scale of a unit box
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void drawTree() {
    glColor3f(0.42f, 0.30f, 0.20f);  // trunk
    shapes::cylinder(0.18f, 2.8f, 8);

    glColor3f(0.25f, 0.50f, 0.22f);  // main crown, stretched upwards
    glPushMatrix();
    glTranslatef(0.0f, 4.0f, 0.0f);
    glScalef(1.0f, 1.3f, 1.0f);
    shapes::sphere(1.7f, 9, 6);
    glPopMatrix();

    glColor3f(0.32f, 0.58f, 0.26f);  // smaller top crown, a little off-centre
    glPushMatrix();
    glTranslatef(0.3f, 5.6f, 0.2f);
    shapes::sphere(1.1f, 7, 5);
    glPopMatrix();
}

void drawCar(int colourIndex) {
    const Rgb& paint = kCarPaint[colourIndex % kCarColours];

    colour(paint);  // body
    glPushMatrix();
    glTranslatef(0.0f, 0.65f, 0.0f);
    scaledBox(1.8f, 0.7f, 4.2f);
    glPopMatrix();

    glColor3f(0.20f, 0.25f, 0.30f);  // cabin with dark windows
    glPushMatrix();
    glTranslatef(0.0f, 1.28f, -0.25f);
    scaledBox(1.6f, 0.56f, 2.2f);
    glPopMatrix();

    glColor3f(0.95f, 0.95f, 0.85f);  // headlights
    for (float side : {-0.6f, 0.6f}) {
        glPushMatrix();
        glTranslatef(side, 0.75f, 2.11f);
        scaledBox(0.35f, 0.15f, 0.04f);
        glPopMatrix();
    }

    glColor3f(0.08f, 0.08f, 0.08f);  // wheels: cylinders turned about z to lie along x
    const float wheelX = 0.8f, wheelZ = 1.35f, wheelRadius = 0.33f, wheelWidth = 0.24f;
    for (float sx : {-1.0f, 1.0f}) {
        for (float sz : {-1.0f, 1.0f}) {
            glPushMatrix();
            glTranslatef(sx * wheelX, wheelRadius, sz * wheelZ);
            glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
            glTranslatef(0.0f, -wheelWidth * 0.5f, 0.0f);
            shapes::cylinder(wheelRadius, wheelWidth, 10);
            glPopMatrix();
        }
    }
}

namespace {
void drawChair() {  // seat facing +z
    glColor3f(0.85f, 0.85f, 0.82f);
    glPushMatrix();
    glTranslatef(0.0f, 0.45f, 0.0f);
    scaledBox(0.45f, 0.05f, 0.45f);  // seat
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.0f, 0.72f, -0.21f);
    scaledBox(0.45f, 0.5f, 0.04f);  // back rest
    glPopMatrix();
    glColor3f(0.30f, 0.30f, 0.32f);
    glPushMatrix();
    glTranslatef(0.0f, 0.22f, 0.0f);
    scaledBox(0.06f, 0.44f, 0.06f);  // leg
    glPopMatrix();
}
}  // namespace

void drawTableSet() {
    glColor3f(0.30f, 0.30f, 0.32f);
    shapes::cylinder(0.05f, 0.72f, 8);  // table leg
    glColor3f(0.93f, 0.92f, 0.88f);
    glPushMatrix();
    glTranslatef(0.0f, 0.72f, 0.0f);
    shapes::cylinder(0.55f, 0.04f, 16);  // table top
    glPopMatrix();

    for (int k = 0; k < 4; ++k) {  // four chairs around the table, facing it
        glPushMatrix();
        glRotatef(90.0f * static_cast<float>(k), 0.0f, 1.0f, 0.0f);
        glTranslatef(0.0f, 0.0f, 0.85f);
        glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
        drawChair();
        glPopMatrix();
    }

    glColor3f(0.75f, 0.75f, 0.75f);
    shapes::cylinder(0.03f, 2.4f, 6);  // parasol pole
    glColor3f(0.90f, 0.35f, 0.25f);
    glPushMatrix();
    glTranslatef(0.0f, 2.05f, 0.0f);
    shapes::cone(1.4f, 0.5f, 12);  // parasol
    glPopMatrix();
}

void drawLampPost() {
    glColor3f(0.25f, 0.26f, 0.28f);
    shapes::cylinder(0.18f, 0.4f, 10);  // base
    shapes::cylinder(0.07f, 5.5f, 8);   // pole
    glPushMatrix();
    glTranslatef(0.0f, 5.4f, 0.6f);
    scaledBox(0.08f, 0.08f, 1.2f);  // arm
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.0f, 5.3f, 1.15f);
    scaledBox(0.35f, 0.12f, 0.55f);  // head
    glPopMatrix();
    glColor3f(1.0f, 0.95f, 0.75f);
    glPushMatrix();
    glTranslatef(0.0f, 5.23f, 1.15f);
    scaledBox(0.28f, 0.02f, 0.45f);  // lamp glass
    glPopMatrix();
}

void drawPlanter() {
    glColor3f(0.70f, 0.70f, 0.68f);
    glPushMatrix();
    glTranslatef(0.0f, 0.3f, 0.0f);
    scaledBox(1.2f, 0.6f, 1.2f);
    glPopMatrix();
    glColor3f(0.28f, 0.52f, 0.25f);
    glPushMatrix();
    glTranslatef(0.0f, 0.85f, 0.0f);
    glScalef(1.0f, 0.7f, 1.0f);
    shapes::sphere(0.55f, 8, 6);
    glPopMatrix();
}

void drawFacadeBay(float width, float height, int signColour) {
    colour(kFrame);  // mullions on both sides
    for (float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * (width - kMullion) * 0.5f, height * 0.5f, 0.15f);
        scaledBox(kMullion, height, 0.3f);
        glPopMatrix();
    }

    const float glassWidth = width - 2.0f * kMullion;
    if (signColour >= 0) {  // shop front: tall window and a sign band above it
        colour(kGlass);
        glPushMatrix();
        glTranslatef(0.0f, (height - 1.3f) * 0.5f, 0.05f);
        scaledBox(glassWidth, height - 1.3f, 0.08f);
        glPopMatrix();
        colour(kSignColours[signColour % 6]);
        glPushMatrix();
        glTranslatef(0.0f, height - 0.85f, 0.15f);
        scaledBox(glassWidth, 0.7f, 0.25f);
        glPopMatrix();
    } else {  // upper floors: curtain wall above the slab
        colour(kGlass);
        glPushMatrix();
        glTranslatef(0.0f, 0.6f + (height - 0.7f) * 0.5f, 0.05f);
        scaledBox(glassWidth, height - 0.7f, 0.08f);
        glPopMatrix();
        colour(kFrame);
        glPushMatrix();
        glTranslatef(0.0f, 0.6f + (height - 0.7f) * 0.55f, 0.12f);
        scaledBox(glassWidth, 0.1f, 0.12f);  // transom bar
        glPopMatrix();
    }
}

void drawEntranceBay(float width, float height, float openDegrees) {
    const float leafWidth = 1.4f, leafHeight = 2.5f, headerY = 2.75f;
    const float sideWidth = (width - 2.0f * kMullion - 2.0f * leafWidth) * 0.5f;

    colour(kFrame);
    for (float side : {-1.0f, 1.0f}) {  // mullions
        glPushMatrix();
        glTranslatef(side * (width - kMullion) * 0.5f, height * 0.5f, 0.15f);
        scaledBox(kMullion, height, 0.3f);
        glPopMatrix();
    }
    glPushMatrix();  // header above the doors
    glTranslatef(0.0f, headerY, 0.15f);
    scaledBox(width, 0.3f, 0.3f);
    glPopMatrix();

    colour(kGlass);
    glPushMatrix();  // transom glass
    glTranslatef(0.0f, (headerY + height) * 0.5f + 0.075f, 0.05f);
    scaledBox(width - 2.0f * kMullion, height - headerY - 0.15f, 0.08f);
    glPopMatrix();
    for (float side : {-1.0f, 1.0f}) {  // fixed side lights
        glPushMatrix();
        glTranslatef(side * (leafWidth + sideWidth * 0.5f), headerY * 0.5f, 0.05f);
        scaledBox(sideWidth, headerY - 0.15f, 0.08f);
        glPopMatrix();
    }

    colour(kDoorGlass);
    glPushMatrix();  // left leaf, closed
    glTranslatef(-leafWidth * 0.5f, leafHeight * 0.5f, 0.08f);
    scaledBox(leafWidth - 0.04f, leafHeight, 0.06f);
    glPopMatrix();

    // Right leaf, half open: it turns about its hinge on its right edge.
    // In the leaf's own frame (origin at its centre) the hinge is p = (w/2, 0, 0).
    glPushMatrix();
    glTranslatef(leafWidth * 0.5f, leafHeight * 0.5f, 0.08f);  // place the leaf centre
    glTranslatef(leafWidth * 0.5f, 0.0f, 0.0f);                 // T(p)
    glRotatef(openDegrees, 0.0f, 1.0f, 0.0f);                  // R
    glTranslatef(-leafWidth * 0.5f, 0.0f, 0.0f);                // T(-p)
    scaledBox(leafWidth - 0.04f, leafHeight, 0.06f);
    colour(kFrame);
    glTranslatef(-leafWidth * 0.35f, 0.0f, 0.06f);
    scaledBox(0.04f, 0.9f, 0.04f);  // handle bar
    glPopMatrix();
}

}  // namespace team08
