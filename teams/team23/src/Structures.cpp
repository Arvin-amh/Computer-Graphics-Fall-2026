#include "Structures.h"

#include <cmath>

#include "Fixtures.h"

namespace team23 {

using namespace citylab;

namespace {

constexpr float kRadToDeg = 57.2957795f;

// ---------------------------------------------------------------- warehouse

constexpr float kDockDoorWidth = 3.0f;
constexpr float kDockDoorHeight = 3.2f;
constexpr float kSealDepth = 0.9f;

// The shell in the warehouse frame: origin at the centre of the footprint.
void drawWarehouseShell(const Warehouse& w) {
    const float W = w.width, D = w.depth, H = w.wallHeight;

    paint(palette::plinth);  // concrete plinth
    glPushMatrix();
    glTranslatef(0.0f, 0.6f, 0.0f);
    scaledBox(W + 0.1f, 1.2f, D + 0.1f);
    glPopMatrix();

    paint(palette::cladding);  // insulated metal walls
    glPushMatrix();
    glTranslatef(0.0f, H * 0.5f, 0.0f);
    scaledBox(W, H, D);
    glPopMatrix();

    paint(palette::brandBlue);  // brand band under the eaves
    glPushMatrix();
    glTranslatef(0.0f, H - 0.9f, 0.0f);
    scaledBox(W + 0.06f, 1.0f, D + 0.06f);
    glPopMatrix();

    paint(palette::brandOrange);  // logo panel on the street façade
    glPushMatrix();
    glTranslatef(0.5f * W - 7.0f, H - 0.9f, 0.5f * D + 0.06f);
    scaledBox(8.0f, 0.7f, 0.06f);
    glPopMatrix();

    paint(palette::darkSteel);  // corner columns
    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            glPushMatrix();
            glTranslatef(sx * 0.5f * W, H * 0.5f, sz * 0.5f * D);
            scaledBox(0.5f, H, 0.5f);
            glPopMatrix();
        }
    }

    glPushMatrix();  // sawtooth roof (hand-made shape), stretched over the hall
    glTranslatef(0.0f, H, 0.0f);
    glScalef(W - 0.2f, 2.4f, D - 0.2f);
    sawtoothRoof(6, palette::roofMetal, palette::glass);
    glPopMatrix();

    paint(palette::yardConcrete);  // loading dock along the +z wall
    glPushMatrix();
    glTranslatef(0.0f, 0.5f * w.platformHeight, 0.5f * D + 0.5f * w.platformDepth);
    scaledBox(W, w.platformHeight, w.platformDepth);
    glPopMatrix();

    paint(palette::darkSteel);  // canopy over the dock doors
    glPushMatrix();
    glTranslatef(0.0f, w.platformHeight + 4.6f, 0.5f * D + 1.6f);
    scaledBox(W, 0.25f, 3.2f);
    glPopMatrix();
}

