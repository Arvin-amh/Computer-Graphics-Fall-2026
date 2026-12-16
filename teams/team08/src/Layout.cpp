#include "Layout.h"

#include <iterator>

namespace team08 {

SiteLayout::SiteLayout(const citylab::PlotInfo& plot)
    : halfWidth(plot.width * 0.5f), halfDepth(plot.depth * 0.5f), gateHalf(plot.gateWidth * 0.5f) {
    // ---- Buildings ------------------------------------------------------------
    // The mall stands at the back, on the main axis of the gate.
    mall = {0.0f, 0.0f, -halfDepth + 6.0f + kMallDepth * 0.5f, 0.0f, 1.0f};
    mallFrontZ = mall.z + kMallDepth * 0.5f;

    // The garage on the left, the food court on the right, both facing +z.
    garage = {-halfWidth + 2.0f + kGarageWidth * 0.5f, 0.0f, mallFrontZ + 11.0f + kGarageDepth * 0.5f,
              0.0f, 1.0f};
    foodCourt = {halfWidth - 2.0f - kFoodCourtWidth * 0.5f, 0.0f,
                 mallFrontZ + 15.0f + kFoodCourtDepth * 0.5f, 0.0f, 1.0f};

    fountain = {0.0f, 0.0f, mallFrontZ + 30.0f, 0.0f, 1.0f};
    crossPathZ = garage.z + kGarageDepth * 0.5f + 4.0f;

    // The driveway runs from the street to the front of the garage.
    driveHalfWidth = 4.0f;
    driveX = garage.x - 4.0f;
    barrier = {driveX - driveHalfWidth + 0.4f, 0.0f, halfDepth - 12.0f, 0.0f, 1.0f};

    // ---- Lawns ----------------------------------------------------------------
    const float lane = kBoulevardHalfWidth + 1.5f;  // lawn edge next to the boulevard
    lawns = {
        {-halfWidth, -halfDepth, mall.x - kMallWidth * 0.5f - 2.0f, mallFrontZ + 8.0f},  // back-left garden
        {mall.x + kMallWidth * 0.5f + 2.0f, -halfDepth, halfWidth, mallFrontZ + 13.0f},  // back-right garden
        {garage.x + kGarageWidth * 0.5f + 1.0f, mallFrontZ + 13.0f, -lane, crossPathZ - 2.0f},
        {lane, mallFrontZ + 3.0f, foodCourt.x - kFoodCourtWidth * 0.5f - 1.5f, crossPathZ - 2.0f},
        {driveX + driveHalfWidth + 1.0f, crossPathZ + 4.0f, -lane, halfDepth},           // front-left
        {-halfWidth, crossPathZ + 2.0f, driveX - driveHalfWidth - 1.0f, halfDepth},     // left corner
        {lane, crossPathZ + 4.0f, halfWidth, halfDepth},                                // front-right
    };

    // ---- Trees: rows along the boulevard, groves in the gardens ---------------
    const float rowX = kBoulevardHalfWidth + 4.5f;
    for (int i = 0; i < 4; ++i) {
        const float z = crossPathZ - 7.0f - 7.5f * static_cast<float>(i);
        const float s = 0.9f + 0.08f * static_cast<float>(i % 3);
        trees.push_back({-rowX, 0.0f, z, 40.0f * static_cast<float>(i), s});
        trees.push_back({rowX, 0.0f, z, -35.0f * static_cast<float>(i), 1.05f - 0.05f * static_cast<float>(i)});
    }
    for (int col = 0; col < 2; ++col) {
        for (int row = 0; row < 4; ++row) {
            const float dx = 4.0f + 6.0f * static_cast<float>(col);
            const float z = -halfDepth + 6.0f + 10.0f * static_cast<float>(row);
            const float s = 0.85f + 0.1f * static_cast<float>((row + col) % 3);
            trees.push_back({-halfWidth + dx, 0.0f, z, 25.0f * static_cast<float>(row), s});
            trees.push_back({halfWidth - dx, 0.0f, z, -30.0f * static_cast<float>(row + col), s * 1.05f});
        }
    }
    const Placement frontTrees[] = {
        {-20.0f, 0.0f, halfDepth - 10.0f, 10.0f, 1.1f}, {-12.0f, 0.0f, halfDepth - 5.0f, 70.0f, 0.95f},
        {-15.0f, 0.0f, halfDepth - 15.0f, 130.0f, 1.0f}, {12.0f, 0.0f, halfDepth - 7.0f, 200.0f, 1.0f},
        {22.0f, 0.0f, halfDepth - 5.0f, 15.0f, 1.15f},   {31.0f, 0.0f, halfDepth - 10.0f, 95.0f, 0.9f},
        {36.0f, 0.0f, halfDepth - 4.0f, 160.0f, 1.05f},  {-37.5f, 0.0f, halfDepth - 6.0f, 45.0f, 0.9f},
    };
    trees.insert(trees.end(), std::begin(frontTrees), std::end(frontTrees));

    // ---- Lamps along both sides of the boulevard ------------------------------
    const float lampZs[] = {halfDepth - 6.0f, halfDepth - 15.0f, crossPathZ - 4.0f,
                            fountain.z - kPlazaRadius - 2.0f, mallFrontZ + 6.0f};
    for (float z : lampZs) {
        lamps.push_back({-kBoulevardHalfWidth - 0.6f, 0.0f, z, 90.0f, 1.0f});   // arm points +x
        lamps.push_back({kBoulevardHalfWidth + 0.6f, 0.0f, z, -90.0f, 1.0f});   // arm points -x
    }

    // ---- Benches and flower beds on the plazas --------------------------------
    for (int i = 0; i < 4; ++i) {
        const float x = (i < 2 ? -1.0f : 1.0f) * (10.0f + 8.0f * static_cast<float>(i % 2));
        benches.push_back({x, 0.0f, mallFrontZ + 9.0f, 0.0f, 1.0f});
        flowerBeds.push_back({x + (i < 2 ? -4.0f : 4.0f), 0.0f, mallFrontZ + 4.0f, 0.0f, 1.0f});
    }
    benches.push_back({fountain.x - 7.0f, 0.0f, fountain.z, 90.0f, 1.0f});
    benches.push_back({fountain.x + 7.0f, 0.0f, fountain.z, -90.0f, 1.0f});

    // ---- Food-court terrace: a 3 x 2 grid of table sets -----------------------
    for (int row = 0; row < 2; ++row) {
        for (int col = 0; col < 3; ++col) {
            const float x = foodCourt.x + 7.0f * static_cast<float>(col - 1);
            const float z = foodCourt.z + kFoodCourtDepth * 0.5f + 4.5f + 6.0f * static_cast<float>(row);
            tables.push_back({x, 0.0f, z, 15.0f * static_cast<float>(row * 3 + col), 1.0f});
        }
    }

    // ---- Cars, in the garage frame (origin at the garage centre) --------------
    // Spaces are 2.8 m wide; space k is centred on x = -9.8 + 2.8 k.
    struct Row {
        float y, z, yaw;
        std::vector<int> spaces;
    };
    const float deck1 = kGarageDeckHeight, deck2 = 2.0f * kGarageDeckHeight;
    const Row rows[] = {
        {0.0f, -10.5f, 180.0f, {0, 1, 3, 4, 5, 7}},  // ground level, back row (nose to the wall)
        {0.0f, 10.5f, 0.0f, {3, 4, 5, 6, 7}},        // ground level, front row
        {deck1, -10.5f, 180.0f, {2, 4, 5, 6}},
        {deck1, 10.5f, 0.0f, {2, 4, 7}},
        {deck2, -10.5f, 180.0f, {0, 1, 3, 5, 7}},
        {deck2, 10.5f, 0.0f, {2, 4, 6}},
    };
    int colour = 0;
    for (const Row& row : rows) {
        for (int k : row.spaces) {
            const float x = -9.8f + 2.8f * static_cast<float>(k);
            cars.push_back({{x, row.y, row.z, row.yaw, 1.0f}, colour++ % 6});
        }
    }
}

}  // namespace team08
