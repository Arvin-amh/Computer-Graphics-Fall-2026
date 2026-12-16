#include "Aircraft.h"

#include <algorithm>
#include <array>
#include <cmath>

#include "Interiors.h"
#include "Surfaces.h"

namespace team07 {
namespace {

constexpr glm::vec3 kIvory{0.83f, 0.83f, 0.76f};
constexpr glm::vec3 kBlue{0.147f, 0.25f, 0.32f};
constexpr glm::vec3 kSteel{0.54f, 0.57f, 0.57f};
constexpr glm::vec3 kDark{0.105f, 0.128f, 0.142f};
constexpr glm::vec3 kInterior{0.66f, 0.60f, 0.48f};
constexpr glm::vec3 kLeather{0.47f, 0.38f, 0.27f};
constexpr glm::vec3 kLight{0.93f, 0.85f, 0.67f};
constexpr float kFloor = 1.39f;
constexpr float kDoorBack = 1.82f;
constexpr float kDoorFront = 3.41f;
constexpr float kStairsZ = (kDoorBack + kDoorFront) / 2.0f;
constexpr float kStairStart = -4.60f;
constexpr float kTread = 0.405f;
constexpr int kSteps = 7;
constexpr int kRings = 20;

struct Section {
    float z;
    float y;
    float halfWidth;
    float halfHeight;
};

constexpr std::array<Section, 15> kBody{{
    {-8.92f, 2.47f, 0.14f, 0.18f},
    {-8.18f, 2.48f, 0.46f, 0.54f},
    {-7.0f, 2.43f, 0.82f, 0.85f},
    {-5.43f, 2.38f, 1.24f, 1.17f},
    {-4.18f, 2.39f, 1.46f, 1.34f},
    {-2.92f, 2.40f, 1.51f, 1.38f},
    {-1.36f, 2.40f, 1.51f, 1.38f},
    {0.23f, 2.40f, 1.51f, 1.38f},
    {kDoorBack, 2.40f, 1.51f, 1.38f},
    {kDoorFront, 2.40f, 1.49f, 1.36f},
    {4.63f, 2.39f, 1.43f, 1.30f},
    {5.84f, 2.38f, 1.29f, 1.14f},
    {6.91f, 2.29f, 0.91f, 0.78f},
    {7.77f, 2.12f, 0.46f, 0.43f},
    {8.35f, 2.02f, 0.10f, 0.13f},
}};

struct Surface {
    glm::vec3 leftLower;
    glm::vec3 rightLower;
    glm::vec3 rightUpper;
    glm::vec3 leftUpper;
};

glm::vec3 hullVertex(const Section& section, int ring) {
    constexpr float tau = 6.283185307f;
    const float angle = tau * ring / kRings;
    return {section.halfWidth * std::cos(angle), section.y + section.halfHeight * std::sin(angle), section.z};
}

void quad(const Surface& panel, const glm::vec3& color) {
    const glm::vec3 normal =
        glm::normalize(glm::cross(panel.rightLower - panel.leftLower, panel.leftUpper - panel.leftLower));
    glColor3fv(&color.x);
    glNormal3fv(&normal.x);
    glVertex3fv(&panel.leftLower.x);
    glVertex3fv(&panel.rightLower.x);
    glVertex3fv(&panel.rightUpper.x);
    glVertex3fv(&panel.leftUpper.x);
}

void subPanel(const Surface& panel, float left, float right, float low, float high, const glm::vec3& color) {
    const auto point = [&](float u, float v) {
        return glm::mix(glm::mix(panel.leftLower, panel.rightLower, u), glm::mix(panel.leftUpper, panel.rightUpper, u),
                        v);
    };
    quad({point(left, low), point(right, low), point(right, high), point(left, high)}, color);
}

void drawHull(bool riding) {
    glBegin(GL_QUADS);
    for (std::size_t section = 0; section + 1 < kBody.size(); ++section) {
        for (int ring = 0; ring < kRings; ++ring) {
            const bool atDoor = kBody[section].z == kDoorBack;
            if (!riding && atDoor && ring >= 8 && ring <= 12) continue;
            const Surface panel{hullVertex(kBody[section + 1], ring), hullVertex(kBody[section], ring),
                                hullVertex(kBody[section], ring + 1), hullVertex(kBody[section + 1], ring + 1)};
            const glm::vec3 color = (ring == 11 || ring == 18) ? kBlue : kIvory;
            const bool cabinWindow = section >= 3 && section <= 9 && (ring == 1 || ring == 8) && !(atDoor && ring == 8);
            const bool cockpitWindow = section == 11 && ring >= 1 && ring < 9;
            if (riding && section >= 10 && section <= 12 && ring >= 1 && ring <= 8) continue;
            if (riding && section >= 4 && section <= 9 && (ring == 0 || ring == 1 || ring == 8 || ring == 9)) {
                subPanel(panel, 0, .08f, 0, 1, kInterior);
                subPanel(panel, .92f, 1, 0, 1, kInterior);
            } else if (cabinWindow) {
                subPanel(panel, 0.0f, 0.23f, 0.0f, 1.0f, color);
                subPanel(panel, 0.77f, 1.0f, 0.0f, 1.0f, color);
                subPanel(panel, 0.23f, 0.77f, 0.0f, 0.17f, color);
                subPanel(panel, 0.23f, 0.77f, 0.83f, 1.0f, color);
            } else {
                quad(panel, cockpitWindow ? kDark : color);
            }
        }
    }
    glEnd();
    for (const Section* cap : {&kBody.front(), &kBody.back()}) {
        const bool nose = cap->z > 0.0f;
        glColor3fv(&kIvory.x);
        glNormal3f(0.0f, 0.0f, nose ? 1.0f : -1.0f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex3f(0.0f, cap->y, cap->z);
        for (int j = 0; j <= kRings; ++j) {
            const glm::vec3 point = hullVertex(*cap, nose ? j : kRings - j);
            glVertex3fv(&point.x);
        }
        glEnd();
    }
}

std::array<glm::vec3, 4> sectionProfile(float x, float y, float leading, float trailing, float thickness) {
    const float chord = leading - trailing;
    return {{{x, y, leading},
             {x, y + thickness * 0.48f, leading - 0.32f * chord},
             {x, y, trailing},
             {x, y - thickness * 0.52f, leading - 0.37f * chord}}};
}

void drawWing() {
    const std::array profiles{
        sectionProfile(1.11f, 1.68f, 1.35f, -2.61f, 0.37f),
        sectionProfile(3.58f, 1.79f, -0.18f, -3.42f, 0.24f),
        sectionProfile(6.61f, 2.11f, -1.79f, -4.38f, 0.14f),
        sectionProfile(8.07f, 2.35f, -2.99f, -4.67f, 0.077f),
    };
    glBegin(GL_QUADS);
    for (std::size_t section = 0; section + 1 < profiles.size(); ++section) {
        for (std::size_t edge = 0; edge < 4; ++edge) {
            const std::size_t next = (edge + 1) % 4;
            quad({profiles[section][edge], profiles[section + 1][edge], profiles[section + 1][next],
                  profiles[section][next]},
                 edge < 2 ? kIvory : kSteel);
        }
    }
    quad({profiles.front()[3], profiles.front()[2], profiles.front()[1], profiles.front()[0]}, kSteel);
    quad({profiles.back()[0], profiles.back()[1], profiles.back()[2], profiles.back()[3]}, kBlue);
    glEnd();
}

void drawTail() {
    glBegin(GL_QUADS);
    const auto base = sectionProfile(0.0f, 3.18f, -5.00f, -8.54f, 0.26f);
    const auto up = sectionProfile(0.0f, 5.66f, -7.19f, -8.67f, 0.12f);
    for (int i = 0; i < 4; ++i) {
        const int j = (i + 1) % 4;
        glm::vec3 baseA = base[i];
        glm::vec3 baseB = base[j];
        glm::vec3 topA = up[i];
        glm::vec3 topB = up[j];
        baseA.x = baseA.y - 3.18f;
        baseB.x = baseB.y - 3.18f;
        topA.x = topA.y - 5.66f;
        topB.x = topB.y - 5.66f;
        baseA.y = baseB.y = 3.18f;
        topA.y = topB.y = 5.66f;
        quad({baseA, topA, topB, baseB}, kBlue);
    }
    glEnd();
    for (float side : {-1.0f, 1.0f}) {
        const auto root = sectionProfile(0.08f * side, 5.29f, -6.73f, -8.83f, 0.12f);
        const auto tip = sectionProfile(2.57f * side, 5.38f, -7.82f, -8.92f, 0.065f);
        glBegin(GL_QUADS);
        for (int i = 0; i < 4; ++i) {
            const int j = (i + 1) % 4;
            quad({root[i], tip[i], tip[j], root[j]}, kIvory);
        }
        quad({tip[0], tip[1], tip[2], tip[3]}, kBlue);
        glEnd();
    }
}

void drawEngine(float x) {
    drawBlock({{0.78f * x / std::fabs(x), 2.25f, -4.64f}, {1.41f, 0.251f, 0.87f}}, kBlue);
    const ModelMatrix engine;
    glTranslatef(x, 2.42f, -6.07f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glColor3fv(&kIvory.x);
    citylab::shapes::cylinder(0.58f, 1.82f, 18, false);
    glColor3fv(&kSteel.x);
    citylab::shapes::cylinder(0.592f, 0.12f, 18, false);
    glTranslatef(0.0f, 0.11f, 0.0f);
    glColor3fv(&kDark.x);
    citylab::shapes::disk(0.546f, 18);
    glTranslatef(0.0f, 1.68f, 0.0f);
    citylab::shapes::disk(0.53f, 18);
}

void drawGear(float x, float z, bool front) {
    const float radius = front ? 0.32f : 0.42f;
    drawBlock({{x, 0.66f, z}, {0.16f, 1.13f, 0.19f}}, kSteel);
    for (float side : {-1.0f, 1.0f}) {
        const ModelMatrix wheel;
        glTranslatef(x + side * 0.14f - 0.080f, radius, z);
        glRotatef(-90.0f, 0.0f, 0.0f, 1.0f);
        glColor3fv(&kDark.x);
        citylab::shapes::cylinder(radius, 0.17f, 14);
        glTranslatef(0.0f, 0.176f, 0.0f);
        glColor3fv(&kSteel.x);
        citylab::shapes::disk(radius * 0.50f, 12);
    }
}

constexpr Block kCabinFloor{{0.0f, kFloor - 0.085f, 0.10f}, {2.47f, 0.17f, 10.80f}};
constexpr Block kGangway{{-1.50f, kFloor - 0.08f, kStairsZ}, {0.83f, 0.16f, 1.51f}};
constexpr Block kConsole{{0.0f, 2.06f, 5.29f}, {2.05f, 0.96f, 0.58f}};

Block stairStep(int index) {
    const float height = kFloor * (index + 1) / (kSteps + 1);
    return {{kStairStart + (index + 0.5f) * kTread, height / 2.0f, kStairsZ}, {kTread, height, 1.48f}};
}

void drawBoardingStairs() {
    drawBlock(kGangway, kSteel);
    for (int index = 0; index < kSteps; ++index) {
        const Block step = stairStep(index);
        drawBlock(step, kDark);
        drawBlock({{step.center.x, step.size.y + 0.007f, kStairsZ}, {step.size.x - 0.028f, 0.017f, 1.43f}}, kSteel);
        drawBlock({{step.center.x - 0.16f, step.size.y + 0.019f, kStairsZ}, {0.048f, 0.011f, 1.41f}}, kLight);
    }
    for (float side : {-1.0f, 1.0f}) {
        const float z = kStairsZ + side * 0.75f;
        for (int index : {0, 3, 6}) {
            const Block step = stairStep(index);
            drawBlock({{step.center.x, step.size.y + 0.39f, z}, {0.041f, 0.81f, 0.049f}}, kSteel);
        }
        const Block first = stairStep(0);
        const Block last = stairStep(kSteps - 1);
        const ModelMatrix handrail;
        glTranslatef((first.center.x + last.center.x) / 2.0f, (first.size.y + last.size.y) / 2.0f + 0.80f, z);
        glRotatef(glm::degrees(std::atan2(last.size.y - first.size.y, last.center.x - first.center.x)), 0.0f, 0.0f,
                  1.0f);
        drawBlock({{0.0f, 0.0f, 0.0f}, {2.63f, 0.064f, 0.056f}}, kSteel);
    }
}

void drawSeat(float x, float z, bool pilot) {
    const ModelMatrix seat;
    glTranslatef(x, kFloor, z);
    const glm::vec3 trim = pilot ? kDark : kLeather;
    drawBlock({{0.0f, 0.16f, 0.0f}, {0.34f, 0.32f, 0.43f}}, kSteel);
    drawBlock({{0.0f, 0.42f, 0.0f}, {0.54f, 0.18f, 0.52f}}, trim);
    drawBlock({{0.0f, 0.76f, -0.25f}, {0.52f, 0.65f, 0.14f}}, trim);
    drawBlock({{0.0f, 1.08f, -0.23f}, {0.33f, 0.145f, 0.16f}}, trim);
    for (float side : {-1.0f, 1.0f}) {
        drawBlock({{side * 0.268f, 0.58f, -0.058f}, {0.063f, 0.086f, 0.42f}}, kInterior);
    }
}

void drawCabinDeck() {
    constexpr std::array<glm::vec2, 6> edges{{
        {-5.30f, 0.65f},
        {-4.18f, 0.96f},
        {-2.92f, 1.01f},
        {kDoorBack, 1.01f},
        {kDoorFront, 0.98f},
        {5.50f, 0.69f},
    }};
    glBegin(GL_QUADS);
    for (std::size_t section = 0; section + 1 < edges.size(); ++section) {
        const auto back = edges[section];
        const auto front = edges[section + 1];
        quad({{-front.y, kFloor, front.x},
              {front.y, kFloor, front.x},
              {back.y, kFloor, back.x},
              {-back.y, kFloor, back.x}},
             kInterior);
    }
    glEnd();
    drawPaving({-1.133f, kFloor + 0.006f, kStairsZ}, {0.44f, 1.48f}, kSteel);
}

// The passenger view uses moving scenery in the aircraft's local frame.
// The real cabin, the camera and its collision boxes stay aligned.
float ease(float x) {
    x = std::clamp(x, 0.f, 1.f);
    return x * x * (3 - 2 * x);
}

void flyover(GLuint skyline, float seconds) {
    using namespace surface;
    const float climb = ease((seconds - 5) / 8);
    const float descent = ease((seconds - 27) / 8);
    const float height = 7.24f * (climb - descent);
    const float ground = -height;
    // Integral of a six-second acceleration ramp with symmetric braking.
    const float t = std::min(seconds, kRideDuration - seconds);
    const float travel = t < 6 ? t * t / 12 : t - 3;
    const float distance = 6.5f * (seconds < kRideDuration * .5f ? travel : kRideDuration - 6 - travel);
    constexpr V graphiteSky{.045f, .055f, .14f};
    const V haze{.58f, .63f, .94f};
    const float horizon = -3.3f - .44f * height;
    for (int side = 0; side < 4; side++) {
        const ModelMatrix view;
        glRotatef(90.f * side, 0, 1, 0);
        const float shift = side == 1 ? -distance * .006f : side == 3 ? distance * .006f : 0;
        surface::quad(skyline, {-16, horizon, -16}, {32, 0, 0}, {0, 16, 0}, haze, white, 1, 1, shift);
        surface::quad(0, {-16, horizon + 16, -16}, {32, 0, 0}, {0, 11, 0}, V{.065f, .052f, .2f}, graphiteSky);
        surface::quad(0, {-16, -7.35f, -16}, {32, 0, 0}, {0, horizon + 7.35f, 0}, graphiteSky, graphiteSky);
    }
    horizontal(0, 0, 13 + horizon + 3, 0, 32, 32, graphiteSky, 1);
    horizontal(0, 0, ground, 0, 32, 32, {.08f, .1f, .18f}, 1);
    for (float side : {-1.f, 1.f}) {
        for (int i = 0; i < 16; ++i) {
            const float z = 15 - std::fmod(distance + i * 2, 32.f);
            horizontal(0, side * 3.4f, ground + .014f, z, .18f, .89f, white, 1);
            block({side * 4.85f, ground + .055f, z}, {.17f, .065f, .14f}, i % 3 ? V{.15f, .79f, 1} : V{1, .54f, .14f});
        }
        // Two rows at different speeds in perspective, with a clear runway.
        for (int row = 0; row < 2; row++)
            for (int i = 0; i < 11; ++i) {
                const float z = 14.3f - std::fmod(i * 2.6f + distance + row * 1.3f, 28.6f);
                const float x = side * (9.55f + row * 3.78f);
                const float scale = ease((14.3f - std::abs(z)) * .34f);
                const int id = i * 7 + row * 3 + (side > 0 ? 1 : 0);
                const float h = .18f + scale * (1.15f + .41f * (id % 10) + height * .61f);
                block({x, ground + h / 2, z}, {2.31f, h, 2.13f}, row ? V{.2f, .21f, .4f} : V{.13f, .19f, .32f});
                const V lights = id % 3 == 0 ? V{.99f, .49f, .65f} : V{.47f, .92f, 1};
                for (float y = .37f; y < h - .1f; y += .48f) {
                    surface::quad(0, {x - side * 1.16f, ground + y, z - .91f}, {0, 0, 1.82f}, {0, .097f, 0},
                                  lights * .34f, lights);
                    surface::quad(0, {x - 1, ground + y, z - 1.071f}, {2, 0, 0}, {0, .085f, 0}, lights * .45f,
                                  lights * .8f);
                }
                block({x, ground + h + .04f, z}, {.1f, .08f, .1f}, V{1, .05f, .12f});
            }
    }
}

void drawCabin(GLuint signs, float seconds) {
    drawCabinDeck();
    drawPaving({0.0f, kFloor + 0.005f, -0.05f}, {0.79f, 10.42f}, kBlue);
    for (float z : {-3.91f, -2.50f, -1.12f, 0.27f, 3.97f}) {
        for (float x : {-0.81f, 0.81f}) drawSeat(x, z, z > 3.90f);
    }
    for (float x : {-0.76f, 0.76f}) {
        drawBlock({{x, 3.43f, -0.84f}, {0.39f, 0.16f, 7.27f}}, kInterior);
        drawBlock({{x, 3.344f, -0.84f}, {0.063f, 0.024f, 6.94f}}, kLight);
    }
    drawBlock(kConsole, kDark);
    for (float x : {-0.62f, 0.0f, 0.62f}) {
        drawBlock({{x, 2.40f, 4.99f}, {0.43f, 0.231f, 0.039f}}, kBlue);
        for (float height : {2.36f, 2.42f, 2.47f}) {
            drawBlock({{x, height, 4.966f}, {0.21f, 0.014f, 0.011f}}, kLight);
        }
    }
    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    const int panel = seconds < 0 ? 24 : seconds < 12 ? 25 : seconds < 28 ? 26 : 27;
    drawBlock({{1.25f, 2.20f, kStairsZ}, {.20f, .49f, .95f}}, kDark);
    drawBlock({{1.40f, 2.20f, kStairsZ}, {.20f, .24f, .62f}}, kSteel);
    drawSign(signs, panel, {1.14f, 2.20f, kStairsZ}, .88f, -90);
    drawSign(signs, panel, {0, 2.16f, 4.79f}, .84f, 180);
    drawSign(signs, panel, {0, 2.34f, -5.015f}, 1.08f);
    glPopAttrib();
    drawBlock({{0.0f, 2.11f, -5.13f}, {2.03f, 1.43f, 0.18f}}, kInterior);
}

}  // namespace

void drawAircraft(const glm::vec3& position, GLuint signs, GLuint skyline, float seconds) {
    const ModelMatrix airplane;
    glTranslatef(position.x, position.y, position.z);
    const bool riding = seconds >= 0;
    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT);
    if (riding) {
        glDisable(GL_LIGHTING);
        flyover(skyline, seconds);
    }
    drawHull(riding);
    drawWing();
    {
        const ModelMatrix portWing;
        glScalef(-1.0f, 1.0f, 1.0f);
        drawWing();
    }
    drawTail();
    for (float side : {-1.0f, 1.0f}) {
        drawEngine(1.62f * side);
        drawGear(2.04f * side, -1.70f, false);
    }
    drawGear(0.0f, 5.17f, true);
    drawCabin(signs, seconds);
    if (!riding) drawBoardingStairs();
    glPopAttrib();
}

void addAircraftColliders(citylab::Context& ctx, const glm::vec3& position) {
    const auto add = [&](const Block& part) { addBlockCollider(ctx, position, part); };
    add(stairStep(0));
    for (int index = 2; index < kSteps; index += 2) {
        Block pair = stairStep(index);
        pair.center.x -= kTread * .5f;
        pair.size.x *= 2;
        add(pair);
    }
    add(kGangway);
    add(kCabinFloor);
    add(kConsole);
    add({{1.39f, 1.98f, 0.11f}, {0.24f, 2.02f, 10.8f}});
    add({{-1.39f, 1.98f, (-5.29f + kDoorBack) / 2.0f}, {0.24f, 2.02f, kDoorBack + 5.29f}});
    add({{-1.39f, 1.98f, (5.51f + kDoorFront) / 2.0f}, {0.24f, 2.02f, 5.51f - kDoorFront}});
    add({{0.0f, 2.06f, -5.15f}, {2.48f, 1.74f, 0.19f}});
    add({{0.0f, 3.74f, 0.04f}, {2.48f, 0.16f, 10.32f}});
    for (float x : {-0.81f, 0.81f}) {
        add({{x, kFloor + 0.53f, -1.82f}, {0.60f, 1.06f, 4.82f}});
        add({{x, kFloor + 0.53f, 3.97f}, {0.60f, 1.06f, 0.64f}});
    }
}

}  // namespace team07
