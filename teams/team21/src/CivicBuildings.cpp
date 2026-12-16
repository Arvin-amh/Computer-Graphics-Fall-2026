#include "CivicBuildings.h"
#include "Geometry.h"
#include "Palace.h"

namespace team21 {
namespace {

constexpr float pavilionX = 25.0f;
constexpr float pavilionZ = 27.0f;
constexpr Color cedar{0.42f, 0.26f, 0.17f};
constexpr Color copper{0.27f, 0.43f, 0.41f};

void museumLid() {
    // Chamfer the front edge of the display lid in its own coordinates.
    color(copper);
    glBegin(GL_QUADS);
    glNormal3f(0, 0, -1);
    glVertex3f(-1, -0.10f, -0.5f); glVertex3f(-1, 0.10f, -0.5f);
    glVertex3f(1, 0.10f, -0.5f); glVertex3f(1, -0.10f, -0.5f);
    glNormal3f(0, 1, 0);
    glVertex3f(-1, 0.10f, 0.35f); glVertex3f(1, 0.10f, 0.35f);
    glVertex3f(1, 0.10f, -0.5f); glVertex3f(-1, 0.10f, -0.5f);
    glNormal3f(0, 0.5f, 1);
    glVertex3f(-1, -0.10f, 0.5f); glVertex3f(1, -0.10f, 0.5f);
    glVertex3f(1, 0.10f, 0.35f); glVertex3f(-1, 0.10f, 0.35f);
    glNormal3f(0, -1, 0);
    glVertex3f(-1, -0.10f, -0.5f); glVertex3f(1, -0.10f, -0.5f);
    glVertex3f(1, -0.10f, 0.5f); glVertex3f(-1, -0.10f, 0.5f);
    glNormal3f(1, 0, 0);
    glVertex3f(1, -0.10f, -0.5f); glVertex3f(1, 0.10f, -0.5f);
    glVertex3f(1, 0.10f, 0.35f); glVertex3f(1, -0.10f, 0.5f);
    glNormal3f(-1, 0, 0);
    glVertex3f(-1, -0.10f, 0.5f); glVertex3f(-1, 0.10f, 0.35f);
    glVertex3f(-1, 0.10f, -0.5f); glVertex3f(-1, -0.10f, -0.5f);
    glEnd();
    box(0.0f, 0.111f, -0.07f, 1.77f, 0.026f, 0.66f, metal);
    box(0.0f, 0.131f, -0.08f, 1.56f, 0.024f, 0.51f, trim);
    // Add decorative wooden panels to the display lid.
    for (float x : {-0.41f, 0.0f, 0.41f}) {
        box(x, 0.149f, -0.05f, 0.23f, 0.016f, 0.29f, cedar);
    }
}

void outdoorDisplay() {
    box(0, 0.12f, 0, 2.45f, 0.24f, 1.6f, baseStone);
    scaledBox(0, 0.52f, 0, 1.55f, 0.8f, 0.78f, stone);
    box(0, 0.98f, 0.37f, 1.52f, 0.14f, 0.21f, metal);
    for (float x : {-0.57f, 0.57f}) {
        box(x, 1.17f, -0.21f, 0.105f, 0.54f, 0.105f, metal);
    }
    // Rotate the display lid around its rear hinge.
    glPushMatrix();
    glTranslatef(0, 1.13f, 0);
    constexpr float hingeZ = 0.5f;
    glTranslatef(0, 0, hingeZ);  // T(p)
    glRotatef(30, 1, 0, 0);     // R
    glTranslatef(0, 0, -hingeZ); // T(-p)
    museumLid();
    glPopMatrix();
}

void serviceDoor() {
    // Apply the door rotation around its side hinge.
    glPushMatrix();
    glTranslatef(0.50f, 0, 0.17f);
    constexpr float hingeX = 0.5f;
    glTranslatef(hingeX, 0, 0);  // T(p)
    glRotatef(35, 0, 1, 0);      // R
    glTranslatef(-hingeX, 0, 0); // T(-p)
    box(0, 1.14f, 0, 1, 2.28f, 0.10f, cedar);
    box(0, 1.37f, 0.062f, 0.71f, 1.05f, 0.036f, glass);
    box(-0.31f, 1.05f, 0.09f, 0.18f, 0.065f, 0.067f, trim);
    glPopMatrix();
}

constexpr Color zinc{0.42f, 0.46f, 0.50f};
constexpr Color roofJoint{0.29f, 0.33f, 0.35f};
constexpr float wallTop = 6.56f;
constexpr float roofRise = 1.55f;

void pavilionRoof() {
    glPushMatrix();
    glTranslatef(0, wallTop + 0.22f, 0);
    glRotatef(90, 0, 1, 0);
    color(zinc);
    citylab::shapes::gableRoof(9.68f, roofRise, 14.62f);
    glPopMatrix();

    // Standing seams follow the same zinc roof profile as the palace wings.
    constexpr float eave = wallTop + 0.22f;
    color(roofJoint);
    glNormal3f(0, 1, 0);
    glBegin(GL_QUADS);
    // Apply the door rotation around its side hinge.
    for (int seam = -8; seam <= 8; ++seam) {
        const float x = 0.82f * seam;
        glVertex3f(x - 0.031f, eave + 0.075f, 4.82f);
        glVertex3f(x + 0.031f, eave + 0.075f, 4.82f);
        glVertex3f(x + 0.031f, eave + roofRise + 0.075f, 0);
        glVertex3f(x - 0.031f, eave + roofRise + 0.075f, 0);
        glVertex3f(x - 0.031f, eave + roofRise + 0.075f, 0);
        glVertex3f(x + 0.031f, eave + roofRise + 0.075f, 0);
        glVertex3f(x + 0.031f, eave + 0.075f, -4.82f);
        glVertex3f(x - 0.031f, eave + 0.075f, -4.82f);
    }
    glEnd();
    box(0, eave + roofRise, 0, 14.65f, 0.16f, 0.22f, zinc);
}

void museumLantern() {
    box(0, 8.29f, 0, 3.13f, 0.58f, 2.67f, baseStone);
    box(0, 9.16f, 0, 2.68f, 1.49f, 2.26f, stone);
    for (float side : {-1.0f, 1.0f}) {
        for (float x : {-0.68f, 0.0f, 0.68f}) {
            drawStoneOpening(x, 8.61f, side * 1.16f, side > 0 ? 0.0f : 180.0f, 0.39f, 0.49f);
        }
        drawStoneOpening(side * 1.37f, 8.61f, 0, side * 90, 0.58f, 0.49f);
    }
    box(0, 9.88f, 0, 2.92f, 0.19f, 2.48f, trim);
    glPushMatrix();
    glTranslatef(0, 9.97f, 0);
    color(copper);
    citylab::shapes::gableRoof(3.08f, 1.06f, 2.68f);
    glPopMatrix();
    box(0, 11.10f, 0, 0.14f, 0.19f, 0.14f, baseStone);
}

void servicesPediment() {
    box(0, 7.34f, 3.89f, 4.02f, 1.35f, 2.49f, stone);
    drawStoneOpening(0, 6.84f, 5.17f, 0, 0.66f, 0.59f);
    scaledBox(0, 8.05f, 3.88f, 4.27f, 0.19f, 2.61f, trim);
    glPushMatrix();
    glTranslatef(0, 8.10f, 3.92f);
    color(zinc);
    citylab::shapes::gableRoof(4.44f, 1.16f, 2.83f);
    glPopMatrix();
    for (float side : {-1.0f, 1.0f}) {
        box(side * 2.0f, 8.18f, 5.04f, 0.29f, 0.32f, 0.27f, trim);
    }
}

void entranceCanopy(Color accent) {
    // In canopy-local coordinates the drip edge falls toward the square.
    constexpr float slope = -0.31f;
    // Define a shear transformation to create the canopy slope.
    constexpr GLfloat shear[] = {
        1, 0,     0, 0,
        0, 1,     0, 0,
        0, slope, 1, 0,
        0, 0,     0, 1,
    };
    glPushMatrix();
    glTranslatef(0, 3.93f, 5.38f);
    glMultMatrixf(shear);
    box(0, 0, 0, 3.88f, 0.19f, 1.82f, accent);
    box(0, 0.055f, 0.84f, 3.99f, 0.10f, 0.19f, zinc);
    glPopMatrix();
}

void entrance(bool museum, const Appearance& appearance) {
    const Color accent = museum ? copper : cedar;
    box(0, 3.43f, 4.47f, 4.05f, 6.25f, 1.15f, stone);
    drawStoneOpening(0, 0.31f, 5.065f, 0, 1.64f, 1.37f, true);
    drawStoneOpening(0, 4.39f, 5.065f, 0, 1.07f, 0.85f);
    for (float side : {-1.0f, 1.0f}) {
        box(side * 1.71f, 3.37f, 5.0f, 0.27f, 5.96f, 0.28f, trim);
        box(side * 1.71f, 5.94f, 5.16f, 0.44f, 0.23f, 0.37f, trim);
        glow(appearance, Accent::entranceLens);
        box(side * 1.77f, 2.72f, 5.21f, 0.20f, 0.44f, 0.20f, trim);
        glow(appearance, Accent::off);
    }
    box(0, 0.11f, 5.25f, 4.28f, 0.22f, 1.76f, baseStone);
    box(0, 0.22f, 4.99f, 3.72f, 0.26f, 1.26f, trim);
    entranceCanopy(accent);
    if (!museum) {
        glPushMatrix();
        glTranslatef(0, 0.34f, 5.10f);
        serviceDoor();
        glPopMatrix();
    }
}

void pavilion(float x, bool museum, const Appearance& appearance) {
    glPushMatrix();
    glTranslatef(x, 0, pavilionZ);
    box(0, 0.18f, 0, 14.43f, 0.36f, 9.43f, baseStone);
    glow(appearance, Accent::pavilionWall);
    scaledBox(0, 3.33f, 0, 14, 6.46f, 9, stone);
    glow(appearance, Accent::pavilionTrim);
    box(0, 3.42f, 0, 14.33f, 0.16f, 9.32f, trim);
    box(0, wallTop, 0, 14.52f, 0.25f, 9.58f, trim);
    glow(appearance, Accent::off);
    box(0, wallTop + 0.19f, 0, 14.62f, 0.16f, 9.68f, baseStone);

    for (float side : {-1.0f, 1.0f}) {
        for (float z : {-4.49f, 4.49f}) {
            box(side * 6.74f, 3.37f, z, 0.50f, 5.99f, 0.36f, trim);
            box(side * 6.74f, 0.62f, z, 0.69f, 0.32f, 0.51f, baseStone);
        }
        for (float y : {0.83f, 3.91f}) {
            drawStoneOpening(side * 4.57f, y, 4.535f, 0, 1.25f, 0.92f);
            drawStoneOpening(side * 4.50f, y, -4.535f, 180, 1.14f, 0.92f);
            for (float z : {-2.17f, 2.17f}) {
                drawStoneOpening(side * 7.035f, y, z, side * 90, 1.06f, 0.92f);
            }
        }
        for (float y : {0.77f, 2.04f, 3.86f, 5.13f}) {
            box(side * 6.74f, y, 4.70f, 0.68f, 0.15f, 0.13f, baseStone);
        }
    }
    pavilionRoof();
    entrance(museum, appearance);
    if (museum) museumLantern();
    else servicesPediment();
    glPopMatrix();
}

}  // namespace

void drawCivicBuildings(const Appearance& appearance) {
    glPushAttrib(GL_ENABLE_BIT | GL_POLYGON_BIT);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    pavilion(-pavilionX, true, appearance);
    pavilion(pavilionX, false, appearance);
    glPopAttrib();

    glPushMatrix();
    glTranslatef(-17, 0, 35.5f);
    outdoorDisplay();
    glPopMatrix();
}

void addCivicColliders(citylab::Context& ctx) {
    // Register collision boundaries for both pavilion buildings.
    for (float x : {-pavilionX, pavilionX}) {
        ctx.addCollider({x - 7, 0, pavilionZ - 4.5f}, {x + 7, 8.35f, pavilionZ + 4.54f});
    }
    for (float x : {-pavilionX, pavilionX}) {
        ctx.addCollider({x - 2.0f, 0, pavilionZ + 4.5f}, {x + 2.0f, 6.55f, pavilionZ + 5.05f});
    }
    ctx.addCollider({-18.25f, 0, 34.7f}, {-15.75f, 1.5f, 36.3f});
    ctx.addCollider({25, 0, 32.05f}, {26.1f, 2.62f, 32.95f});
}

}  // namespace team21