// One dock bay in its own frame: x = 0 at the door centre, z = 0 on the wall,
// y = 0 on the ground. Twelve parts, all relative to this frame.
void drawDockBay(const DockBay& bay, float platformHeight, float platformDepth) {
    const float floorY = platformHeight;

    paint(palette::darkGlass);  // door opening and frame
    glPushMatrix();
    glTranslatef(0.0f, floorY + 0.5f * (kDockDoorHeight + 0.3f), 0.04f);
    scaledBox(kDockDoorWidth + 0.5f, kDockDoorHeight + 0.3f, 0.08f);
    glPopMatrix();

    paint(palette::steel);  // roller door: rolled up when a truck is docked
    const float doorShown = bay.truckDocked ? 0.6f : kDockDoorHeight;
    glPushMatrix();
    glTranslatef(0.0f, floorY + kDockDoorHeight - 0.5f * doorShown, 0.11f);
    scaledBox(kDockDoorWidth, doorShown, 0.06f);
    glPopMatrix();

    paint(palette::rubber);  // dock shelter: two side curtains and a head curtain
    for (int sx = -1; sx <= 1; sx += 2) {
        glPushMatrix();
        glTranslatef(sx * 1.75f, floorY + 1.75f, 0.5f * kSealDepth);
        scaledBox(0.35f, 3.5f, kSealDepth);
        glPopMatrix();
    }
    glPushMatrix();
    glTranslatef(0.0f, floorY + 3.6f, 0.5f * kSealDepth);
    scaledBox(3.85f, 0.45f, kSealDepth);
    glPopMatrix();

    for (int sx = -1; sx <= 1; sx += 2) {  // rubber bumpers on the dock face
        glPushMatrix();
        glTranslatef(sx * 1.2f, floorY - 0.25f, platformDepth + 0.1f);
        scaledBox(0.25f, 0.4f, 0.2f);
        glPopMatrix();
    }

    paint(palette::steel);  // dock-leveller deck, flush with the dock
    glPushMatrix();
    glTranslatef(0.0f, floorY + 0.015f, 0.5f * platformDepth);
    scaledBox(2.0f, 0.02f, platformDepth - 0.1f);
    glPopMatrix();

    // Leveller lip (hand-made wedge), turned about its hinge on the dock edge.
    const glm::vec3 hinge(0.0f, floorY, platformDepth);
    paint(palette::markingYellow);
    glPushMatrix();
    glTranslatef(hinge.x, hinge.y, hinge.z);     // T(p)
    glRotatef(bay.lipDegrees, 1.0f, 0.0f, 0.0f);  // R = Rx(lip)
    glTranslatef(-hinge.x, -hinge.y, -hinge.z);  // T(-p)
    glTranslatef(0.0f, floorY - 0.1f, platformDepth);  // resting place: hinge edge on the dock edge
    glScalef(2.0f, 0.1f, 0.45f);
    wedge();
    glPopMatrix();

    paint(palette::darkSteel);  // dock light: arm and lamp
    glPushMatrix();
    glTranslatef(2.25f, floorY + 3.0f, 0.4f);
    scaledBox(0.08f, 0.08f, 0.8f);
    glPopMatrix();
    paint(palette::markingYellow);
    glPushMatrix();
    glTranslatef(2.25f, floorY + 2.92f, 0.82f);
    scaledBox(0.26f, 0.18f, 0.22f);
    glPopMatrix();

    paint(palette::brandBlue);  // bay number plate
    glPushMatrix();
    glTranslatef(0.0f, floorY + 4.1f, 0.06f);
    scaledBox(0.9f, 0.4f, 0.05f);
    glPopMatrix();
}

// Forklift ramp (hand-made wedge) from the east end of the dock to the yard.
void drawForkliftRamp(const Warehouse& w) {
    paint(palette::yardConcrete);
    glPushMatrix();
    glTranslatef(0.5f * w.width, 0.0f, 0.5f * w.depth + 0.5f * w.platformDepth);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);  // the slope runs towards +x
    glScalef(w.platformDepth, w.platformHeight, 5.0f);
    wedge();
    glPopMatrix();

    paint(palette::markingYellow);  // handrails on both sides of the ramp
    for (int sz = -1; sz <= 1; sz += 2) {
        glPushMatrix();
        glTranslatef(0.5f * w.width + 2.5f, 1.4f, 0.5f * w.depth + 0.5f * w.platformDepth + sz * 1.15f);
        glRotatef(-std::atan2(w.platformHeight, 5.0f) * kRadToDeg, 0.0f, 0.0f, 1.0f);  // follow the slope
        scaledBox(5.1f, 0.06f, 0.06f);
        glPopMatrix();
    }
}

// ------------------------------------------------------------------- office

void drawWindow() {  // in the window frame: origin at the sill centre, glass faces +z
    paint(palette::frame);
    glPushMatrix();
    glTranslatef(0.0f, 0.95f, 0.0f);
    scaledBox(2.6f, 1.9f, 0.1f);
    glPopMatrix();
    paint(palette::glass);
    glPushMatrix();
    glTranslatef(0.0f, 0.95f, 0.03f);
    scaledBox(2.4f, 1.7f, 0.1f);
    glPopMatrix();
    paint(palette::officeWhite);
    glPushMatrix();
    glTranslatef(0.0f, -0.05f, 0.1f);
    scaledBox(2.8f, 0.1f, 0.25f);
    glPopMatrix();
}

constexpr int kWindowsPerFacade = 6;

