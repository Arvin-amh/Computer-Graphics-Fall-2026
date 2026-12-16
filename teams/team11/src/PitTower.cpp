#include "PitTower.h"

#include <vector>

#include "CustomShapes.h"
#include "Props.h"

namespace team11::pit {

using namespace citylab;

namespace {

constexpr float kHalfW = 0.5f * kWidth, kHalfD = 0.5f * kDepth;
constexpr float kGroundFloorHeight = 3.4f, kSlabThickness = 0.3f;
constexpr float kCabinWidth = 6.4f, kCabinDepth = 5.4f, kCabinSill = 0.9f, kGlassHeight = 1.8f;
constexpr float kRoofY = kGroundFloorHeight + kSlabThickness + kCabinSill + kGlassHeight;  // underside of the roof
constexpr float kRoofThickness = 0.4f;
constexpr float kSlabHalfW = kHalfW + 0.6f, kSlabHalfD = kHalfD + 0.6f;  // the floor slab overhangs: a balcony
constexpr int kDomeSegments = 12;

// The profile of the radar dome (radius, height), bottom to top, for the
// surface of revolution. Starting on the axis closes the bottom with a disc.
std::vector<glm::vec2> domeProfile() {
    const float scale = 1.3f;
    const glm::vec2 base[] = {{0.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 0.12f}, {0.96f, 0.38f}, {0.85f, 0.62f}, {0.65f, 0.83f}, {0.35f, 0.97f}, {0.0f, 1.04f}};
    std::vector<glm::vec2> profile;
    for (const glm::vec2& p : base) profile.push_back(p * scale);
    return profile;
}

void drawWindow(Pass pass) {
    if (pass == Pass::Opaque) {
        setColor(palette::kDarkMetal);
        scaledBox(0.0f, 0.0f, 0.0f, 1.5f, 1.2f, 0.12f);
    } else {
        setColor(palette::kGlass, 0.35f);
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(-0.65f, -0.5f, 0.07f);
        glVertex3f(0.65f, -0.5f, 0.07f);
        glVertex3f(0.65f, 0.5f, 0.07f);
        glVertex3f(-0.65f, 0.5f, 0.07f);
        glEnd();
    }
}

// The glass band of the control cabin: one pane per side, in the frame of that side.
void drawCabinGlass() {
    setColor(palette::kGlass, 0.30f);
    const float y0 = kGroundFloorHeight + kSlabThickness + kCabinSill, y1 = y0 + kGlassHeight;
    const float hx = 0.5f * kCabinWidth, hz = 0.5f * kCabinDepth;
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);   // front
    glVertex3f(-hx, y0, hz); glVertex3f(hx, y0, hz); glVertex3f(hx, y1, hz); glVertex3f(-hx, y1, hz);
    glNormal3f(0.0f, 0.0f, -1.0f);  // back
    glVertex3f(hx, y0, -hz); glVertex3f(-hx, y0, -hz); glVertex3f(-hx, y1, -hz); glVertex3f(hx, y1, -hz);
    glNormal3f(1.0f, 0.0f, 0.0f);   // right
    glVertex3f(hx, y0, hz); glVertex3f(hx, y0, -hz); glVertex3f(hx, y1, -hz); glVertex3f(hx, y1, hz);
    glNormal3f(-1.0f, 0.0f, 0.0f);  // left
    glVertex3f(-hx, y0, -hz); glVertex3f(-hx, y0, hz); glVertex3f(-hx, y1, hz); glVertex3f(-hx, y1, -hz);
    glEnd();
}

}  // namespace

