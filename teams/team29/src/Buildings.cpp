// The buildings of the plant: the sorting hall with its infeed conveyor, the
// visitor centre, the bale shed and the silos for plastic flakes.

#include <cmath>

#include "Structures.h"

namespace team29 {

using namespace citylab;

namespace {

// ---- sorting hall ----
constexpr float kHallPlinth = 0.9f;
constexpr float kTruckDoorWidth = 5.0f, kTruckDoorHeight = 5.0f;
constexpr float kPersonDoorWidth = 1.2f, kPersonDoorHeight = 2.3f;
constexpr float kHallWindowY = 6.65f, kHallWindowWidth = 2.6f, kHallWindowHeight = 1.2f;
constexpr float kRibSpacing = 4.0f;
constexpr Rgb kDarkOpening{0.10f, 0.11f, 0.12f};

// ---- conveyor ----
constexpr float kBeltWidth = 1.2f, kBeltFrameHeight = 0.35f;
constexpr int kConveyorLegs = 3;
constexpr float kHopperBase = 2.0f;

// ---- visitor centre ----
constexpr float kSlab = 0.3f;
constexpr float kVisitorWindowWidth = 2.0f, kVisitorWindowHeight = 1.6f;
constexpr float kParapet = 0.7f;
constexpr float kDoorLeafWidth = 0.95f, kDoorHeight = 2.4f, kDoorOpenDegrees = 65.0f;
constexpr float kCanopyWidth = 6.0f, kCanopyDepth = 2.8f, kCanopyHeight = 3.1f;
constexpr float kColumnLean = 0.3f;  // shear of the canopy columns: metres forward per metre up

// ---- bale shed ----
constexpr float kShedWallHeight = 3.0f, kShedWall = 0.3f, kShedColumn = 0.3f;
constexpr float kBayDividerLength = 5.6f, kBayDividerHeight = 2.5f;

// ---- silos ----
constexpr float kSiloLegHeight = 5.0f, kSiloLegOffset = 1.5f;
constexpr float kPipeRadius = 0.2f;

// Pipes and posts along one axis, from a to b.
void pipeAlongX(float x0, float x1, float y, float z, float radius) {
    glPushMatrix();
    glTranslatef(x0, y, z);
    glRotatef(-90.0f, 0.0f, 0.0f, 1.0f);  // the cylinder's axis (y) turns onto +x
    shapes::cylinder(radius, x1 - x0, 10, false);
    glPopMatrix();
}

void pipeAlongZ(float x, float y, float z0, float z1, float radius) {
    glPushMatrix();
    glTranslatef(x, y, z0);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);  // the cylinder's axis (y) turns onto +z
    shapes::cylinder(radius, z1 - z0, 10, false);
    glPopMatrix();
}

void pipeAlongY(float x, float y0, float y1, float z, float radius, int slices = 10) {
    glPushMatrix();
    glTranslatef(x, y0, z);
    shapes::cylinder(radius, y1 - y0, slices, false);
    glPopMatrix();
}

void truckDoor(bool open) {
    paint(palette::kSteelDark);  // frame: two jambs, a lintel and the roller box
    for (const float s : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(s * (0.5f * kTruckDoorWidth + 0.15f), 0.0f, 0.1f);
        prim::blockOnGround(0.3f, kTruckDoorHeight + 0.3f, 0.2f);
        glPopMatrix();
    }
    glPushMatrix();
    glTranslatef(0.0f, kTruckDoorHeight + 0.6f, 0.2f);
    prim::block(kTruckDoorWidth + 0.6f, 0.7f, 0.4f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.03f);
    if (open) {
        paint(kDarkOpening);  // rolled up: the dark hall behind
        prim::blockOnGround(kTruckDoorWidth, kTruckDoorHeight, 0.06f);
    } else {
        paint(palette::kRollerDoor);
        prim::blockOnGround(kTruckDoorWidth, kTruckDoorHeight, 0.06f);
        paint(shade(palette::kRollerDoor, 0.8f));  // slats
        for (int i = 1; i < 8; ++i) {
            glPushMatrix();
            glTranslatef(0.0f, kTruckDoorHeight * static_cast<float>(i) / 8.0f, 0.04f);
            prim::block(kTruckDoorWidth, 0.05f, 0.03f);
            glPopMatrix();
        }
    }
    glPopMatrix();

    for (const float s : {-1.0f, 1.0f}) {  // bollards guard the jambs
        glPushMatrix();
        glTranslatef(s * (0.5f * kTruckDoorWidth + 0.7f), 0.0f, 0.8f);
        fixtures::bollard();
        glPopMatrix();
    }
    paint(palette::kLineYellow);  // loading box painted on the apron
    for (const float s : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(s * 0.5f * kTruckDoorWidth, 0.06f, 2.1f);
        prim::block(0.15f, 0.02f, 3.4f);
        glPopMatrix();
    }
}

void drawStorey(const VisitorCenterSpec& v, int storey) {
    const float w = v.width, d = v.depth;
    paint(palette::kConcrete);  // floor slab; its edge shows as a band
    glPushMatrix();
    glTranslatef(0.0f, 0.5f * kSlab, 0.0f);
    prim::block(w + 0.3f, kSlab, d + 0.3f);
    glPopMatrix();

    paint(storey == 0 ? palette::kWhiteRender : palette::kTimber);  // walls
    glPushMatrix();
    glTranslatef(0.0f, kSlab, 0.0f);
    prim::blockOnGround(w, v.storeyHeight - kSlab, d);
    glPopMatrix();

    for (const WindowSpec& win : v.windows[storey]) {
        glPushMatrix();
        glTranslatef(win.position.x, win.position.y, win.position.z);  // T_w: the window on its wall
        glRotatef(win.yaw, 0.0f, 1.0f, 0.0f);
        fixtures::window(kVisitorWindowWidth, kVisitorWindowHeight);
        glPopMatrix();
    }
}

void drawEntrance(const VisitorCenterSpec& v) {
    const float front = 0.5f * v.depth;

    paint(kDarkOpening);  // the doorway
    glPushMatrix();
    glTranslatef(0.0f, kSlab, front + 0.01f);
    prim::blockOnGround(2.0f * kDoorLeafWidth + 0.1f, kDoorHeight, 0.02f);
    glPopMatrix();

    for (const float side : {-1.0f, 1.0f}) {
        // Each glass leaf turns outwards about the hinge on its outer edge.
        const glm::vec3 hinge{side * 0.5f * kDoorLeafWidth, 0.0f, 0.0f};  // p, in the leaf's frame
        glPushMatrix();
        glTranslatef(side * 0.5f * kDoorLeafWidth, kSlab + 0.5f * kDoorHeight, front + 0.05f);  // the closed leaf
        glTranslatef(hinge.x, hinge.y, hinge.z);                // T(p)
        glRotatef(side * kDoorOpenDegrees, 0.0f, 1.0f, 0.0f);   // R
        glTranslatef(-hinge.x, -hinge.y, -hinge.z);             // T(-p)
        paint(palette::kFrame);
        prim::block(kDoorLeafWidth, kDoorHeight, 0.06f);
        paint(palette::kGlass);
        prim::block(kDoorLeafWidth - 0.16f, kDoorHeight - 0.2f, 0.08f);
        glPopMatrix();
    }

    paint(palette::kConcrete);  // entrance step
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, front + 0.6f);
    prim::blockOnGround(3.6f, 0.15f, 1.2f);
    glPopMatrix();

