// team23 - Logistics Hub (مرکز لجستیک)
//
// A cross-dock logistics hub: trucks come in through the gate past the
// security gatehouse, back up to the loading docks of the warehouse, or drop
// containers in the container yard under the gantry crane. Staff and
// visitors use the office block and its car park on the left.
//
//     python3 tools/citylab.py run team23      build and walk straight to the plot
//     python3 tools/citylab.py check team23    the same checks the graders run
//
// Keys at the plot:  L  display list on/off (compare draw() times with F3)
//                    V  show/hide the hand-computed vertex marker (report)

#include <citylab/CityLab.h>

#include "Fixtures.h"
#include "Geometry.h"
#include "Layout.h"
#include "Site.h"
#include "Structures.h"

namespace team23 {

using namespace citylab;

namespace {

// Profile of the water-tower tank, (radius, height) from the bottom tip on the
// axis to the top of the roof on the axis.
const std::vector<glm::vec2> kTankProfile = {
    {0.0f, 0.0f}, {1.5f, 0.4f}, {2.6f, 1.2f}, {3.0f, 2.0f}, {3.0f, 4.6f},
    {2.6f, 5.3f}, {1.6f, 5.9f}, {0.5f, 6.2f}, {0.0f, 6.25f},
};
constexpr int kTankSlices = 24;

// The tip vertex (0.5, 0, 1) of the dock-leveller lip of bay 2, multiplied by
// hand through the lip's matrix chain (see README.md, "Vertex by hand").
constexpr float kMarkerX = -15.250f, kMarkerY = 0.743f, kMarkerZ = -17.440f;

// An axis-aligned collider for a box of the given size whose footprint is
// centred at (x, z) and turned by 0 or 90 degrees.
void addBoxCollider(Context& ctx, float x, float z, float sizeX, float sizeZ, float height, float yaw) {
    if (static_cast<int>(yaw + 45.0f) / 90 % 2 == 1) std::swap(sizeX, sizeZ);
    ctx.addCollider({x - 0.5f * sizeX, 0.0f, z - 0.5f * sizeZ}, {x + 0.5f * sizeX, height, z + 0.5f * sizeZ});
}

void place(const Placement& p) {
    glTranslatef(p.x, p.y, p.z);
    glRotatef(p.yawDegrees, 0.0f, 1.0f, 0.0f);
    glScalef(p.scale, p.scale, p.scale);
}

}  // namespace

class LogisticsHubZone : public Zone {
public:
    void init(Context& ctx) override {
        layout_ = makeLayout(ctx.plot());
        gateWidth_ = ctx.plot().gateWidth;
        tank_.build(kTankProfile, kTankSlices);

        // Everything in phase 1 is static: compile it once.
        scenery_ = glGenLists(1);
        glNewList(scenery_, GL_COMPILE);
        drawScenery();
        glEndList();

        addColliders(ctx);
        ctx.log("logistics hub on plot " + ctx.plot().id + ", " + std::to_string(layout_.containers.size()) +
                " containers, " + std::to_string(layout_.trucks.size()) + " trucks");
    }

    void draw(const Context&) const override {
        if (useDisplayList_) {
            glCallList(scenery_);
        } else {
            drawScenery();
        }
        if (showMarker_) drawVertexMarker();
    }

    void onKey(int key) override {
        if (key == 'l') useDisplayList_ = !useDisplayList_;
        if (key == 'v') showMarker_ = !showMarker_;
    }

private:
    void drawScenery() const {
        drawGround(layout_);
        drawFence(layout_, gateWidth_);

        drawWarehouse(layout_.warehouse);
        drawOffice(layout_.office);
        drawGatehouse(layout_.gatehouse);
        drawGantryCrane(layout_.crane);
        drawWaterTower(layout_.waterTower, tank_);

        for (const ContainerSlot& c : layout_.containers) {
            glPushMatrix();
            glTranslatef(c.x, kContainerHeight * static_cast<float>(c.tier), c.z);
            glRotatef(c.yawDegrees, 0.0f, 1.0f, 0.0f);
            drawContainer(c.length, palette::containers[c.colour]);
            glPopMatrix();
        }
        for (const VehicleSlot& t : layout_.trucks) {
            glPushMatrix();
            glTranslatef(t.x, 0.0f, t.z);
            glRotatef(t.yawDegrees, 0.0f, 1.0f, 0.0f);
            drawTruck(palette::containers[t.colour]);
            glPopMatrix();
        }
        for (const VehicleSlot& c : layout_.cars) {
            glPushMatrix();
            glTranslatef(c.x, 0.02f, c.z);
            glRotatef(c.yawDegrees, 0.0f, 1.0f, 0.0f);
            drawCar(palette::cars[c.colour]);
            glPopMatrix();
        }
        for (const Placement& p : layout_.trees) {
            glPushMatrix();
            place(p);
            drawTree();
            glPopMatrix();
        }
        for (const Placement& p : layout_.floodlights) {
            glPushMatrix();
            place(p);
            drawFloodlight();
            glPopMatrix();
        }
        for (const Placement& p : layout_.pallets) {
            glPushMatrix();
            place(p);
            drawPallet();
            glPopMatrix();
        }
        for (const Placement& p : layout_.benches) {
            glPushMatrix();
            place(p);
            props::bench();
            glPopMatrix();
        }
        for (const Placement& p : layout_.flowerBeds) {
            glPushMatrix();
            place(p);
            props::flowerBed();
            glPopMatrix();
        }
    }

