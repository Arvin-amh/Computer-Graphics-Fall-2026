#include "Fixtures.h"

#include "Geometry.h"

namespace team23 {

using namespace citylab;

namespace {

// A wheel with its axle along x, centred at (x, radius, z).
void wheel(float x, float z, float radius, float width) {
    glPushMatrix();
    glTranslatef(x, radius, z);
    glRotatef(90.0f, 0.0f, 0.0f, 1.0f);  // the cylinder's y axis becomes the axle (x)
    glTranslatef(0.0f, -width * 0.5f, 0.0f);
    shapes::cylinder(radius, width, 8);
    glPopMatrix();
}

}  // namespace

void drawContainer(float length, const Rgb& colour) {
    const float w = kContainerWidth, h = kContainerHeight;
    const float postSize = 0.16f;

    paint(colour);  // corrugated steel body
    glPushMatrix();
    glTranslatef(0.0f, h * 0.5f, 0.0f);
    scaledBox(w - 0.08f, h - 0.08f, length - 0.08f);
    glPopMatrix();

    paint(palette::darkSteel);  // the four corner posts
    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            glPushMatrix();
            glTranslatef(sx * (w - postSize) * 0.5f, h * 0.5f, sz * (length - postSize) * 0.5f);
            scaledBox(postSize, h, postSize);
            glPopMatrix();
        }
    }
    for (int sx = -1; sx <= 1; sx += 2) {  // the two top rails
        glPushMatrix();
        glTranslatef(sx * (w - postSize) * 0.5f, h - 0.07f, 0.0f);
        scaledBox(postSize, 0.14f, length);
        glPopMatrix();
    }
    paint(palette::steel);  // door locking bars
    for (int sx = -1; sx <= 1; sx += 2) {
        glPushMatrix();
        glTranslatef(sx * 0.45f, h * 0.5f, length * 0.5f + 0.01f);
        scaledBox(0.06f, h - 0.3f, 0.06f);
        glPopMatrix();
    }
}

void drawTruck(const Rgb& cab) {
    constexpr float trailerLength = 13.6f, trailerHeight = 2.7f;

    paint(palette::white);  // trailer box
    glPushMatrix();
    glTranslatef(0.0f, kTrailerFloor + trailerHeight * 0.5f, trailerLength * 0.5f);
    scaledBox(kTruckWidth, trailerHeight, trailerLength);
    glPopMatrix();

    paint(palette::brandBlue);  // company stripe along both sides
    glPushMatrix();
    glTranslatef(0.0f, kTrailerFloor + 1.0f, trailerLength * 0.5f);
    scaledBox(kTruckWidth + 0.02f, 0.45f, trailerLength - 0.6f);
    glPopMatrix();

    paint(palette::darkSteel);  // chassis under trailer and tractor
    glPushMatrix();
    glTranslatef(0.0f, 0.95f, 8.2f);
    scaledBox(1.1f, 0.3f, 15.6f);
    glPopMatrix();

    paint(cab);  // tractor cab
    glPushMatrix();
    glTranslatef(0.0f, 2.35f, 15.2f);
    scaledBox(kTruckWidth - 0.05f, 2.6f, 2.6f);
    glPopMatrix();

    paint(palette::darkGlass);  // windscreen
    glPushMatrix();
    glTranslatef(0.0f, 2.95f, 16.51f);
    scaledBox(2.2f, 1.0f, 0.04f);
    glPopMatrix();

    paint(palette::darkSteel);  // front bumper
    glPushMatrix();
    glTranslatef(0.0f, 0.85f, 16.5f);
    scaledBox(2.45f, 0.4f, 0.2f);
    glPopMatrix();

    paint(palette::rubber);  // wheels: three trailer axles, drive axle, steer axle
    const float axles[] = {1.6f, 2.9f, 4.2f, 12.6f, 15.4f};
    for (float z : axles) {
        wheel(-1.0f, z, 0.5f, 0.35f);
        wheel(1.0f, z, 0.5f, 0.35f);
    }
}