    paint(palette::kWhiteRender);  // canopy
    glPushMatrix();
    glTranslatef(0.0f, kCanopyHeight + 0.15f, front + 0.5f * kCanopyDepth);
    prim::block(kCanopyWidth, 0.3f, kCanopyDepth);
    glPopMatrix();
    paint(palette::kRecycleGreen);  // fascia
    glPushMatrix();
    glTranslatef(0.0f, kCanopyHeight + 0.15f, front + kCanopyDepth + 0.03f);
    prim::block(kCanopyWidth, 0.32f, 0.06f);
    glPopMatrix();

    // Two leaning columns carry the canopy's outer edge. A shear
    // z' = z + k * y leans them forward while their ends stay level, which
    // no rotation can do; OpenGL has no call for it, so it is written out.
    const GLfloat lean[16] = {1.0f, 0.0f, 0.0f,        0.0f,   // column 0
                              0.0f, 1.0f, kColumnLean, 0.0f,   // column 1: y feeds z
                              0.0f, 0.0f, 1.0f,        0.0f,   // column 2
                              0.0f, 0.0f, 0.0f,        1.0f};  // column 3
    paint(palette::kSteelDark);
    for (const float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * (0.5f * kCanopyWidth - 0.4f), 0.0f,
                     front + kCanopyDepth - 0.35f - kColumnLean * kCanopyHeight);
        glMultMatrixf(lean);
        prim::blockOnGround(0.22f, kCanopyHeight, 0.22f);
        glPopMatrix();
    }

    // The plant's symbol on the upper storey, between the two middle windows.
    paint(palette::kRecycleGreen);
    glPushMatrix();
    glTranslatef(0.0f, v.storeyHeight + 1.7f, front + 0.05f);
    prim::block(1.5f, 1.5f, 0.1f);
    glTranslatef(0.0f, -0.05f, 0.08f);
    fixtures::recyclingSymbol(palette::kLineWhite, 0.62f);
    glPopMatrix();
}

}  // namespace

