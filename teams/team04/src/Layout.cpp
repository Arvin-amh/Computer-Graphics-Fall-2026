// team04 - Cinema Multiplex
//
// The plan of the plot, filled in once from the plot size. Read it with the
// sketch in README.md: the gate and the street are at +z, the cinema at the
// back, the open-air screen on the left and the parking on the right.

#include "Layout.h"

namespace team04 {

namespace {

// Gaps between the parts of the plan, in metres.
constexpr float kBackGap = 3.5f;        // lawn behind the building
constexpr float kSideMargin = 1.0f;     // lawn between a side area and the fence
constexpr float kFrontLawnDepth = 8.0f; // lawn between the plaza and the street
constexpr float kPlazaInset = 10.0f;    // lawn strips left and right of the plaza
constexpr float kCarpetHalfWidth = 2.0f;
constexpr float kGateApronHalfWidth = 6.0f;
constexpr float kCarRowOffset = 4.8f;   // car centre from the aisle centre

}  // namespace

Layout makeLayout(const citylab::PlotInfo& plot) {
    Layout L;
    const float hw = plot.width / 2.0f;
    const float hd = plot.depth / 2.0f;
    L.halfWidth = hw;
    L.halfDepth = hd;

    // The building stands at the back, centred on the gate axis. Its podium
    // is half a metre larger than the building on every side.
    const float podiumHalfDepth = building::kDepth / 2.0f + 0.5f;
    const float podiumHalfWidth = building::kWidth / 2.0f + 0.5f;
    L.building = {0.0f, 0.0f, -hd + kBackGap + podiumHalfDepth};
    const float facadeZ = L.building.z + building::kFrontZ;
    const float podiumFrontZ = facadeZ + 0.5f;

    // Ground: a plaza in front of the building, a red carpet from the gate
    // to the doors, and the two side areas behind the plaza.
    L.plaza = {-(hw - kPlazaInset), podiumFrontZ, hw - kPlazaInset, hd - kFrontLawnDepth};
    L.gateApron = {-kGateApronHalfWidth, L.plaza.z1, kGateApronHalfWidth, hd};
    L.carpet = {-kCarpetHalfWidth, facadeZ, kCarpetHalfWidth, hd};
    L.openAirGround = {-hw + kSideMargin, -hd + kBackGap, -podiumHalfWidth - 0.5f, podiumFrontZ};
    L.parking = {podiumHalfWidth + 0.5f, -hd + kBackGap, hw - kSideMargin, podiumFrontZ};
    for (float z = L.plaza.z0 + 4.0f; z < L.plaza.z1; z += 6.0f) L.plazaBandsZ.push_back(z);

    // Structures on the plaza.
    L.kiosk = {16.0f, 0.0f, 14.0f};
    L.kioskYaw = -90.0f;  // the counter faces the carpet (-x)
    L.landmark = {-15.0f, 0.0f, hd - 18.0f};
    L.billboard = {15.0f, 0.0f, hd - 16.0f};

    // The open-air cinema: the screen at the back of the left area, rows of
    // seats facing it.
    const float openAirCentreX = (L.openAirGround.x0 + L.openAirGround.x1) / 2.0f;
    L.screen = {openAirCentreX, 0.0f, -hd + 5.0f};
    L.firstRowZ = L.screen.z + 9.0f;

    // The parking: two rows of bays on either side of an aisle, behind a
    // barrier at the plaza.
    L.parkingAisleX = (L.parking.x0 + L.parking.x1) / 2.0f;
    L.barrierZ = L.parking.z1 - 1.0f;
    L.bayFirstZ = -hd + 5.0f;

    // Cars: which bays are taken. Left row faces +x, right row faces -x.
    const Rgb paints[] = {{0.75f, 0.10f, 0.10f}, {0.15f, 0.25f, 0.60f}, {0.90f, 0.90f, 0.88f},
                          {0.15f, 0.15f, 0.16f}, {0.85f, 0.70f, 0.15f}, {0.25f, 0.50f, 0.35f},
                          {0.55f, 0.56f, 0.60f}, {0.60f, 0.30f, 0.15f}, {0.40f, 0.20f, 0.45f}};
    const int leftRow[] = {0, 2, 3, 6, 9};
    const int rightRow[] = {1, 4, 5, 8};
    int paint = 0;
    for (int bay : leftRow)
        L.cars.push_back({{L.parkingAisleX - kCarRowOffset, L.bayFirstZ + bay * L.baySpacing, 90.0f, 1.0f},
                          paints[paint++ % 9]});
    for (int bay : rightRow)
        L.cars.push_back({{L.parkingAisleX + kCarRowOffset, L.bayFirstZ + bay * L.baySpacing, -90.0f, 1.0f},
                          paints[paint++ % 9]});

    // Movie posters on both sides of the carpet, turned to face it.
    const Rgb posterColours[][2] = {{{0.10f, 0.15f, 0.40f}, {0.95f, 0.75f, 0.20f}},
                                    {{0.55f, 0.08f, 0.10f}, {0.95f, 0.95f, 0.90f}},
                                    {{0.08f, 0.35f, 0.30f}, {0.90f, 0.55f, 0.20f}},
                                    {{0.30f, 0.10f, 0.40f}, {0.30f, 0.85f, 0.90f}},
                                    {{0.12f, 0.12f, 0.12f}, {0.90f, 0.20f, 0.20f}},
                                    {{0.80f, 0.45f, 0.10f}, {0.15f, 0.15f, 0.30f}}};
    const float posterZ[] = {4.0f, 14.0f, 24.0f};
    for (int i = 0; i < 3; ++i) {
        L.posters.push_back({{-5.5f, posterZ[i], 90.0f, 1.0f}, posterColours[2 * i][0], posterColours[2 * i][1]});
        L.posters.push_back({{5.5f, posterZ[i], -90.0f, 1.0f}, posterColours[2 * i + 1][0], posterColours[2 * i + 1][1]});
    }

    // Trees: a row along the street and two pairs on the side lawns. A crown
    // reaches about 5 m from its trunk, so the row keeps that far from the fence.
    const float treeX[] = {12.0f, 22.0f, 33.0f};
    const float treeScale[] = {1.0f, 1.15f, 0.9f};
    const float treeRowZ = hd - 6.0f;
    for (int i = 0; i < 3; ++i) {
        L.trees.push_back({-treeX[i], treeRowZ, 40.0f * i, treeScale[i]});
        L.trees.push_back({treeX[i], treeRowZ, 25.0f + 40.0f * i, treeScale[2 - i]});
    }
    L.trees.push_back({-(hw - 5.0f), 20.0f, 10.0f, 1.1f});
    L.trees.push_back({hw - 5.0f, 20.0f, 70.0f, 0.95f});
    L.trees.push_back({-(hw - 5.0f), 4.0f, 100.0f, 0.9f});
    L.trees.push_back({hw - 5.0f, 4.0f, 130.0f, 1.05f});

    // Lamps beside the carpet, benches facing it.
    for (float z = 9.0f; z < hd - 8.0f; z += 10.0f) {
        L.lamps.push_back({-4.0f, z, 90.0f, 1.0f});
        L.lamps.push_back({4.0f, z, -90.0f, 1.0f});
    }
    for (float z : {10.0f, 22.0f}) {
        L.benches.push_back({-9.0f, z, 90.0f, 1.0f});
        L.benches.push_back({9.0f, z, -90.0f, 1.0f});
    }

    // Lawn islands in the plaza, each with three flower beds and a bench
    // facing the carpet. Mirrored about the gate axis, except where the kiosk
    // stands.
    L.lawnIslands = {{-26.0f, -7.0f, -10.0f, 5.0f}, {10.0f, -7.0f, 26.0f, 5.0f}, {-26.0f, 12.0f, -12.0f, 24.0f}};
    for (const Rect& island : L.lawnIslands) {
        const float cx = (island.x0 + island.x1) / 2.0f;
        const float cz = (island.z0 + island.z1) / 2.0f;
        const float towardsCarpet = cx < 0.0f ? 90.0f : -90.0f;
        for (int k = -1; k <= 1; ++k) L.flowerBeds.push_back({cx + k * 4.0f, cz - 3.0f, 0.0f, 1.0f});
        L.benches.push_back({cx, cz + 2.5f, towardsCarpet, 1.0f});
    }
    return L;
}

}  // namespace team04