void drawCar(const Rgb& body) {
    paint(body);
    glPushMatrix();
    glTranslatef(0.0f, 0.6f, 0.0f);
    scaledBox(1.8f, 0.6f, 4.4f);
    glPopMatrix();

    paint(palette::darkGlass);  // glasshouse
    glPushMatrix();
    glTranslatef(0.0f, 1.15f, -0.25f);
    scaledBox(1.62f, 0.5f, 2.2f);
    glPopMatrix();

    paint(body);  // roof
    glPushMatrix();
    glTranslatef(0.0f, 1.42f, -0.25f);
    scaledBox(1.6f, 0.06f, 2.0f);
    glPopMatrix();

    paint(palette::rubber);
    for (int sz = -1; sz <= 1; sz += 2) {
        wheel(-0.82f, sz * 1.35f, 0.33f, 0.22f);
        wheel(0.82f, sz * 1.35f, 0.33f, 0.22f);
    }
}

void drawFloodlight() {
    constexpr float mastHeight = 10.0f;

    paint(palette::plinth);  // concrete footing
    glPushMatrix();
    glTranslatef(0.0f, 0.25f, 0.0f);
    scaledBox(0.7f, 0.5f, 0.7f);
    glPopMatrix();

    paint(palette::steel);  // mast
    shapes::cylinder(0.14f, mastHeight, 8);

    glPushMatrix();  // cross arm
    glTranslatef(0.0f, mastHeight, 0.0f);
    scaledBox(2.6f, 0.15f, 0.15f);
    glPopMatrix();

    paint(palette::darkSteel);  // two lamp heads tilted down towards +z
    for (int sx = -1; sx <= 1; sx += 2) {
        glPushMatrix();
        glTranslatef(sx * 1.05f, mastHeight - 0.15f, 0.15f);
        glRotatef(30.0f, 1.0f, 0.0f, 0.0f);  // tilt about x
        scaledBox(0.7f, 0.16f, 0.45f);
        glPopMatrix();
    }
}

void drawTree() {
    paint(palette::trunk);
    shapes::cylinder(0.18f, 2.4f, 6);

    paint(palette::leaves);
    glPushMatrix();
    glTranslatef(0.0f, 3.4f, 0.0f);
    glScalef(1.0f, 1.15f, 1.0f);
    shapes::sphere(1.6f, 8, 6);
    glPopMatrix();

    paint(palette::leavesLight);
    glPushMatrix();
    glTranslatef(0.5f, 4.5f, 0.3f);
    shapes::sphere(1.0f, 6, 5);
    glPopMatrix();
}

void drawPallet() {
    paint(palette::palletWood);
    for (int i = -1; i <= 1; ++i) {  // three runners
        glPushMatrix();
        glTranslatef(i * 0.5f, 0.05f, 0.0f);
        scaledBox(0.12f, 0.1f, 1.0f);
        glPopMatrix();
    }
    glPushMatrix();  // deck
    glTranslatef(0.0f, 0.13f, 0.0f);
    scaledBox(1.2f, 0.05f, 1.0f);
    glPopMatrix();

    paint(palette::cardboard);  // boxes
    glPushMatrix();
    glTranslatef(0.0f, 0.65f, 0.0f);
    scaledBox(1.1f, 1.0f, 0.92f);
    glPopMatrix();

    paint(palette::wrapFilm);  // stretch-wrap band
    glPushMatrix();
    glTranslatef(0.0f, 0.75f, 0.0f);
    scaledBox(1.12f, 0.5f, 0.94f);
    glPopMatrix();
}

void drawFenceSegment(float length) {
    constexpr float height = 2.2f;

    paint(palette::darkSteel);  // post
    glPushMatrix();
    glTranslatef(0.06f, height * 0.5f, 0.0f);
    scaledBox(0.12f, height, 0.12f);
    glPopMatrix();

    for (float y : {0.15f, height - 0.05f}) {  // bottom and top rails
        glPushMatrix();
        glTranslatef(length * 0.5f, y, 0.0f);
        scaledBox(length, 0.06f, 0.06f);
        glPopMatrix();
    }

    paint(palette::steel);  // mesh panel
    glPushMatrix();
    glTranslatef(length * 0.5f, height * 0.5f + 0.05f, 0.0f);
    scaledBox(length - 0.14f, height - 0.3f, 0.02f);
    glPopMatrix();
}

}  // namespace team23