void drawSortingHall(const SortingHallSpec& hall) {
    const float w = hall.footprint.width(), d = hall.footprint.depth();
    const glm::vec3 c = hall.footprint.center();
    const float front = 0.5f * d;

    glPushMatrix();
    glTranslatef(c.x, 0.0f, c.z);  // the hall's own frame

    paint(palette::kPlinth);
    prim::blockOnGround(w + 0.2f, kHallPlinth, d + 0.2f);
    paint(palette::kCladding);
    prim::blockOnGround(w, hall.wallHeight, d);
    paint(palette::kRecycleGreen);  // band under the eaves
    glPushMatrix();
    glTranslatef(0.0f, hall.wallHeight - 0.3f, 0.0f);
    prim::block(w + 0.12f, 0.6f, d + 0.12f);
    glPopMatrix();

    glPushMatrix();  // the saw-tooth roof
    glTranslatef(0.0f, hall.wallHeight, 0.0f);
    prim::sawtoothRoof(w, d, hall.toothHeight, hall.teeth, palette::kRoof, palette::kGlass);
    glPopMatrix();

    paint(shade(palette::kCladding, 0.85f));  // ribs of the cladding on the long walls
    const int ribs = static_cast<int>(d / kRibSpacing);
    for (int i = 1; i < ribs; ++i) {
        const float z = d * (static_cast<float>(i) / static_cast<float>(ribs) - 0.5f);
        for (const float s : {-1.0f, 1.0f}) {
            glPushMatrix();
            glTranslatef(s * (0.5f * w + 0.06f), 0.0f, z);
            prim::blockOnGround(0.12f, hall.wallHeight - 0.6f, 0.25f);
            glPopMatrix();
        }
    }

    for (size_t i = 0; i < hall.truckDoorX.size(); ++i) {  // the first door stands open
        glPushMatrix();
        glTranslatef(hall.truckDoorX[i], 0.0f, front);
        truckDoor(i == 0);
        glPopMatrix();
    }

    glPushMatrix();  // staff door with a small canopy
    glTranslatef(hall.personDoorX, 0.0f, front);
    paint(palette::kRecycleGreenDark);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.04f);
    prim::blockOnGround(kPersonDoorWidth, kPersonDoorHeight, 0.08f);
    glPopMatrix();
    paint(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, kPersonDoorHeight + 0.35f, 0.7f);
    prim::block(kPersonDoorWidth + 1.2f, 0.12f, 1.4f);
    glPopMatrix();
    glPopMatrix();

    for (const float x : hall.windowX) {  // clerestory band
        glPushMatrix();
        glTranslatef(x, kHallWindowY, front);
        fixtures::window(kHallWindowWidth, kHallWindowHeight);
        glPopMatrix();
    }

    glPushMatrix();  // the sign: a green board with the symbol
    glTranslatef(hall.signX, 3.4f, front + 0.06f);
    paint(palette::kRecycleGreen);
    prim::block(4.0f, 4.0f, 0.12f);
    glTranslatef(0.0f, -0.15f, 0.1f);
    fixtures::recyclingSymbol(palette::kLineWhite, 1.55f);
    glPopMatrix();

    paint(palette::kSteel);  // downpipes at the front corners
    for (const float s : {-1.0f, 1.0f}) pipeAlongY(s * (0.5f * w - 0.3f), 0.0f, hall.wallHeight, front + 0.2f, 0.12f);

    glPopMatrix();
}