void drawOfficeFloor(const Office& o, int floor) {  // floor frame: y = 0 on the slab
    const float W = o.width, D = o.depth, fh = o.floorHeight;

    paint(palette::officeWhite);  // walls of this storey
    glPushMatrix();
    glTranslatef(0.0f, 0.5f * fh, 0.0f);
    scaledBox(W, fh, D);
    glPopMatrix();

    paint(palette::brandBlue);  // slab edge band above the storey
    glPushMatrix();
    glTranslatef(0.0f, fh - 0.15f, 0.0f);
    scaledBox(W + 0.2f, 0.3f, D + 0.2f);
    glPopMatrix();

    const float pitch = W / kWindowsPerFacade;
    for (int side = 0; side < 2; ++side) {  // street façade (+z) and back façade (-z)
        for (int j = 0; j < kWindowsPerFacade; ++j) {
            const float x = -0.5f * W + pitch * (static_cast<float>(j) + 0.5f);
            if (floor == 0 && side == 0 && std::fabs(x - o.doorX) < pitch * 0.6f) continue;  // the entrance
            glPushMatrix();
            glRotatef(180.0f * side, 0.0f, 1.0f, 0.0f);
            glTranslatef(x, 0.9f, 0.5f * D);
            drawWindow();
            glPopMatrix();
        }
    }
}

void drawOfficeEntrance(const Office& o) {
    const float D = o.depth;
    const float leafWidth = 1.0f, leafHeight = 2.3f;

    paint(palette::frame);  // door frame
    glPushMatrix();
    glTranslatef(o.doorX, 0.5f * (leafHeight + 0.2f), 0.5f * D + 0.03f);
    scaledBox(2.0f * leafWidth + 0.3f, leafHeight + 0.2f, 0.06f);
    glPopMatrix();

    paint(palette::glass);  // right leaf, closed
    glPushMatrix();
    glTranslatef(o.doorX + 0.5f * leafWidth, 0.5f * leafHeight, 0.5f * D + 0.08f);
    scaledBox(leafWidth - 0.04f, leafHeight, 0.05f);
    glPopMatrix();

    // Left leaf, half open about its hinge at the left edge of the opening.
    const glm::vec3 hinge(o.doorX - leafWidth, 0.0f, 0.5f * D + 0.08f);
    glPushMatrix();
    glTranslatef(hinge.x, hinge.y, hinge.z);                 // T(p)
    glRotatef(-o.doorOpenDegrees, 0.0f, 1.0f, 0.0f);         // R = Ry(-open): swings out to +z
    glTranslatef(-hinge.x, -hinge.y, -hinge.z);              // T(-p)
    glTranslatef(o.doorX - 0.5f * leafWidth, 0.5f * leafHeight, 0.5f * D + 0.08f);
    scaledBox(leafWidth - 0.04f, leafHeight, 0.05f);
    glPopMatrix();

    paint(palette::darkSteel);  // entrance canopy on two posts
    glPushMatrix();
    glTranslatef(o.doorX, 3.0f, 0.5f * D + 1.4f);
    scaledBox(5.0f, 0.2f, 2.8f);
    glPopMatrix();
    for (int sx = -1; sx <= 1; sx += 2) {
        glPushMatrix();
        glTranslatef(o.doorX + sx * 2.3f, 1.45f, 0.5f * D + 2.6f);
        scaledBox(0.15f, 2.9f, 0.15f);
        glPopMatrix();
    }
}

void drawOfficeRoof(const Office& o) {  // roof frame: y = 0 on the roof
    const float W = o.width, D = o.depth;

    paint(palette::officeWhite);  // parapet
    for (int sz = -1; sz <= 1; sz += 2) {
        glPushMatrix();
        glTranslatef(0.0f, 0.5f, sz * (0.5f * D - 0.1f));
        scaledBox(W, 1.0f, 0.2f);
        glPopMatrix();
    }
    paint(palette::steel);  // two air-handling units
    for (int sx = -1; sx <= 1; sx += 2) {
        glPushMatrix();
        glTranslatef(sx * 5.0f, 0.75f, -2.0f);
        scaledBox(3.0f, 1.5f, 2.0f);
        glPopMatrix();
    }
    paint(palette::officeWhite);  // stair core
    glPushMatrix();
    glTranslatef(-0.5f * W + 3.0f, 1.5f, -2.0f);
    scaledBox(4.0f, 3.0f, 4.0f);
    glPopMatrix();

    paint(palette::brandBlue);  // company sign on the roof edge
    glPushMatrix();
    glTranslatef(0.0f, 1.8f, 0.5f * D - 0.3f);
    scaledBox(10.0f, 1.6f, 0.2f);
    glPopMatrix();
    paint(palette::brandOrange);
    glPushMatrix();
    glTranslatef(-3.6f, 1.8f, 0.5f * D - 0.15f);
    scaledBox(1.8f, 1.0f, 0.12f);
    glPopMatrix();
}

}  // namespace

