#include "ServiceCenter.h"

#include "CustomShapes.h"
#include "Props.h"

namespace team11::service {

using namespace citylab;

namespace {

constexpr float kHalfW = 0.5f * kWidth, kHalfD = 0.5f * kDepth;
constexpr float kWallHeight = 3.8f, kWallThickness = 0.4f;
constexpr float kRoofSlab = 0.35f, kToothHeight = 1.4f;
constexpr int kTeeth = 4;
constexpr float kDoorWidth = 2.8f, kDoorHeight = 3.2f;
constexpr int kSlats = 7;
constexpr int kTyreStacks = 5;

// The roller doors are data: where they are and how far each is rolled up.
struct RollerDoor {
    float x;
    float raised;  // 0 = closed, 1 = fully rolled up
};
constexpr RollerDoor kDoors[3] = {{-3.6f, 0.0f}, {0.0f, 0.55f}, {3.6f, 0.0f}};

// The piers between the doors: centre and width.
struct Pier {
    float x, width;
};
constexpr Pier kPiers[4] = {{-5.5f, 1.0f}, {-1.8f, 0.8f}, {1.8f, 0.8f}, {5.5f, 1.0f}};

void drawRollerDoor(const RollerDoor& door) {
    const float openHeight = kDoorHeight * door.raised;
    const float panelHeight = kDoorHeight - openHeight;
    setColor({0.10f, 0.10f, 0.12f});  // dark inside the garage
    scaledBoxOnBase(door.x, 0.0f, kHalfD - 0.25f, kDoorWidth, kDoorHeight, 0.1f);
    setColor({0.80f, 0.82f, 0.84f});  // the door itself hangs from the top
    scaledBoxOnBase(door.x, openHeight, kHalfD - 0.15f, kDoorWidth - 0.1f, panelHeight, 0.08f);
    setColor({0.62f, 0.64f, 0.68f});  // the slats: one thin box repeated down the door
    for (int i = 0; i < kSlats; ++i) {
        const float y = openHeight + panelHeight * (static_cast<float>(i) + 0.5f) / static_cast<float>(kSlats);
        scaledBox(door.x, y, kHalfD - 0.10f, kDoorWidth - 0.1f, 0.05f, 0.04f);
    }
}

void drawSideWindow(Pass pass) {
    if (pass == Pass::Opaque) {
        setColor(palette::kDarkMetal);
        scaledBox(0.0f, 0.0f, 0.0f, 1.7f, 1.1f, 0.12f);
    } else {
        setColor(palette::kGlass, 0.35f);
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(-0.75f, -0.45f, 0.07f);
        glVertex3f(0.75f, -0.45f, 0.07f);
        glVertex3f(0.75f, 0.45f, 0.07f);
        glVertex3f(-0.75f, 0.45f, 0.07f);
        glEnd();
    }
}

}  // namespace

void draw(const Pose& pose, Pass pass) {
    glPushMatrix();
    applyPose(pose);  // the workshop's place in the plot

    if (pass == Pass::Opaque) {
        setColor(palette::kConcreteDark);
        scaledBoxOnBase(0.0f, 0.0f, 0.0f, kWidth + 0.4f, 0.2f, kDepth + 0.4f);  // foundation slab

        setColor(palette::kConcrete);
        scaledBoxOnBase(0.0f, 0.0f, -kHalfD + 0.5f * kWallThickness, kWidth, kWallHeight, kWallThickness);  // back wall
        for (float side : {-1.0f, 1.0f})
            scaledBoxOnBase(side * (kHalfW - 0.5f * kWallThickness), 0.0f, 0.0f, kWallThickness, kWallHeight, kDepth);  // side walls
        for (const Pier& p : kPiers) scaledBoxOnBase(p.x, 0.0f, kHalfD - 0.5f * kWallThickness, p.width, kWallHeight, kWallThickness);
        scaledBox(0.0f, 0.5f * (kDoorHeight + kWallHeight), kHalfD - 0.5f * kWallThickness, kWidth, kWallHeight - kDoorHeight,
                  kWallThickness);  // the lintel over the doors
        for (const RollerDoor& d : kDoors) drawRollerDoor(d);

        // the saw-tooth roof: a hand-made shape sitting on the walls
        setColor({0.42f, 0.45f, 0.52f});
        glPushMatrix();
        glTranslatef(0.0f, kWallHeight, 0.0f);
        handmade::sawtoothRoof(kWidth + 0.4f, kDepth + 0.4f, kRoofSlab, kTeeth, kToothHeight);
        glPopMatrix();

        setColor(palette::kSteel);  // exhaust pipe
        glPushMatrix();
        glTranslatef(-4.5f, kWallHeight + kRoofSlab, -3.0f);
        shapes::cylinder(0.25f, 2.6f, 8, true);
        glPopMatrix();

        setColor(palette::kAccent);  // name board on the lintel
        scaledBox(0.0f, kDoorHeight + 0.3f, kHalfD + 0.05f, 6.0f, 0.45f, 0.1f);
        setColor(palette::kWhite);
        scaledBox(0.0f, kDoorHeight + 0.3f, kHalfD + 0.11f, 3.6f, 0.12f, 0.02f);

        for (int i = 0; i < kTyreStacks; ++i) {  // tyre stacks along the right wall, by a rule
            glPushMatrix();
            glTranslatef(kHalfW + 0.9f, 0.0f, -3.0f + 1.5f * static_cast<float>(i));
            drawTyreStack(2 + i % 3);
            glPopMatrix();
        }
    }

    for (int side = 0; side < 2; ++side) {  // two windows in each side wall
        const float sign = side == 0 ? -1.0f : 1.0f;
        for (int k = 0; k < 2; ++k) {
            glPushMatrix();
            glTranslatef(sign * (kHalfW - 0.02f), 2.1f, -1.5f + 3.0f * static_cast<float>(k));
            glRotatef(sign * 90.0f, 0.0f, 1.0f, 0.0f);
            drawSideWindow(pass);
            glPopMatrix();
        }
    }
    glPopMatrix();
}

void addColliders(Context& ctx, const Pose& pose) {
    const glm::mat4 frame = poseMatrix(pose);
    addColliderBox(ctx, frame, {-kHalfW - 0.2f, 0.0f, -kHalfD - 0.2f}, {kHalfW + 0.2f, kWallHeight + kRoofSlab + kToothHeight, kHalfD + 0.2f});
    addColliderBox(ctx, frame, {kHalfW + 0.5f, 0.0f, -3.4f}, {kHalfW + 1.3f, 2.0f, 3.4f});  // the tyres
}

}  // namespace team11::service