void drawConveyor(const SortingHallSpec& hall) {
    const float len = hall.conveyorLength;
    const glm::vec3 pivot = hall.conveyorPivot;  // the lower end, in the plot frame

    // The belt is modelled level and centred on its own origin, then turned
    // about its lower end p so that it climbs into the hall.
    const glm::vec3 p{-0.5f * len, 0.0f, 0.0f};  // p, in the belt's frame
    glPushMatrix();
    glTranslatef(pivot.x - p.x, pivot.y - p.y, pivot.z - p.z);  // the level belt, its lower end on the pivot
    glTranslatef(p.x, p.y, p.z);                               // T(p)
    glRotatef(hall.conveyorAngle, 0.0f, 0.0f, 1.0f);           // R
    glTranslatef(-p.x, -p.y, -p.z);                            // T(-p)
    paint(palette::kSteelDark);
    glPushMatrix();
    glTranslatef(0.0f, -0.5f * kBeltFrameHeight, 0.0f);
    prim::block(len, kBeltFrameHeight, kBeltWidth);
    glPopMatrix();
    paint(palette::kRubber);
    glPushMatrix();
    glTranslatef(0.0f, 0.02f, 0.0f);
    prim::block(len, 0.05f, kBeltWidth - 0.2f);
    glPopMatrix();
    paint(palette::kRecycleGreen);  // side guards
    for (const float s : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(0.0f, 0.25f, s * 0.5f * kBeltWidth);
        prim::block(len, 0.5f, 0.06f);
        glPopMatrix();
    }
    const Stream load[] = {Stream::Plastic, Stream::Paper, Stream::Metal, Stream::Cardboard, Stream::Plastic};
    for (int i = 0; i < 5; ++i) {  // mixed waste riding up the belt
        glPushMatrix();
        glTranslatef(-0.5f * len + 1.8f + 1.3f * static_cast<float>(i), 0.16f, 0.25f * static_cast<float>(i % 3 - 1));
        glRotatef(25.0f * static_cast<float>(i), 0.0f, 1.0f, 0.0f);
        paint(streamColor(load[i]));
        prim::block(0.45f, 0.24f, 0.35f);
        glPopMatrix();
    }
    glPopMatrix();

    // Legs drop straight down from points along the tilted belt.
    const float a = glm::radians(hall.conveyorAngle);
    paint(palette::kSteelDark);
    for (int i = 1; i <= kConveyorLegs; ++i) {
        const float along = len * static_cast<float>(i) / static_cast<float>(kConveyorLegs + 1);
        const float x = pivot.x + along * std::cos(a);
        const float top = pivot.y + along * std::sin(a) - kBeltFrameHeight;
        for (const float s : {-1.0f, 1.0f}) {
            glPushMatrix();
            glTranslatef(x, 0.0f, pivot.z + s * 0.45f);
            prim::blockOnGround(0.12f, top, 0.12f);
            glPopMatrix();
        }
    }

    // The opening where the belt goes through the wall.
    paint(kDarkOpening);
    glPushMatrix();
    glTranslatef(hall.footprint.x0 - 0.03f, pivot.y + len * std::sin(a), pivot.z);
    prim::block(0.08f, 1.6f, kBeltWidth + 0.6f);
    glPopMatrix();

    // Feed hopper over the lower end: the trapezoid prism with its short side down.
    glPushMatrix();
    glTranslatef(pivot.x + 1.0f, 0.0f, pivot.z);
    paint(palette::kSteelDark);
    for (const float sx : {-1.0f, 1.0f}) {
        for (const float sz : {-1.0f, 1.0f}) {
            glPushMatrix();
            glTranslatef(sx * 0.55f, 0.0f, sz * 0.95f);
            prim::blockOnGround(0.14f, kHopperBase, 0.14f);
            glPopMatrix();
        }
    }
    paint(palette::kSafetyYellow);
    glTranslatef(0.0f, kHopperBase, 0.0f);
    prim::trapezoidPrism(1.2f, 2.6f, 1.3f, 2.2f);
    glPopMatrix();
}