// ------------------------------------------------------------------ public

void drawWarehouse(const Warehouse& w) {
    glPushMatrix();  // level 1: the warehouse in the plot
    glTranslatef(w.position.x, w.position.y, w.position.z);
    drawWarehouseShell(w);
    for (int i = 0; i < static_cast<int>(w.bays.size()); ++i) {
        glPushMatrix();  // level 2: one dock bay on the street wall
        glTranslatef(bayCenterX(w, i), 0.0f, 0.5f * w.depth);
        drawDockBay(w.bays[i], w.platformHeight, w.platformDepth);  // level 3: its parts
        glPopMatrix();
    }
    drawForkliftRamp(w);
    glPopMatrix();
}

void drawOffice(const Office& o) {
    glPushMatrix();  // level 1: the building
    glTranslatef(o.position.x, o.position.y, o.position.z);
    for (int floor = 0; floor < o.floors; ++floor) {
        glPushMatrix();  // level 2: one storey
        glTranslatef(0.0f, o.floorHeight * static_cast<float>(floor), 0.0f);
        drawOfficeFloor(o, floor);  // level 3: its windows
        glPopMatrix();
    }
    drawOfficeEntrance(o);
    glPushMatrix();
    glTranslatef(0.0f, o.floorHeight * static_cast<float>(o.floors), 0.0f);
    drawOfficeRoof(o);
    glPopMatrix();
    glPopMatrix();
}

