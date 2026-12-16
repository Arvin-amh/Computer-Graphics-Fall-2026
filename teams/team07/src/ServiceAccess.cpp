#include "ServiceAccess.h"

#include <array>

namespace team07 {
namespace {

constexpr glm::vec3 kGunmetal{0.18f, 0.192f, 0.189f};
constexpr glm::vec3 kGalvanized{0.38f, 0.40f, 0.394f};
constexpr glm::vec3 kConcrete{0.28f, 0.29f, 0.264f};
constexpr glm::vec3 kShadowConcrete{0.13f, 0.14f, 0.129f};
constexpr glm::vec3 kAmber{0.73f, 0.54f, 0.25f};
constexpr glm::vec3 kStrip{0.77f, 0.78f, 0.63f};

constexpr float kStairHeight = kFacilityCells * kFacilityStory + 0.15f;
constexpr float kStairX = 1.45f;
constexpr float kTread = 0.36f;
constexpr int kTreads = 10;
constexpr float kStairEndX = kStairX + kTread * kTreads;
constexpr float kSwitchbackRise = kFacilityStory / 2.0f;
constexpr float kNearFlightZ = -7.45f;
constexpr float kFarFlightZ = -9.62f;
constexpr float kFlightWidth = 1.60f;
constexpr float kStairWidth = 7.87f;
constexpr float kStairLeft = -0.42f;
constexpr float kStairRight = kStairLeft + kStairWidth;
constexpr float kDeck = 0.18f;

constexpr std::array<Block, 12> kElevatorWalls{{
    {{-1.23f, 1.32f, 5.10f}, {0.18f, 2.64f, 2.13f}},
    {{1.23f, 1.32f, 5.10f}, {0.18f, 2.64f, 2.13f}},
    {{-1.00f, 1.32f, 6.13f}, {0.44f, 2.64f, 0.22f}},
    {{1.00f, 1.32f, 6.13f}, {0.44f, 2.64f, 0.22f}},
    {{-1.00f, 1.32f, 4.06f}, {0.44f, 2.64f, 0.22f}},
    {{1.00f, 1.32f, 4.06f}, {0.44f, 2.64f, 0.22f}},
    {{-1.24f, 1.32f, 3.04f}, {0.18f, 2.64f, 2.05f}},
    {{0.63f, 1.32f, 2.65f}, {3.82f, 2.64f, 0.19f}},
    {{5.05f, 1.32f, 5.14f}, {7.61f, 2.64f, 0.18f}},
    {{5.16f, 1.32f, 3.57f}, {0.17f, 2.64f, 3.12f}},
    {{3.15f, 1.32f, 4.45f}, {3.88f, 2.64f, 0.17f}},
    {{-0.83f, 1.32f, 2.01f}, {0.98f, 2.64f, 0.19f}},
}};

constexpr std::array<Block, 5> kStairWalls{{
    {{kStairLeft, kStairHeight / 2.0f, (kFacilityRear + kStairRear) / 2.0f},
     {0.23f, kStairHeight, kFacilityRear - kStairRear}},
    {{kStairRight, kStairHeight / 2.0f, (kFacilityRear + kStairRear) / 2.0f},
     {0.23f, kStairHeight, kFacilityRear - kStairRear}},
    {{(kStairLeft + kStairRight) / 2.0f, kStairHeight / 2.0f, kStairRear},
     {kStairWidth + 0.23f, kStairHeight, 0.23f}},
    {{(kStairX + kStairEndX) / 2.0f, kStairHeight / 2.0f, -8.54f},
     {kStairEndX - kStairX - 0.43f, kStairHeight, 0.22f}},
    {{(kStairX + kStairEndX) / 2.0f, kStairHeight / 2.0f, -6.49f},
     {kStairEndX - kStairX - 0.30f, kStairHeight, 0.20f}},
}};

Block landing(float xMin, float xMax, float top, float zMin, float zMax) {
    return {{(xMin + xMax) / 2.0f, top - kDeck / 2.0f, (zMin + zMax) / 2.0f},
            {xMax - xMin, kDeck, zMax - zMin}};
}

Block floorLanding(int story) {
    return landing(kStairLeft, kStairX + 0.075f, kFacilityFloor + story * kFacilityStory,
                   kStairRear + 0.11f, kFacilityRear + 0.045f);
}

Block switchback(int story) {
    return landing(kStairEndX - 0.07f, kStairRight, kFacilityFloor + story * kFacilityStory + kSwitchbackRise,
                   kStairRear + 0.11f, -6.46f);
}

Block stairTread(int story, bool returning, int index) {
    const float travel = (static_cast<float>(index) + 0.5f) * kTread;
    const float x = returning ? kStairEndX - travel : kStairX + travel;
    const float base = kFacilityFloor + story * kFacilityStory + (returning ? kSwitchbackRise : 0.0f);
    const float rise = kSwitchbackRise * static_cast<float>(index + 1) / kTreads;
    return {{x, base + rise / 2.0f, returning ? kFarFlightZ : kNearFlightZ},
            {kTread + 0.006f, rise, kFlightWidth}};
}

void drawDoorHeader(float z) {
    drawBlock({{0.0f, 2.42f, z}, {2.46f, 0.43f, 0.19f}}, kGunmetal);
    for (float side : {-1.0f, 1.0f}) {
        drawBlock({{side * 0.781f, 1.15f, z}, {0.044f, 2.28f, 0.24f}}, kGalvanized);
        drawBlock({{side * 0.928f, 1.15f, z}, {0.026f, 2.28f, 0.24f}}, kGalvanized);
    }
    drawBlock({{0.0f, 0.081f, z}, {1.57f, 0.025f, 0.20f}}, kGalvanized);
    for (float edge : {-0.062f, 0.015f, 0.093f}) {
        drawBlock({{0.0f, 0.096f, z + edge}, {1.44f, 0.012f, 0.014f}}, kGunmetal);
    }
}

void drawCorridorDetails() {
    constexpr float stripeY = 0.094f;
    drawBlock({{2.21f, stripeY, 3.48f}, {0.46f, 0.006f, 0.075f}}, kAmber);
    glColor3fv(&kAmber.x);
    glBegin(GL_TRIANGLES);
    glVertex3f(2.36f, stripeY + 0.004f, 3.34f);
    glVertex3f(2.36f, stripeY + 0.004f, 3.62f);
    glVertex3f(2.62f, stripeY + 0.004f, 3.48f);
    glEnd();
    for (float x : {1.55f, 3.19f, 4.67f}) {
        drawBlock({{x, 2.52f, 4.19f}, {0.047f, 0.16f, 0.19f}}, kGunmetal);
    }
    for (float z : {4.10f, 4.22f}) {
        drawBlock({{3.04f, 2.50f, z}, {3.49f, 0.055f, 0.049f}}, kGalvanized);
    }
}

void drawLiftLabel() {
    constexpr std::array<std::array<unsigned, 5>, 4> letters{{
        {{4, 4, 4, 4, 7}}, {{7, 2, 2, 2, 7}}, {{7, 4, 6, 4, 4}}, {{7, 2, 2, 2, 2}},
    }};
    constexpr float pixel = 0.019f;
    constexpr float z = 6.236f;
    glColor3fv(&kStrip.x);
    glBegin(GL_QUADS);
    for (std::size_t letter = 0; letter < letters.size(); ++letter) {
        for (int row = 0; row < 5; ++row) {
            for (int column = 0; column < 3; ++column) {
                if ((letters[letter][row] & (4u >> column)) == 0) continue;
                const float x = (static_cast<float>(letter) * 4 + column - 7.5f) * pixel;
                const float y = 2.61f - row * pixel;
                glVertex3f(x, y, z);
                glVertex3f(x + pixel, y, z);
                glVertex3f(x + pixel, y + pixel, z);
                glVertex3f(x, y + pixel, z);
            }
        }
    }
    glEnd();
}

void drawElevator() {
    glPushAttrib(GL_ENABLE_BIT);
    glDisable(GL_LIGHTING);
    for (std::size_t i = 0; i < kElevatorWalls.size(); ++i) {
        drawBlock(kElevatorWalls[i], i < 6 ? kGunmetal : kShadowConcrete);
    }
    drawDoorHeader(6.13f);
    drawDoorHeader(4.06f);
    drawLiftLabel();

    drawBlock({{0.0f, 2.63f, 4.95f}, {2.44f, 0.10f, 2.56f}}, kGunmetal);
    drawBlock({{0.0f, 2.57f, 4.95f}, {0.41f, 0.019f, 1.74f}}, kStrip);
    drawBlock({{3.22f, 2.68f, 3.65f}, {4.04f, 0.20f, 1.73f}}, kShadowConcrete);
    drawBlock({{3.85f, 2.64f, 2.79f}, {2.53f, 0.18f, 1.61f}}, kShadowConcrete);
    drawBlock({{4.72f, 2.51f, 3.28f}, {0.20f, 0.033f, 0.53f}}, kAmber);
    drawBlock({{0.0f, 0.065f, 4.94f}, {2.28f, 0.035f, 2.18f}}, {0.23f, 0.24f, 0.224f});
    drawBlock({{1.85f, 0.024f, 3.42f}, {6.30f, 0.119f, 1.67f}}, kShadowConcrete);
    drawBlock({{3.86f, 0.024f, 2.44f}, {2.56f, 0.119f, 0.29f}}, kShadowConcrete);
    for (float side : {-1.0f, 1.0f}) {
        const float x = side * 1.122f;
        drawBlock({{x, 0.98f, 4.94f}, {0.043f, 0.048f, 1.80f}}, kGalvanized);
        for (float z : {4.22f, 5.66f}) {
            drawBlock({{x, 0.99f, z}, {0.078f, 0.12f, 0.044f}}, kGunmetal);
        }
        for (float z : {4.35f, 4.91f, 5.47f}) {
            drawBlock({{side * 1.136f, 1.81f, z}, {0.026f, 1.29f, 0.025f}}, kGalvanized);
        }
    }
    drawBlock({{1.121f, 1.35f, 5.52f}, {0.054f, 0.42f, 0.24f}}, kGalvanized);
    for (float y : {1.23f, 1.30f, 1.37f, 1.44f}) {
        drawBlock({{1.090f, y, 5.49f}, {0.019f, 0.037f, 0.044f}}, y > 1.40f ? kAmber : kGunmetal);
        drawBlock({{1.090f, y, 5.57f}, {0.019f, 0.037f, 0.044f}}, kGunmetal);
    }
    drawBlock({{1.11f, 1.15f, 6.254f}, {0.14f, 0.27f, 0.030f}}, kGunmetal);
    drawBlock({{1.11f, 1.18f, 6.274f}, {0.049f, 0.043f, 0.013f}}, kAmber);
    drawCorridorDetails();
    glPopAttrib();
}

void drawStairwell() {
    glPushAttrib(GL_ENABLE_BIT);
    glDisable(GL_LIGHTING);
    for (const Block& wall : kStairWalls) {
        drawBlock(wall, kConcrete);
    }
    drawBlock({{(kStairLeft + kStairRight) / 2.0f, kStairHeight, (kFacilityRear + kStairRear) / 2.0f},
               {kStairWidth + 0.23f, 0.24f, kFacilityRear - kStairRear + 0.16f}}, kGunmetal);
    for (int floor = 0; floor < kFacilityCells; ++floor) {
        const float y = floor * kFacilityStory;
        drawBlock(floorLanding(floor), kConcrete);
        drawBlock({{-0.26f, y + 2.64f, -6.46f}, {0.08f, 0.17f, 0.62f}}, kGunmetal);
        drawBlock({{-0.213f, y + 2.64f, -6.46f}, {0.022f, 0.075f, 0.51f}}, kAmber);
        drawBlock({{0.86f, y + 1.05f, kStairRear + 0.14f}, {1.10f, 0.055f, 0.08f}}, kGalvanized);
        if (floor == kFacilityCells - 1) break;
        drawBlock(switchback(floor), kConcrete);
        for (bool returning : {false, true}) {
            for (int index = 0; index < kTreads; ++index) {
                const Block step = stairTread(floor, returning, index);
                drawBlock(step, kConcrete);
                const float nose = step.center.x + (returning ? 0.154f : -0.154f);
                drawBlock({{nose, step.center.y + step.size.y / 2.0f + 0.006f, step.center.z},
                           {0.057f, 0.012f, kFlightWidth - 0.11f}}, kGalvanized);
            }
        }
    }
    glPopAttrib();
}

}  // namespace

void drawServiceAccess() {
    drawElevator();
    drawStairwell();
}

void addServiceColliders(citylab::Context& ctx, const glm::vec3& position, const glm::vec3& scale) {
    const auto add = [&](const Block& block) { addBlockCollider(ctx, position, block, scale); };
    for (const Block& wall : kElevatorWalls) add(wall);
    for (const Block& wall : kStairWalls) add(wall);
    for (int floor = 0; floor < kFacilityCells; ++floor) {
        add(floorLanding(floor));
        if (floor == kFacilityCells - 1) break;
        add(switchback(floor));
        for (bool returning : {false, true}) {
            for (int index = 1; index < kTreads; index += 2) {
                Block pair = stairTread(floor, returning, index);
                pair.center.x += (returning ? .5f : -.5f) * kTread;
                pair.size.x += kTread;
                add(pair);
            }
        }
    }
}

}  // namespace team07