    void drawVertexMarker() const {
        glColor3f(1.0f, 0.1f, 0.6f);
        glPushMatrix();
        glTranslatef(kMarkerX, kMarkerY, kMarkerZ);
        shapes::sphere(0.06f, 10, 8);
        glPopMatrix();
    }

    void addColliders(Context& ctx) const {
        const Layout& l = layout_;
        const Warehouse& w = l.warehouse;
        ctx.addCollider({w.position.x - 0.5f * w.width, 0.0f, w.position.z - 0.5f * w.depth},
                        {w.position.x + 0.5f * w.width, w.wallHeight, w.position.z + 0.5f * w.depth + w.platformDepth});

        const Office& o = l.office;
        ctx.addCollider({o.position.x - 0.5f * o.width, 0.0f, o.position.z - 0.5f * o.depth},
                        {o.position.x + 0.5f * o.width, o.floorHeight * o.floors, o.position.z + 0.5f * o.depth});

        const glm::vec3 g = l.gatehouse.position;  // the booth only: the island is low enough to step on
        ctx.addCollider({g.x - 1.0f, 0.0f, g.z - 2.0f}, {g.x + 2.0f, 3.2f, g.z + 2.0f});

        for (const ContainerSlot& c : l.containers) {
            if (c.tier != 0) continue;  // one collider per stack, from the ground up
            addBoxCollider(ctx, c.x, c.z, kContainerWidth, c.length, 3.0f * kContainerHeight, c.yawDegrees);
        }
        for (const VehicleSlot& t : l.trucks) {  // the origin is at the rear, the cab towards +z
            const bool across = static_cast<int>(t.yawDegrees + 45.0f) / 90 % 2 == 1;
            const float cx = across ? t.x + 0.5f * kTruckLength : t.x;
            const float cz = across ? t.z : t.z + 0.5f * kTruckLength;
            addBoxCollider(ctx, cx, cz, kTruckWidth, kTruckLength, 4.0f, t.yawDegrees);
        }
        for (const VehicleSlot& c : l.cars) addBoxCollider(ctx, c.x, c.z, 1.8f, 4.4f, 1.5f, c.yawDegrees);

        const GantryCrane& cr = l.crane;
        for (int sx = -1; sx <= 1; sx += 2) {
            for (int sz = -1; sz <= 1; sz += 2) {
                addBoxCollider(ctx, cr.position.x + sx * 0.5f * cr.span, cr.position.z + sz * 0.5f * cr.legSpacing,
                               1.0f, 1.8f, cr.height, 0.0f);
            }
        }
        const glm::vec3 t = l.waterTower.position;
        for (int sx = -1; sx <= 1; sx += 2) {
            for (int sz = -1; sz <= 1; sz += 2) addBoxCollider(ctx, t.x + sx * 2.2f, t.z + sz * 2.2f, 0.8f, 0.8f, 10.0f, 0.0f);
        }
        for (const Placement& p : l.floodlights) addBoxCollider(ctx, p.x, p.z, 0.7f, 0.7f, 10.0f, 0.0f);
        for (const Placement& p : l.trees) addBoxCollider(ctx, p.x, p.z, 0.4f, 0.4f, 2.4f, 0.0f);

        // The fence, except the gate.
        const float fx = l.halfWidth - 0.3f, fz = l.halfDepth - 0.3f, gate = 0.5f * gateWidth_ + 0.2f;
        ctx.addCollider({-fx - 0.1f, 0.0f, -fz - 0.1f}, {fx + 0.1f, 2.2f, -fz + 0.1f});
        ctx.addCollider({-fx - 0.1f, 0.0f, -fz}, {-fx + 0.1f, 2.2f, fz});
        ctx.addCollider({fx - 0.1f, 0.0f, -fz}, {fx + 0.1f, 2.2f, fz});
        ctx.addCollider({-fx, 0.0f, fz - 0.1f}, {-gate, 2.2f, fz + 0.1f});
        ctx.addCollider({gate, 0.0f, fz - 0.1f}, {fx, 2.2f, fz + 0.1f});
    }

    Layout layout_;
    RevolvedSurface tank_;
    float gateWidth_ = 10.0f;
    GLuint scenery_ = 0;
    bool useDisplayList_ = true;
    bool showMarker_ = true;
};

}  // namespace team23

CITYLAB_REGISTER_ZONE(team23::LogisticsHubZone);
