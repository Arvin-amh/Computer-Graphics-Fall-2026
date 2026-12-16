#include "Props.h"

#include <cmath>

namespace team11 {

using namespace citylab;

// ---------------------------------------------------------------------------
// Trees
// ---------------------------------------------------------------------------
void drawTree(TreeKind kind) {
    if (kind == TreeKind::Broadleaf) {
        setColor(palette::kTrunk);
        shapes::cylinder(0.22f, 2.6f, 6, false);
        // Three balls of leaves. Each is a unit sphere stretched into an
        // ellipsoid by its own non-uniform scale (leaves only, never a parent).
        struct Blob {
            float x, y, z, rx, ry, rz;
        };
        static constexpr Blob kBlobs[3] = {
            {0.0f, 3.7f, 0.0f, 1.9f, 1.6f, 1.9f}, {0.9f, 3.0f, 0.5f, 1.3f, 1.1f, 1.3f}, {-0.8f, 3.2f, -0.4f, 1.4f, 1.2f, 1.4f}};
        setColor(palette::kLeafA);
        for (const Blob& b : kBlobs) {
            glPushMatrix();
            glTranslatef(b.x, b.y, b.z);
            glScalef(b.rx, b.ry, b.rz);
            shapes::sphere(1.0f, 5, 3);
            glPopMatrix();
        }
    } else {
        setColor(palette::kTrunk);
        shapes::cylinder(0.20f, 1.6f, 6, false);
        setColor(palette::kLeafB);
        for (int tier = 0; tier < 3; ++tier) {  // three cones, each smaller than the one below
            const float k = 1.0f - 0.25f * static_cast<float>(tier);
            glPushMatrix();
            glTranslatef(0.0f, 1.2f + 1.7f * static_cast<float>(tier), 0.0f);
            glScalef(1.9f * k, 2.8f * k, 1.9f * k);
            shapes::cone(1.0f, 1.0f, 8, false);
            glPopMatrix();
        }
    }
}

namespace {

constexpr int kBranchChildren = 2;
constexpr int kBranchDepth = 4;
constexpr float kBranchSpreadDegrees = 34.0f;
constexpr float kBranchShrink = 0.72f;

// One branch grows along +y from the origin of its own frame. Its children are
// drawn in the frame of its tip, each turned about y and then leaned out about
// z, so the whole crown comes from one rule applied at every level.
void drawBranch(float length, float radius, int depth, const Rgb& leaves) {
    setColor(palette::kTrunk);
    shapes::cylinder(radius, length, 4, false);
    if (depth == 0) {
        setColor(leaves);
        glPushMatrix();
        glTranslatef(0.0f, length - 0.3f, 0.0f);
        shapes::cone(0.7f, 1.2f, 5, false);
        glPopMatrix();
        return;
    }
    glPushMatrix();
    glTranslatef(0.0f, length, 0.0f);  // move to the tip: the children live in this frame
    for (int child = 0; child < kBranchChildren; ++child) {
        glPushMatrix();
        glRotatef(360.0f * static_cast<float>(child) / kBranchChildren + 40.0f * static_cast<float>(depth), 0.0f, 1.0f, 0.0f);
        glRotatef(kBranchSpreadDegrees, 0.0f, 0.0f, 1.0f);
        drawBranch(length * kBranchShrink, radius * 0.68f, depth - 1, leaves);
        glPopMatrix();
    }
    glPopMatrix();
}

}  // namespace

void drawRecursiveTree(const Rgb& leaves) { drawBranch(2.2f, 0.16f, kBranchDepth, leaves); }

// ---------------------------------------------------------------------------
// Street furniture
// ---------------------------------------------------------------------------
void drawLampPost() {
    setColor(palette::kDarkMetal);
    shapes::cylinder(0.20f, 0.35f, 8, true);  // foot
    setColor(palette::kSteel);
    shapes::cylinder(0.07f, kLampHeight - 0.2f, 8, false);  // pole
    glPushMatrix();
    glTranslatef(0.0f, kLampHeight - 0.2f, 0.0f);  // the top of the pole
    glRotatef(10.0f, 0.0f, 0.0f, 1.0f);            // Rz: the arm leans a little upwards
    scaledBox(0.5f * kLampReach, 0.0f, 0.0f, kLampReach, 0.07f, 0.07f);
    glTranslatef(kLampReach, -0.06f, 0.0f);        // the end of the arm
    setColor(palette::kDarkMetal);
    scaledBox(0.0f, 0.0f, 0.0f, 0.60f, 0.10f, 0.28f);  // lamp housing
    setColor({0.98f, 0.95f, 0.80f});
    scaledBox(0.0f, -0.06f, 0.0f, 0.50f, 0.03f, 0.22f);  // the light panel
    glPopMatrix();
}

void drawFlagPole(const Rgb& top, const Rgb& bottom) {
    setColor(palette::kSteel);
    shapes::cylinder(0.08f, kFlagPoleHeight, 6, true);
    glPushMatrix();
    glTranslatef(0.0f, kFlagPoleHeight, 0.0f);
    shapes::sphere(0.14f, 4, 3);  // the gilt ball on top
    glPopMatrix();

    // The cloth: two bands of a strip of quads along +x. It was frozen in a
    // gentle wave (z = A * sin), a little stronger towards the free end.
    constexpr int kSteps = 6;
    constexpr float kClothLength = 2.4f, kBandHeight = 0.7f;
    glPushMatrix();
    glTranslatef(0.08f, kFlagPoleHeight - 1.6f, 0.0f);
    for (int band = 0; band < 2; ++band) {
        setColor(band == 0 ? bottom : top);
        const float y0 = kBandHeight * static_cast<float>(band), y1 = y0 + kBandHeight;
        for (int face = 0; face < 2; ++face) {  // the cloth is seen from both sides
            glBegin(GL_QUAD_STRIP);
            glNormal3f(0.0f, 0.0f, face == 0 ? 1.0f : -1.0f);
            for (int k = 0; k <= kSteps; ++k) {
                const float u = static_cast<float>(k) / kSteps;
                const float x = kClothLength * u;
                const float z = 0.45f * u * std::sin(3.0f * kPi * u) + (face == 0 ? 0.0f : -0.01f);
                if (face == 0) {
                    glVertex3f(x, y0, z);
                    glVertex3f(x, y1, z);
                } else {
                    glVertex3f(x, y1, z);
                    glVertex3f(x, y0, z);
                }
            }
            glEnd();
        }
    }
    glPopMatrix();
}

void drawColumn(float height, float radius) {
    setColor(palette::kConcreteDark);
    shapes::cylinder(1.35f * radius, 0.25f, 8, true);  // base
    setColor(palette::kSteel);
    shapes::cylinder(radius, height, 8, false);        // shaft
    glPushMatrix();
    glTranslatef(0.0f, height - 0.25f, 0.0f);
    setColor(palette::kConcreteDark);
    shapes::cylinder(1.35f * radius, 0.25f, 8, true);  // capital
    glPopMatrix();
}

void drawModelBoard(const Rgb& panel) {
    setColor(palette::kDarkMetal);
    for (float side : {-1.0f, 1.0f}) scaledBoxOnBase(side * 0.9f, 0.0f, 0.0f, 0.10f, 1.3f, 0.10f);  // two posts
    setColor(panel);
    scaledBox(0.0f, 1.55f, 0.0f, 2.4f, 0.8f, 0.08f);  // the board
    setColor(palette::kWhite);
    scaledBox(0.0f, 1.55f, 0.05f, 1.9f, 0.10f, 0.02f);  // a line of "text"
    scaledBox(0.0f, 1.32f, 0.05f, 1.2f, 0.06f, 0.02f);
}

void drawStanchion() {
    setColor(palette::kSteel);
    shapes::cylinder(0.20f, 0.05f, 6, true);                        // base
    shapes::cylinder(0.035f, kStanchionHeight - 0.05f, 4, false);   // post
    glPushMatrix();
    glTranslatef(0.0f, kStanchionHeight, 0.0f);
    shapes::sphere(0.07f, 4, 2);                                    // ball on top
    glPopMatrix();
}

void drawRope(float length) {
    setColor(palette::kRed);
    scaledBox(0.5f * length, kStanchionHeight - 0.12f, 0.0f, length, 0.05f, 0.05f);
}

void drawTyreStack(int tyres) {
    for (int i = 0; i < tyres; ++i) {
        setColor(palette::kTire);
        glPushMatrix();
        glTranslatef(0.0f, 0.24f * static_cast<float>(i), 0.0f);
        shapes::cylinder(0.36f, 0.22f, 10, true);
        glPopMatrix();
    }
}

void drawPottedPlant() {
    setColor({0.55f, 0.35f, 0.25f});
    shapes::cylinder(0.45f, 0.7f, 12, true);
    glPushMatrix();
    glTranslatef(0.0f, 0.7f, 0.0f);
    setColor({0.15f, 0.50f, 0.20f});
    shapes::cone(0.8f, 1.8f, 10, true);
    glTranslatef(0.0f, 1.0f, 0.0f);
    shapes::cone(0.6f, 1.4f, 10, true);
    glPopMatrix();
}

}  // namespace team11
