#include "Hall.h"

#include "Car.h"
#include "CustomShapes.h"
#include "Props.h"

namespace team11::hall {

using namespace citylab;

namespace {

// --- named numbers (all in metres, in the hall's own frame) ---------------------
constexpr float kHalfWidth = 0.5f * kWidth, kHalfDepth = 0.5f * kDepth;
constexpr float kWallThickness = 0.6f;
constexpr float kBayWidth = 4.0f;
constexpr int kFrontBays = 16;                 // across the front, on every floor
constexpr int kDoorBayFirst = 7, kDoorBayLast = 8;  // the two middle bays of the ground floor are the entrance
constexpr int kSideBays = 4;                   // along each side wall
constexpr float kFrontPlaneZ = kHalfDepth - 0.3f;   // the glass wall
constexpr float kSidePlaneX = kHalfWidth;           // the side windows sit on the outer face
constexpr float kGlassBottom = 0.5f, kGlassHeight = 3.9f;
constexpr float kFrameDepth = 0.3f, kMullion = 0.14f;
constexpr float kDoorLeafWidth = 2.0f, kDoorAjarDegrees = 40.0f, kDoorHeight = 3.4f;
constexpr int kDoorLeaves = 4;
constexpr float kRoofThickness = 0.7f;
constexpr float kMezzanineDepth = 9.0f;

constexpr int kTurntables = 4;
constexpr float kTurntableX[kTurntables] = {-21.0f, -7.0f, 7.0f, 21.0f};
constexpr float kTurntableZ = 1.0f;
constexpr float kTurntableRadius = 5.2f;
constexpr float kBoardZ = 8.6f;

constexpr float kColumnX[3] = {9.0f, 20.0f, 31.0f};  // mirrored to the left
constexpr float kColumnZ = kHalfDepth + 2.5f;
constexpr float kColumnRadius = 0.32f;

// The sign on the roof: a 3 x 5 pixel font. Every row is three bits, the
// highest bit is the left column. Letters are made of boxes, one per run.
struct Glyph {
    char letter;
    unsigned char rows[5];
};
constexpr Glyph kFont[] = {{'A', {2, 5, 7, 5, 5}}, {'U', {5, 5, 5, 5, 7}}, {'T', {7, 2, 2, 2, 2}}, {'O', {7, 5, 5, 5, 7}},
                           {'S', {7, 4, 7, 1, 7}}, {'H', {5, 5, 7, 5, 5}}, {'W', {5, 5, 5, 7, 5}}};
constexpr const char* kSignText = "AUTO SHOW";
constexpr float kSignCell = 0.5f;
constexpr float kSignShear = 0.25f;  // italic: x += 0.25 * y
constexpr float kSignBoardHeight = 3.6f;

// The shear matrix, column-major as glMultMatrixf wants it. OpenGL has no
// glShearf, so we write the 4x4 matrix ourselves:
//   | 1 k 0 0 |       x' = x + k * y
//   | 0 1 0 0 |  ->   y' = y
//   | 0 0 1 0 |       z' = z
//   | 0 0 0 1 |
constexpr GLfloat kItalic[16] = {1.0f, 0.0f, 0.0f, 0.0f,          // column 0: image of x
                                 kSignShear, 1.0f, 0.0f, 0.0f,    // column 1: image of y (the shear term k is m[4])
                                 0.0f, 0.0f, 1.0f, 0.0f,          // column 2: image of z
                                 0.0f, 0.0f, 0.0f, 1.0f};         // column 3: translation

const Glyph* findGlyph(char letter) {
    for (const Glyph& g : kFont)
        if (g.letter == letter) return &g;
    return nullptr;
}

// ----------------------------------------------------------------------------
// Level 3: one window bay (frame and glass). Its origin is the middle of the
// bay on the facade plane; +z points out of the building.
// ----------------------------------------------------------------------------
void drawWindowBay(Pass pass) {
    if (pass == Pass::Opaque) {
        setColor(palette::kDarkMetal);
        scaledBox(-0.5f * kBayWidth + 0.5f * kMullion, kGlassBottom + 0.5f * kGlassHeight, 0.0f, kMullion, kGlassHeight, kFrameDepth);  // mullion
        scaledBox(0.0f, kGlassBottom + kGlassHeight + 0.1f, 0.0f, kBayWidth, 0.2f, kFrameDepth);  // header
        scaledBox(0.0f, kGlassBottom - 0.1f, 0.0f, kBayWidth, 0.2f, kFrameDepth);                 // sill
    } else {
        setColor(palette::kGlass, 0.28f);
        const float x = 0.5f * kBayWidth - kMullion;
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(-x, kGlassBottom, 0.0f);
        glVertex3f(x, kGlassBottom, 0.0f);
        glVertex3f(x, kGlassBottom + kGlassHeight, 0.0f);
        glVertex3f(-x, kGlassBottom + kGlassHeight, 0.0f);
        glEnd();
    }
}

// One door leaf, modelled about its own centre: stiles, a top rail and glass.
void drawDoorLeaf(Pass pass) {
    const float half = 0.5f * kDoorLeafWidth;
    if (pass == Pass::Opaque) {
        setColor(palette::kSteel);
        for (float side : {-1.0f, 1.0f}) scaledBoxOnBase(side * (half - 0.05f), 0.0f, 0.0f, 0.10f, kDoorHeight, 0.08f);
        scaledBox(0.0f, kDoorHeight - 0.05f, 0.0f, kDoorLeafWidth, 0.10f, 0.08f);
        scaledBox(0.0f, 0.9f, 0.0f, 0.06f * 4.0f, 0.04f, 0.14f);  // a push bar
    } else {
        setColor(palette::kGlass, 0.28f);
        glBegin(GL_QUADS);
        glNormal3f(0.0f, 0.0f, 1.0f);
        glVertex3f(-half + 0.1f, 0.05f, 0.0f);
        glVertex3f(half - 0.1f, 0.05f, 0.0f);
        glVertex3f(half - 0.1f, kDoorHeight - 0.1f, 0.0f);
        glVertex3f(-half + 0.1f, kDoorHeight - 0.1f, 0.0f);
        glEnd();
    }
}

// Level 3 for one floor: every window of the floor, each in the frame T_w of
// its own place (the side windows are also turned by Ry(+-90)).
void drawWindows(int floor, Pass pass) {
    for (int bay = 0; bay < kFrontBays; ++bay) {
        const float x = -0.5f * kWidth + kBayWidth * (static_cast<float>(bay) + 0.5f);
        const bool entrance = floor == 0 && bay >= kDoorBayFirst && bay <= kDoorBayLast;
        if (!entrance) {
            glPushMatrix();
            glTranslatef(x, 0.0f, kFrontPlaneZ);  // T_w: the bay's place on the front
            drawWindowBay(pass);
            glPopMatrix();
        }
    }
    for (int side = 0; side < 2; ++side) {
        const float sign = side == 0 ? -1.0f : 1.0f;
        for (int bay = 0; bay < kSideBays; ++bay) {
            glPushMatrix();
            glTranslatef(sign * kSidePlaneX, 0.0f, -6.0f + kBayWidth * static_cast<float>(bay));  // T_w on a side wall
            glRotatef(sign * 90.0f, 0.0f, 1.0f, 0.0f);                                              // turn to face outwards
            drawWindowBay(pass);
            glPopMatrix();
        }
    }
    if (floor == 0) {  // the entrance: four glass leaves, each swung ajar about its own hinge
        for (int leaf = 0; leaf < kDoorLeaves; ++leaf) {
            const float hingeX = -0.5f * kDoorLeaves * kDoorLeafWidth + kDoorLeafWidth * static_cast<float>(leaf);
            glPushMatrix();
            glTranslatef(hingeX + 0.5f * kDoorLeafWidth, 0.0f, kFrontPlaneZ);  // T_w: the middle of the closed leaf
            // The hinge p is the left edge of the leaf, in the leaf's own frame.
            glTranslatef(-0.5f * kDoorLeafWidth, 0.0f, 0.0f);          // T(p)
            glRotatef(kDoorAjarDegrees, 0.0f, 1.0f, 0.0f);             // R
            glTranslatef(0.5f * kDoorLeafWidth, 0.0f, 0.0f);           // T(-p)
            drawDoorLeaf(pass);
            glPopMatrix();
        }
    }
}

// Level 2: the solid part of one floor (walls, slab, railing).
void drawStorey(int floor) {
    setColor(palette::kConcrete);
    scaledBoxOnBase(0.0f, 0.0f, -kHalfDepth + 0.5f * kWallThickness, kWidth, kFloorHeight, kWallThickness);  // back wall
    for (float side : {-1.0f, 1.0f})
        scaledBoxOnBase(side * (kHalfWidth - 0.5f * kWallThickness), 0.0f, 0.0f, kWallThickness, kFloorHeight, kDepth);  // side walls

    if (floor == 0) {
        setColor(palette::kFloor);
        scaledBox(0.0f, -0.09f, 0.0f, kWidth - 1.2f, 0.3f, kDepth - 1.2f);        // polished floor
        setColor(palette::kConcreteDark);
        scaledBoxOnBase(0.0f, 0.0f, kHalfDepth - 0.15f, kWidth, 0.5f, 0.3f);       // plinth under the glass
    } else {
        setColor(palette::kFloor);
        scaledBox(0.0f, -0.15f, -kHalfDepth + 0.5f * kMezzanineDepth, kWidth - 1.2f, 0.3f, kMezzanineDepth);  // mezzanine slab
        setColor(palette::kConcreteDark);
        scaledBox(0.0f, 0.0f, kHalfDepth - 0.15f, kWidth, 0.7f, 0.3f);              // band between the two glass floors
        setColor(palette::kSteel);
        const float railZ = -kHalfDepth + kMezzanineDepth;
        for (int post = 0; post < 16; ++post)  // railing posts by a rule: one per 4 m
            scaledBoxOnBase(-30.0f + 4.0f * static_cast<float>(post), 0.0f, railZ, 0.06f, 1.0f, 0.06f);
        scaledBox(0.0f, 1.0f, railZ, kWidth - 1.6f, 0.05f, 0.08f);                  // hand rail
    }
}

void drawSign() {
    const float boardZ = kHalfDepth + kCanopyDepth - 0.6f,  // at the front edge of the roof, so the overhang never hides it
                 boardY = kHeight + kRoofThickness + 0.8f + 0.5f * kSignBoardHeight;
    setColor(palette::kRoofDark);
    for (float x : {-8.0f, 0.0f, 8.0f}) scaledBoxOnBase(x, kHeight + kRoofThickness, boardZ, 0.3f, 0.8f, 0.3f);  // legs
    setColor(palette::kDarkMetal);
    scaledBox(0.0f, boardY, boardZ, 21.0f, kSignBoardHeight, 0.4f);  // the board
    setColor(palette::kAccent);
    scaledBox(0.0f, boardY + 0.5f * kSignBoardHeight - 0.12f, boardZ + 0.21f, 21.0f, 0.12f, 0.04f);  // two cyan lines
    scaledBox(0.0f, boardY - 0.5f * kSignBoardHeight + 0.12f, boardZ + 0.21f, 21.0f, 0.12f, 0.04f);

    // The letters, leaning forward: the shear is applied once, then every
    // letter is placed inside the sheared frame.
    const float advance = 4.0f * kSignCell;
    const int length = 9;
    glPushMatrix();
    glTranslatef(-0.5f * (advance * length - kSignCell), boardY - 2.5f * kSignCell, boardZ + 0.2f + 0.15f);
    glMultMatrixf(kItalic);  // x' = x + 0.25 y
    setColor(palette::kWhite);
    for (int i = 0; i < length; ++i) {
        const Glyph* glyph = findGlyph(kSignText[i]);
        if (glyph == nullptr) continue;
        for (int row = 0; row < 5; ++row) {  // row 0 is the top of the letter
            int column = 0;
            while (column < 3) {
                if (!((glyph->rows[row] >> (2 - column)) & 1)) {
                    ++column;
                    continue;
                }
                int run = 0;
                while (column + run < 3 && ((glyph->rows[row] >> (2 - column - run)) & 1)) ++run;
                scaledBox((static_cast<float>(i) * 4.0f + static_cast<float>(column) + 0.5f * static_cast<float>(run)) * kSignCell,
                          (4.5f - static_cast<float>(row)) * kSignCell, 0.0f, kSignCell * static_cast<float>(run), kSignCell, 0.3f);
                column += run;
            }
        }
    }
    glPopMatrix();
}

// Solar panels on the roof: one panel is a thin box tilted about its LOWER
// (front) edge, which is not its centre, so the tilt is T(p) * Rx * T(-p).
constexpr int kPanelRows = 3, kPanelColumns = 8;
constexpr float kPanelWidth = 6.0f, kPanelDepth = 2.6f, kPanelTiltDegrees = 20.0f;
constexpr float kPanelRowZ[kPanelRows] = {-10.0f, -5.5f, -1.0f};

void drawSolarPanels() {
    setColor({0.08f, 0.13f, 0.30f});
    for (int row = 0; row < kPanelRows; ++row) {
        for (int column = 0; column < kPanelColumns; ++column) {
            const float x = -24.5f + 7.0f * static_cast<float>(column);
            glPushMatrix();
            glTranslatef(x, kHeight + kRoofThickness, kPanelRowZ[row]);  // the panel's place on the roof
            const float hingeZ = 0.5f * kPanelDepth;                      // p = the front edge (in the panel's frame)
            glTranslatef(0.0f, 0.0f, hingeZ);                             // T(p)
            glRotatef(kPanelTiltDegrees, 1.0f, 0.0f, 0.0f);               // R: tilt about x (not about y)
            glTranslatef(0.0f, 0.0f, -hingeZ);                            // T(-p)
            scaledBox(0.0f, 0.04f, 0.0f, kPanelWidth, 0.08f, kPanelDepth);
            glPopMatrix();
        }
    }
}

void drawRoofAndColumns() {
    setColor(palette::kRoofDark);
    scaledBox(0.0f, kHeight + 0.5f * kRoofThickness, 0.5f * (kCanopyDepth - 0.3f), kWidth + 3.0f, kRoofThickness, kDepth + kCanopyDepth + 0.3f);
    setColor(palette::kAccent);
    scaledBox(0.0f, kHeight + 0.5f * kRoofThickness, kHalfDepth + kCanopyDepth + 0.02f, kWidth + 3.0f, 0.15f, 0.05f);
    drawSolarPanels();
    for (float mirror : {-1.0f, 1.0f})
        for (float x : kColumnX) {
            glPushMatrix();
            glTranslatef(mirror * x, 0.0f, kColumnZ);
            drawColumn(kHeight, kColumnRadius);
            glPopMatrix();
        }
    // the ceiling inside and four light strips
    setColor(palette::kWhite);
    scaledBox(0.0f, kHeight - 0.05f, 0.0f, kWidth - 1.2f, 0.1f, kDepth - 1.2f);
    setColor({1.0f, 0.97f, 0.85f});
    for (float x : {-24.0f, -8.0f, 8.0f, 24.0f}) scaledBox(x, kHeight - 0.13f, 0.0f, 0.3f, 0.06f, 20.0f);
}

// A ramp up to the door: a hand-made wedge, turned so that it rises towards
// -z (Ry(90) takes +x to -z) and stretched by S(length, height, width).
void drawEntranceRamp() {
    setColor(palette::kCarpet);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, kHalfDepth + 0.5f * kRampDepth);  // T
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);                        // Ry
    glScalef(kRampDepth, 0.3f, 8.0f);                          // S: a unit wedge made long, low and wide
    handmade::wedge(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void drawTurntable(float x, const CarSpec& car, float carYaw, const Rgb& boardColor) {
    glPushMatrix();
    glTranslatef(x, 0.0f, kTurntableZ);
    setColor(palette::kConcreteDark);
    shapes::cylinder(kTurntableRadius + 0.45f, 0.28f, 16, true);  // base
    glTranslatef(0.0f, 0.28f, 0.0f);
    setColor({0.20f, 0.21f, 0.24f});
    shapes::cylinder(kTurntableRadius, 0.12f, 16, true);          // plate
    setColor(palette::kAccent);
    glTranslatef(0.0f, 0.1f, 0.0f);
    shapes::torus(kTurntableRadius - 0.25f, 0.05f, 20, 3);        // the glowing ring
    glTranslatef(0.0f, 0.04f, 0.0f);
    glRotatef(carYaw, 0.0f, 1.0f, 0.0f);
    drawCar(car);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(x, 0.0f, kBoardZ);
    drawModelBoard(boardColor);
    glPopMatrix();
}

void drawInterior() {
    struct Exhibit {
        CarStyle style;
        Rgb paint;
        float yaw, door;
    };
    const Exhibit exhibits[kTurntables] = {{CarStyle::Sport, {0.82f, 0.08f, 0.10f}, -35.0f, 55.0f},
                                           {CarStyle::Sedan, {0.78f, 0.80f, 0.84f}, 20.0f, 0.0f},
                                           {CarStyle::Suv, {0.10f, 0.25f, 0.62f}, 150.0f, 50.0f},
                                           {CarStyle::Hatch, {0.15f, 0.55f, 0.30f}, -70.0f, 0.0f}};
    for (int i = 0; i < kTurntables; ++i) {
        CarSpec spec;
        spec.style = exhibits[i].style;
        spec.paint = exhibits[i].paint;
        spec.doorAjarDegrees = exhibits[i].door;
        drawTurntable(kTurntableX[i], spec, exhibits[i].yaw, palette::kAccent);
    }
    // spot lights above the turntables
    setColor(palette::kDarkMetal);
    for (float x : kTurntableX) {
        glPushMatrix();
        glTranslatef(x, kHeight - 0.75f, kTurntableZ);
        shapes::cylinder(0.25f, 0.6f, 8, true);
        glPopMatrix();
    }

    // reception desk (back left)
    setColor(palette::kWood);
    scaledBoxOnBase(-24.0f, 0.0f, -10.0f, 6.0f, 1.1f, 1.6f);
    setColor(palette::kWhite);
    scaledBox(-24.0f, 1.15f, -10.0f, 6.4f, 0.1f, 1.9f);
    setColor(palette::kDarkMetal);
    scaledBoxOnBase(-23.0f, 1.2f, -10.2f, 0.6f, 0.4f, 0.05f);  // a screen
    for (float x : {-26.0f, -22.0f}) {
        glPushMatrix();
        glTranslatef(x, 0.0f, -8.4f);
        shapes::cylinder(0.3f, 0.7f, 10, true);  // stools
        glPopMatrix();
    }
    // lounge (back right): rug, two sofas, a low table
    setColor({0.15f, 0.25f, 0.45f});
    scaledBox(24.0f, 0.04f, -9.0f, 9.0f, 0.04f, 6.0f);
    for (float side : {-1.0f, 1.0f}) {
        setColor({0.85f, 0.85f, 0.82f});
        scaledBoxOnBase(24.0f, 0.0f, -9.0f + side * 2.2f, 3.4f, 0.5f, 1.0f);  // seat
        scaledBoxOnBase(24.0f, 0.5f, -9.0f + side * 2.6f, 3.4f, 0.5f, 0.25f);  // back
    }
    setColor(palette::kWood);
    scaledBoxOnBase(24.0f, 0.0f, -9.0f, 1.4f, 0.4f, 1.4f);
    // plants along the back wall
    for (float x : {-31.0f, -14.0f, 14.0f, 31.0f}) {
        glPushMatrix();
        glTranslatef(x, 0.0f, -12.8f);
        drawPottedPlant();
        glPopMatrix();
    }
}

}  // namespace

// ---------------------------------------------------------------------------
// The whole building: level 1 of the tree
// ---------------------------------------------------------------------------
void draw(const Pose& pose, Pass pass) {
    glPushMatrix();
    applyPose(pose);  // T_b: where the hall stands in the plot; everything below is relative to it
    if (pass == Pass::Opaque) {
        drawRoofAndColumns();
        drawSign();
        drawEntranceRamp();
        drawInterior();
    }
    for (int floor = 0; floor < kFloors; ++floor) {
        glPushMatrix();
        glTranslatef(0.0f, kFloorHeight * static_cast<float>(floor), 0.0f);  // T_f: up to floor f
        if (pass == Pass::Opaque) drawStorey(floor);
        drawWindows(floor, pass);
        glPopMatrix();
    }
    glPopMatrix();
}

void addColliders(Context& ctx, const Pose& pose) {
    const glm::mat4 frame = poseMatrix(pose);
    const float h = kHeight;
    addColliderBox(ctx, frame, {-kHalfWidth, 0.0f, -kHalfDepth}, {kHalfWidth, h, -kHalfDepth + kWallThickness});  // back
    for (float side : {-1.0f, 1.0f})
        addColliderBox(ctx, frame, {side > 0 ? kHalfWidth - kWallThickness : -kHalfWidth, 0.0f, -kHalfDepth},
                       {side > 0 ? kHalfWidth : -kHalfWidth + kWallThickness, h, kHalfDepth});                      // sides
    const float doorHalf = 0.5f * kDoorLeaves * kDoorLeafWidth;  // the front glass, except the entrance
    addColliderBox(ctx, frame, {-kHalfWidth, 0.0f, kHalfDepth - 0.5f}, {-doorHalf, h, kHalfDepth});
    addColliderBox(ctx, frame, {doorHalf, 0.0f, kHalfDepth - 0.5f}, {kHalfWidth, h, kHalfDepth});
    for (float mirror : {-1.0f, 1.0f})
        for (float x : kColumnX)
            addColliderBox(ctx, frame, {mirror * x - 0.5f, 0.0f, kColumnZ - 0.5f}, {mirror * x + 0.5f, h, kColumnZ + 0.5f});
    for (float x : kTurntableX) {
        addColliderBox(ctx, frame, {x - kTurntableRadius - 0.45f, 0.0f, kTurntableZ - kTurntableRadius - 0.45f},
                       {x + kTurntableRadius + 0.45f, 2.0f, kTurntableZ + kTurntableRadius + 0.45f});
        addColliderBox(ctx, frame, {x - 1.3f, 0.0f, kBoardZ - 0.2f}, {x + 1.3f, 2.0f, kBoardZ + 0.2f});
    }
    addColliderBox(ctx, frame, {-27.2f, 0.0f, -10.95f}, {-20.8f, 1.3f, -9.05f});  // reception desk
    addColliderBox(ctx, frame, {19.3f, 0.0f, -12.0f}, {28.7f, 1.0f, -6.0f});      // lounge
}

}  // namespace team11::hall
