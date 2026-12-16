// team18 - Bus Terminal (Plot TR-6)

#include <citylab/CityLab.h>

#include "ReusableAssets.h"
#include "TerminalInterior.h"
#include "TerminalStructures.h"
#include "TerminalTypes.h"

namespace team18 {

using namespace citylab;

class BusTerminalZone final : public Zone {
public:
    void init(Context& ctx) override {
        interiorTextures_ = createInteriorTextures(ctx);
        interiorList_ = buildInteriorDisplayList(interiorTextures_);

        groundShellList_ = glGenLists(1);
        glNewList(groundShellList_, GL_COMPILE);
        drawTerminalGroundShell();
        glEndList();

        upperTerminalList_ = glGenLists(1);
        glNewList(upperTerminalList_, GL_COMPILE);
        drawTerminalUpperHierarchy();
        glEndList();

        staticExteriorList_ = glGenLists(1);
        glNewList(staticExteriorList_, GL_COMPILE);
        drawGroundAndCirculation(ctx.plot());
        drawCoveredBoardingPlatform();
        drawTicketKiosk();
        drawWaitingPavilion();
        drawTerminalSignPylon();
        drawBusLaneBoomBarrier();
        drawVehicleAccessSigns(interiorTextures_);
        drawAllReusableAssets();
        glEndList();

        // Keep the 10 m front gate strip (x in [-5, +5], z in [+42, +50]) clear of colliders.

        // Walkable ground slabs (height <= 0.45 m acts as step/floor rather than horizontal blocker)
        ctx.addCollider({-16.6f, 0.0f, 6.4f}, {16.6f, kInteriorFloorY + kTerminalPlinthY, 23.6f});
        ctx.addCollider({-22.0f, 0.0f, kPlatformCenterZ - kPlatformDepth * 0.5f},
                        {22.0f, kPlatformDeckY, kPlatformCenterZ + kPlatformDepth * 0.5f});

        // Main 2-Story Terminal overhead story (above walking height)
        ctx.addCollider({-16.6f, 4.26f, 6.6f}, {16.6f, 9.40f, 23.4f});

        // Main Terminal ground-floor perimeter walls with open front entrance and rear exit (x in [-2.3, +2.3])
        ctx.addCollider({-15.80f, 0.06f, 7.20f}, {-15.50f, 4.26f, 22.80f});  // West wall
        ctx.addCollider({15.50f, 0.06f, 7.20f}, {15.80f, 4.26f, 22.80f});    // East wall
        ctx.addCollider({-15.80f, 0.06f, 22.50f}, {-2.30f, 4.26f, 23.08f});  // Front wall left
        ctx.addCollider({2.30f, 0.06f, 22.50f}, {15.80f, 4.26f, 23.08f});    // Front wall right
        ctx.addCollider({-2.30f, 3.01f, 22.50f}, {2.30f, 4.26f, 23.08f});    // Front portal lintel
        ctx.addCollider({-15.80f, 0.06f, 6.92f}, {-2.30f, 4.26f, 7.50f});    // Rear wall left
        ctx.addCollider({2.30f, 0.06f, 6.92f}, {15.80f, 4.26f, 7.50f});      // Rear wall right
        ctx.addCollider({-2.30f, 3.01f, 6.92f}, {2.30f, 4.26f, 7.50f});      // Rear portal lintel

        // Open swing door leaves (leaves x in [-1.25, +1.25] unobstructed)
        ctx.addCollider({-2.34f, 0.06f, 22.86f}, {-1.55f, 2.90f, 24.90f});
        ctx.addCollider({1.55f, 0.06f, 22.86f}, {2.34f, 2.90f, 24.90f});
        ctx.addCollider({-2.34f, 0.06f, 5.10f}, {-1.55f, 2.90f, 7.14f});
        ctx.addCollider({1.55f, 0.06f, 5.10f}, {2.34f, 2.90f, 7.14f});

        // Interior concourse furniture & staff colliders
        const float zOff = kTerminalCenterZ;
        ctx.addCollider({-13.55f, 0.07f, zOff - 4.80f}, {-12.45f, 3.40f, zOff + 1.80f});  // Ticket counters
        ctx.addCollider({kTicketClerkX - 0.26f, 0.07f, zOff + kTicketClerkZ - 0.32f},
                        {kTicketClerkX + 0.26f, 1.85f, zOff + kTicketClerkZ + 0.32f});     // Standing clerk
        ctx.addCollider({kInfoDeskX - 1.60f, 0.07f, zOff + kInfoDeskZ - 0.50f},
                        {kInfoDeskX + 1.60f, 3.10f, zOff + kInfoDeskZ + 0.50f});           // Information desk
        ctx.addCollider({kInfoClerkX - 0.35f, 0.07f, zOff + kInfoClerkZ - 0.37f},
                        {kInfoClerkX + 0.35f, 1.65f, zOff + kInfoClerkZ + 0.37f});         // Seated clerk & chair
        ctx.addCollider({kAtmX - 0.45f, 0.07f, zOff + kAtmZ - 0.50f},
                        {kAtmX + 0.40f, 2.15f, zOff + kAtmZ + 0.50f});                     // ATM
        ctx.addCollider({kVendingX - 0.46f, 0.07f, zOff + kVendingZ - 0.70f},
                        {kVendingX + 0.50f, 2.20f, zOff + kVendingZ + 0.70f});             // Vending machine
        for (const auto& bench : kInteriorBenchRows) {
            ctx.addCollider({bench.x - 1.04f, 0.07f, zOff + bench.z - 0.30f},
                            {bench.x + 1.04f, 0.96f, zOff + bench.z + 0.30f});             // Waiting seats
        }

        // Ticket & Information Kiosk
        ctx.addCollider({kKioskCenterX - 3.2f, 0.0f, kKioskCenterZ - 2.7f},
                        {kKioskCenterX + 3.2f, 4.0f, kKioskCenterZ + 2.7f});

        // Passenger Waiting Pavilion back/side glass walls (front +z remains walkable)
        ctx.addCollider({kWaitPavilionX - 4.0f, 0.0f, kWaitPavilionZ - 2.3f},
                        {kWaitPavilionX + 4.0f, 3.6f, kWaitPavilionZ - 1.9f});

        // Terminal Sign Pylon Landmark
        ctx.addCollider({kLandmarkX - 1.6f, 0.0f, kLandmarkZ - 0.9f},
                        {kLandmarkX + 1.6f, 6.5f, kLandmarkZ + 0.9f});

        // Roadside BUS ENTRY and BUS EXIT sign posts flanking the gate throat
        ctx.addCollider({kEntrySignX - 0.25f, 0.0f, kEntrySignZ - 0.25f},
                        {kEntrySignX + 0.25f, 3.0f, kEntrySignZ + 0.25f});
        ctx.addCollider({kExitSignX - 0.25f, 0.0f, kExitSignZ - 0.25f},
                        {kExitSignX + 0.25f, 3.0f, kExitSignZ + 0.25f});

        // Boarding platform columns along z = -4
        for (const auto& col : kPlatformColumns) {
            ctx.addCollider({col.x - 0.5f, 0.0f, col.z - 0.5f},
                            {col.x + 0.5f, 4.8f, col.z + 0.5f});
        }

        // Static Coach Buses at Bays 1 and 2
        for (const auto& bus : kStaticBuses) {
            ctx.addCollider({bus.x - 1.5f, 0.0f, bus.z - 5.6f},
                            {bus.x + 1.5f, 3.4f, bus.z + 5.6f});
        }

        // Stylized Trees
        for (const auto& tree : kStylizedTrees) {
            ctx.addCollider({tree.x - 1.1f, 0.0f, tree.z - 1.1f},
                            {tree.x + 1.1f, 4.5f, tree.z + 1.1f});
        }

        // Boom barrier control pedestal
        ctx.addCollider({kBarrierX - 2.6f, 0.0f, kBarrierZ - 0.6f},
                        {kBarrierX - 1.7f, 1.3f, kBarrierZ + 0.6f});

        ctx.log("initialized team18 Bus Terminal on plot " + ctx.plot().id);
    }

    void draw(const Context& ctx) const override {
        glCallList(staticExteriorList_);
        drawMainTerminalHierarchy(interiorTextures_, interiorList_, groundShellList_, upperTerminalList_,
                                  ctx.frame().daylight);
    }

private:
    InteriorTextures interiorTextures_{};
    GLuint interiorList_ = 0;
    GLuint groundShellList_ = 0;
    GLuint upperTerminalList_ = 0;
    GLuint staticExteriorList_ = 0;
};

}  // namespace team18

CITYLAB_REGISTER_ZONE(team18::BusTerminalZone);