void drawVisitorCenter(const VisitorCenterSpec& v) {
    glPushMatrix();
    glTranslatef(v.position.x, v.position.y, v.position.z);  // T_b: the building on the plot
    glRotatef(v.yaw, 0.0f, 1.0f, 0.0f);

    for (int storey = 0; storey < v.storeys; ++storey) {
        glPushMatrix();
        glTranslatef(0.0f, v.storeyHeight * static_cast<float>(storey), 0.0f);  // T_f: up to storey f
        drawStorey(v, storey);
        glPopMatrix();
    }

    const float roofBase = v.storeyHeight * static_cast<float>(v.storeys);
    paint(palette::kConcrete);  // roof slab and parapet
    glPushMatrix();
    glTranslatef(0.0f, roofBase, 0.0f);
    prim::blockOnGround(v.width + 0.3f, v.roofThickness, v.depth + 0.3f);
    glTranslatef(0.0f, v.roofThickness + 0.5f * kParapet, 0.0f);
    paint(palette::kWhiteRender);
    for (const float s : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(0.0f, 0.0f, s * (0.5f * v.depth + 0.05f));
        prim::block(v.width + 0.3f, kParapet, 0.2f);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(s * (0.5f * v.width + 0.05f), 0.0f, 0.0f);
        prim::block(0.2f, kParapet, v.depth + 0.3f);
        glPopMatrix();
    }
    glPopMatrix();

    for (const Placement& panel : v.solarPanels) {
        glPushMatrix();
        glTranslatef(panel.position.x, panel.position.y, panel.position.z);
        glRotatef(panel.yaw, 0.0f, 1.0f, 0.0f);
        fixtures::solarPanel();
        glPopMatrix();
    }

    drawEntrance(v);
    glPopMatrix();
}

void drawBaleShed(const BaleShedSpec& shed) {
    const Rect& f = shed.footprint;
    const float w = f.width(), d = f.depth();
    const glm::vec3 c = f.center();
    const float bayWidth = w / static_cast<float>(shed.bays);

    glPushMatrix();
    glTranslatef(c.x, 0.0f, c.z);  // the shed's own frame

    paint(palette::kConcrete);  // floor, push walls and bay dividers
    prim::blockOnGround(w, 0.1f, d);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -0.5f * (d - kShedWall));
    prim::blockOnGround(w, kShedWallHeight, kShedWall);
    glPopMatrix();
    for (const float s : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(s * 0.5f * (w - kShedWall), 0.0f, 0.0f);
        prim::blockOnGround(kShedWall, kShedWallHeight, d);
        glPopMatrix();
    }
    for (int i = 1; i < shed.bays; ++i) {
        glPushMatrix();
        glTranslatef(-0.5f * w + bayWidth * static_cast<float>(i), 0.0f, -0.5f * d + 0.5f * kBayDividerLength);
        prim::blockOnGround(0.25f, kBayDividerHeight, kBayDividerLength);
        glPopMatrix();
    }

    // The roof is one sheet from the back eave up to the front eave: a
    // rotation about x through the back eave.
    const float rise = shed.frontHeight - shed.backHeight;
    const float slopeDegrees = glm::degrees(std::atan2(rise, d));
    const float sheet = std::sqrt(rise * rise + d * d);
    for (int i = 0; i <= shed.bays; ++i) {
        const float x = -0.5f * w + bayWidth * static_cast<float>(i);
        const float inset = (i == 0 ? 0.5f : (i == shed.bays ? -0.5f : 0.0f)) * kShedColumn;
        paint(palette::kRecycleGreenDark);
        glPushMatrix();  // front and back columns
        glTranslatef(x + inset, 0.0f, 0.5f * (d - kShedColumn));
        prim::blockOnGround(kShedColumn, shed.frontHeight, kShedColumn);
        glTranslatef(0.0f, 0.0f, -(d - kShedColumn));
        prim::blockOnGround(kShedColumn, shed.backHeight, kShedColumn);
        glPopMatrix();
        glPushMatrix();  // rafter under the sheet
        glTranslatef(x + inset, shed.backHeight, -0.5f * d);
        glRotatef(-slopeDegrees, 1.0f, 0.0f, 0.0f);
        glTranslatef(0.0f, -0.18f, 0.5f * sheet);
        prim::block(0.22f, 0.36f, sheet);
        glPopMatrix();
    }
    paint(palette::kRoof);
    glPushMatrix();
    glTranslatef(0.0f, shed.backHeight, -0.5f * d);   // the back eave
    glRotatef(-slopeDegrees, 1.0f, 0.0f, 0.0f);       // the front edge rises
    glTranslatef(0.0f, 0.1f, 0.5f * sheet);
    prim::block(w + 0.8f, 0.2f, sheet + 0.8f);
    glPopMatrix();

    glPopMatrix();
}