void drawGatehouse(const Gatehouse& g) {
    glPushMatrix();
    glTranslatef(g.position.x, g.position.y, g.position.z);

    paint(palette::curb);  // traffic island
    glPushMatrix();
    glTranslatef(0.0f, 0.075f, 0.0f);
    scaledBox(6.0f, 0.15f, 9.0f);
    glPopMatrix();

    paint(palette::officeWhite);  // booth
    glPushMatrix();
    glTranslatef(0.5f, 0.15f + 1.4f, 0.0f);
    scaledBox(3.0f, 2.8f, 4.0f);
    glPopMatrix();

    paint(palette::glass);  // window band all round
    glPushMatrix();
    glTranslatef(0.5f, 2.0f, 0.0f);
    scaledBox(3.06f, 1.1f, 4.06f);
    glPopMatrix();

    paint(palette::darkSteel);  // roof with an overhang
    glPushMatrix();
    glTranslatef(0.5f, 3.1f, 0.0f);
    scaledBox(4.0f, 0.25f, 5.0f);
    glPopMatrix();
    paint(palette::brandOrange);
    glPushMatrix();
    glTranslatef(0.5f, 3.1f, 0.0f);
    scaledBox(4.04f, 0.1f, 5.04f);
    glPopMatrix();

    paint(palette::frame);  // door on the island side
    glPushMatrix();
    glTranslatef(2.02f, 0.15f + 1.05f, 1.0f);
    scaledBox(0.05f, 2.1f, 0.9f);
    glPopMatrix();

    // Barrier post and boom: the boom turns about its pivot on top of the post.
    const glm::vec3 pivot(-2.6f, 1.15f, 1.5f);
    paint(palette::markingYellow);
    glPushMatrix();
    glTranslatef(pivot.x, 0.15f + 0.5f, pivot.z);
    scaledBox(0.45f, 1.0f, 0.45f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(pivot.x, pivot.y, pivot.z);                  // T(p)
    glRotatef(-g.barrierOpenDegrees, 0.0f, 0.0f, 1.0f);       // R = Rz(-open): the boom lifts
    glTranslatef(-pivot.x, -pivot.y, -pivot.z);               // T(-p)
    constexpr int kStripes = 7;
    constexpr float kStripe = 0.8f;
    for (int k = 0; k < kStripes; ++k) {  // red and white stripes towards -x
        paint(k % 2 == 0 ? palette::warningRed : palette::white);
        glPushMatrix();
        glTranslatef(pivot.x - 0.3f - kStripe * (static_cast<float>(k) + 0.5f), pivot.y, pivot.z);
        scaledBox(kStripe, 0.12f, 0.1f);
        glPopMatrix();
    }
    paint(palette::darkSteel);  // counterweight behind the pivot
    glPushMatrix();
    glTranslatef(pivot.x + 0.1f, pivot.y, pivot.z);
    scaledBox(0.8f, 0.3f, 0.25f);
    glPopMatrix();
    glPopMatrix();

    paint(palette::steel);  // stop sign
    glPushMatrix();
    glTranslatef(-2.6f, 0.15f, 3.6f);
    shapes::cylinder(0.05f, 2.2f, 6);
    glTranslatef(0.0f, 2.0f, 0.08f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);  // the disk faces +z
    paint(palette::warningRed);
    shapes::disk(0.35f, 8);
    glPopMatrix();

    paint(palette::markingYellow);  // bollards along the island nose
    for (int i = 0; i < 3; ++i) {
        glPushMatrix();
        glTranslatef(-2.0f + 2.0f * i, 0.15f, 4.2f);
        shapes::cylinder(0.12f, 0.9f, 8);
        glPopMatrix();
    }
    glPopMatrix();
}

void drawGantryCrane(const GantryCrane& c) {
    const float halfSpan = 0.5f * c.span, halfLegs = 0.5f * c.legSpacing, H = c.height;

    glPushMatrix();
    glTranslatef(c.position.x, c.position.y, c.position.z);

    for (int sx = -1; sx <= 1; sx += 2) {  // two leg frames
        glPushMatrix();
        glTranslatef(sx * halfSpan, 0.0f, 0.0f);

        paint(palette::craneYellow);
        for (int sz = -1; sz <= 1; sz += 2) {  // legs
            glPushMatrix();
            glTranslatef(0.0f, 0.5f * H, sz * halfLegs);
            scaledBox(0.8f, H, 0.8f);
            glPopMatrix();
        }
        glPushMatrix();  // sill beam
        glTranslatef(0.0f, 1.1f, 0.0f);
        scaledBox(0.9f, 0.5f, c.legSpacing + 1.6f);
        glPopMatrix();
        glPushMatrix();  // top cross beam
        glTranslatef(0.0f, H + 0.5f, 0.0f);
        scaledBox(1.0f, 1.0f, c.legSpacing);
        glPopMatrix();

        // Diagonal brace, turned about x to run from a leg foot up the frame.
        const float rise = 0.55f * H, run = c.legSpacing;
        glPushMatrix();
        glTranslatef(0.0f, 1.3f + 0.5f * rise, 0.0f);
        glRotatef(-std::atan2(rise, run) * kRadToDeg, 1.0f, 0.0f, 0.0f);
        scaledBox(0.3f, 0.3f, std::sqrt(rise * rise + run * run));
        glPopMatrix();

        paint(palette::darkSteel);  // wheel bogies on the rails
        for (int sz = -1; sz <= 1; sz += 2) {
            glPushMatrix();
            glTranslatef(0.0f, 0.4f, sz * (halfLegs + 0.3f));
            scaledBox(1.0f, 0.8f, 1.8f);
            glPopMatrix();
        }
        glPopMatrix();
    }

    paint(palette::craneYellow);  // two main girders across the span
    for (int sz = -1; sz <= 1; sz += 2) {
        glPushMatrix();
        glTranslatef(0.0f, H + 0.5f, sz * halfLegs);
        scaledBox(c.span + 1.6f, 1.0f, 0.9f);
        glPopMatrix();
    }

    paint(palette::brandBlue);  // name board towards the street
    glPushMatrix();
    glTranslatef(0.0f, H + 0.5f, halfLegs + 0.47f);
    scaledBox(8.0f, 0.8f, 0.05f);
    glPopMatrix();

    paint(palette::darkSteel);  // trolley riding on the girders
    glPushMatrix();
    glTranslatef(c.trolleyX, H + 1.35f, 0.0f);
    scaledBox(3.2f, 0.7f, c.legSpacing + 0.6f);
    glPopMatrix();

    paint(palette::darkGlass);  // driver's cab under the trolley
    glPushMatrix();
    glTranslatef(c.trolleyX + 1.0f, H - 0.9f, -1.4f);
    scaledBox(1.6f, 1.8f, 1.8f);
    glPopMatrix();

    paint(palette::rubber);  // four hoist ropes
    const float ropeTop = H + 1.0f, ropeBottom = c.spreaderY + 0.15f;
    for (int sx = -1; sx <= 1; sx += 2) {
        for (int sz = -1; sz <= 1; sz += 2) {
            glPushMatrix();
            glTranslatef(c.trolleyX + sx * 0.8f, 0.5f * (ropeTop + ropeBottom), sz * 4.5f);
            scaledBox(0.06f, ropeTop - ropeBottom, 0.06f);
            glPopMatrix();
        }
    }

    paint(palette::brandOrange);  // spreader frame
    glPushMatrix();
    glTranslatef(c.trolleyX, c.spreaderY, 0.0f);
    scaledBox(2.5f, 0.3f, kContainer40ft + 0.1f);
    glPopMatrix();

    glPushMatrix();  // the container it is lifting
    glTranslatef(c.trolleyX, c.spreaderY - 0.15f - kContainerHeight, 0.0f);
    drawContainer(kContainer40ft, palette::containers[c.containerColour]);
    glPopMatrix();

    paint(palette::brandOrange);  // warning beacon
    glPushMatrix();
    glTranslatef(-halfSpan, H + 1.25f, halfLegs);
    shapes::sphere(0.3f, 8, 6);
    glPopMatrix();

    glPopMatrix();
}

void drawWaterTower(const WaterTower& t, const RevolvedSurface& tank) {
    constexpr float kLegOffset = 2.2f;
    const float legH = t.legHeight;

    glPushMatrix();
    glTranslatef(t.position.x, t.position.y, t.position.z);

    for (int side = 0; side < 4; ++side) {  // the same leg and bracing on each side, turned by 90 degrees
        glPushMatrix();
        glRotatef(90.0f * static_cast<float>(side), 0.0f, 1.0f, 0.0f);

        paint(palette::plinth);  // footing
        glPushMatrix();
        glTranslatef(kLegOffset, 0.2f, kLegOffset);
        scaledBox(0.8f, 0.4f, 0.8f);
        glPopMatrix();

        paint(palette::steel);  // leg
        glPushMatrix();
        glTranslatef(kLegOffset, 0.0f, kLegOffset);
        shapes::cylinder(0.2f, legH, 8);
        glPopMatrix();

        // X-bracing on this face, turned about z.
        const float rise = legH - 2.0f, run = 2.0f * kLegOffset;
        const float angle = std::atan2(rise, run) * kRadToDeg;
        for (int dir = -1; dir <= 1; dir += 2) {
            glPushMatrix();
            glTranslatef(0.0f, 1.0f + 0.5f * rise, kLegOffset);
            glRotatef(dir * angle, 0.0f, 0.0f, 1.0f);
            scaledBox(std::sqrt(rise * rise + run * run), 0.08f, 0.08f);
            glPopMatrix();
        }
        glPopMatrix();
    }

    paint(palette::darkSteel);  // gallery deck and its railing
    glPushMatrix();
    glTranslatef(0.0f, legH, 0.0f);
    shapes::cylinder(3.4f, 0.2f, 24);
    glTranslatef(0.0f, 1.0f, 0.0f);
    shapes::torus(3.35f, 0.04f, 24, 4);
    glPopMatrix();

    paint(palette::officeWhite);  // tank: surface of revolution
    glPushMatrix();
    glTranslatef(0.0f, legH + 0.2f, 0.0f);
    tank.draw();
    paint(palette::brandBlue);  // brand band round the tank
    glTranslatef(0.0f, 2.6f, 0.0f);
    shapes::cylinder(3.03f, 1.2f, 24, false);
    glPopMatrix();

    paint(palette::warningRed);  // aircraft-warning light on the top
    glPushMatrix();
    glTranslatef(0.0f, legH + 0.2f + 6.25f, 0.0f);
    shapes::cylinder(0.06f, 0.9f, 6);
    glTranslatef(0.0f, 1.0f, 0.0f);
    shapes::sphere(0.2f, 8, 6);
    glPopMatrix();

    glPopMatrix();
}

}  // namespace team23