void draw(const Pose& pose, Pass pass) {
    glPushMatrix();
    applyPose(pose);

    if (pass == Pass::Opaque) {
        // ground floor
        setColor(palette::kConcrete);
        scaledBoxOnBase(0.0f, 0.0f, 0.0f, kWidth, kGroundFloorHeight, kDepth);
        setColor(palette::kDarkMetal);  // the door and its steps
        scaledBoxOnBase(0.0f, 0.0f, kHalfD + 0.02f, 1.3f, 2.2f, 0.06f);
        setColor(palette::kConcreteDark);
        for (int step = 0; step < 3; ++step)  // three steps, each a little higher and shorter
            scaledBoxOnBase(0.0f, 0.0f, kHalfD + 0.2f + 0.35f * static_cast<float>(2 - step), 2.2f, 0.12f * static_cast<float>(step + 1), 0.35f);

        // floor slab / balcony with its railing (posts by a rule)
        setColor(palette::kConcreteDark);
        scaledBox(0.0f, kGroundFloorHeight + 0.5f * kSlabThickness, 0.0f, 2.0f * kSlabHalfW, kSlabThickness, 2.0f * kSlabHalfD);
        setColor(palette::kSteel);
        const float railY = kGroundFloorHeight + kSlabThickness;
        for (int i = 0; i <= 6; ++i) {
            const float x = -kSlabHalfW + 0.1f + (2.0f * kSlabHalfW - 0.2f) * static_cast<float>(i) / 6.0f;
            scaledBoxOnBase(x, railY, kSlabHalfD - 0.1f, 0.05f, 1.0f, 0.05f);
            scaledBoxOnBase(x, railY, -kSlabHalfD + 0.1f, 0.05f, 1.0f, 0.05f);
        }
        for (int i = 1; i < 6; ++i) {
            const float z = -kSlabHalfD + 0.1f + (2.0f * kSlabHalfD - 0.2f) * static_cast<float>(i) / 6.0f;
            scaledBoxOnBase(kSlabHalfW - 0.1f, railY, z, 0.05f, 1.0f, 0.05f);
            scaledBoxOnBase(-kSlabHalfW + 0.1f, railY, z, 0.05f, 1.0f, 0.05f);
        }
        scaledBox(0.0f, railY + 1.0f, kSlabHalfD - 0.1f, 2.0f * kSlabHalfW, 0.05f, 0.06f);

        // control cabin: sill band and four corner posts (the glass comes in its own pass)
        setColor(palette::kConcrete);
        scaledBoxOnBase(0.0f, railY, 0.0f, kCabinWidth, kCabinSill, kCabinDepth);
        setColor(palette::kDarkMetal);
        for (float sx : {-1.0f, 1.0f})
            for (float sz : {-1.0f, 1.0f})
                scaledBoxOnBase(sx * 0.5f * kCabinWidth, railY + kCabinSill, sz * 0.5f * kCabinDepth, 0.25f, kGlassHeight, 0.25f);

        // roof slab, then the drum and the dome (a surface of revolution)
        setColor(palette::kRoofDark);
        scaledBox(0.0f, kRoofY + 0.5f * kRoofThickness, 0.0f, kWidth + 0.8f, kRoofThickness, kDepth + 0.8f);
        glPushMatrix();
        glTranslatef(1.6f, kRoofY + kRoofThickness, -0.4f);
        setColor(palette::kSteel);
        shapes::cylinder(1.35f, 0.5f, 12, true);
        glTranslatef(0.0f, 0.5f, 0.0f);
        setColor(palette::kWhite);
        handmade::revolvedSurface(domeProfile(), kDomeSegments);
        glPopMatrix();

        // an antenna mast leaning to one side, and a small chequered flag
        glPushMatrix();
        glTranslatef(-2.6f, kRoofY + kRoofThickness, -1.8f);
        glRotatef(-12.0f, 0.0f, 0.0f, 1.0f);  // Rz: lean the mast
        setColor(palette::kSteel);
        shapes::cylinder(0.05f, 3.2f, 6, true);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(-2.6f, kRoofY + kRoofThickness, 2.2f);
        glScalef(0.35f, 0.35f, 0.35f);
        drawFlagPole(palette::kDarkMetal, palette::kWhite);
        glPopMatrix();
    } else {
        drawCabinGlass();
    }

    // ground-floor windows: front (two) and both sides (two each)
    for (float x : {-2.2f, 2.2f}) {
        glPushMatrix();
        glTranslatef(x, 1.8f, kHalfD);
        drawWindow(pass);
        glPopMatrix();
    }
    for (float sign : {-1.0f, 1.0f})
        for (float z : {-1.2f, 1.2f}) {
            glPushMatrix();
            glTranslatef(sign * kHalfW, 1.8f, z);
            glRotatef(sign * 90.0f, 0.0f, 1.0f, 0.0f);
            drawWindow(pass);
            glPopMatrix();
        }
    glPopMatrix();
}

void addColliders(Context& ctx, const Pose& pose) {
    addColliderBox(ctx, poseMatrix(pose), {-kHalfW, 0.0f, -kHalfD}, {kHalfW, kGroundFloorHeight, kHalfD + 1.3f});
}

}  // namespace team11::pit