std::vector<glm::vec2> siloProfile() {
    // (radius, height) from the outlet at the bottom to the vent at the top.
    return {{0.0f, 2.3f},         {0.35f, 2.4f},         {kSiloRadius, 4.8f},
            {kSiloRadius, 12.9f}, {0.55f, 14.0f},        {0.0f, kSiloHeight}};
}

void drawSilo(const glm::vec3& base, const prim::RevolvedMesh& shell) {
    glPushMatrix();
    glTranslatef(base.x, base.y, base.z);

    paint(palette::kSteelDark);  // four legs and the ring girder
    for (const float sx : {-1.0f, 1.0f}) {
        for (const float sz : {-1.0f, 1.0f}) {
            glPushMatrix();
            glTranslatef(sx * kSiloLegOffset, 0.0f, sz * kSiloLegOffset);
            prim::blockOnGround(0.25f, kSiloLegHeight, 0.25f);
            glPopMatrix();
        }
    }
    // Rings round the shell use its slices, so they stay outside it all round.
    pipeAlongY(0.0f, 4.6f, 4.95f, 0.0f, kSiloRadius + 0.1f, kSiloSlices);
    pipeAlongY(0.0f, 1.0f, 2.35f, 0.0f, 0.18f);  // outlet chute

    paint(palette::kSiloWhite);
    prim::drawRevolved(shell);

    paint(palette::kRecycleGreen);  // a band of the plant's colour
    pipeAlongY(0.0f, 11.0f, 11.6f, 0.0f, kSiloRadius + 0.05f, kSiloSlices);

    paint(palette::kSteel);  // ladder on the side facing the yard
    for (const float s : {-1.0f, 1.0f}) pipeAlongY(kSiloRadius + 0.35f, 0.4f, 13.4f, s * 0.25f, 0.035f);
    for (float y = 0.9f; y < 13.2f; y += 0.9f) {
        glPushMatrix();
        glTranslatef(kSiloRadius + 0.35f, y, 0.0f);
        prim::block(0.04f, 0.04f, 0.5f);
        glPopMatrix();
    }
    glPopMatrix();
}

void drawSiloPipes(const std::vector<glm::vec3>& silos, const SortingHallSpec& hall) {
    if (silos.empty()) return;
    // A header pipe over the silo roofs, then across to the hall and down its wall.
    const float y = kSiloHeight + 0.5f;
    const float x = silos.front().x;
    float zMin = silos.front().z, zMax = silos.front().z;
    for (const glm::vec3& s : silos) {
        zMin = std::fmin(zMin, s.z);
        zMax = std::fmax(zMax, s.z);
    }
    const float wallX = hall.footprint.x0 - 0.4f;
    const float entryY = 6.0f;

    paint(palette::kSteel);
    pipeAlongZ(x, y, zMin, zMax, kPipeRadius);
    for (const glm::vec3& s : silos) pipeAlongY(s.x, kSiloHeight - 0.4f, y, s.z, kPipeRadius);
    pipeAlongX(x, wallX, y, zMax, kPipeRadius);
    pipeAlongY(wallX, entryY, y, zMax, kPipeRadius);
    pipeAlongX(wallX, hall.footprint.x0, entryY, zMax, kPipeRadius);

    paint(palette::kSteelDark);  // a mast carries the long span
    pipeAlongY(0.5f * (x + wallX), 0.0f, y, zMax, 0.15f);
}

}  // namespace team29
