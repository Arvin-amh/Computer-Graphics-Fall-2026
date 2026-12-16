#include "SquareGarden.h"
#include "Geometry.h"

#include <array>
#include <cmath>
#include <utility>

namespace team21 {
namespace {

constexpr Color foliage{0.32f, 0.43f, 0.24f};
constexpr Color paleFoliage{0.46f, 0.51f, 0.28f};
constexpr Color soil{0.31f, 0.27f, 0.20f};
constexpr Color water{0.32f, 0.56f, 0.57f};
constexpr Color palePaving{0.76f, 0.71f, 0.61f};
constexpr Color borderPaving{0.57f, 0.51f, 0.44f};
constexpr Color cypressGreen{0.19f, 0.33f, 0.24f};
constexpr Color flowerYellow{0.80f, 0.58f, 0.23f};
constexpr Color flowerRed{0.56f, 0.29f, 0.31f};
constexpr Color benchWood{0.43f, 0.28f, 0.16f};
constexpr float tau = 6.28318531f;
constexpr int basinSlices = 24;
constexpr float fountainX = -11.5f, fountainZ = 11.0f;
constexpr float sundialX = 11.5f, sundialZ = 11.0f;
constexpr float islandX = 9.65f, islandZ = 24.7f;
constexpr float binX = 21.0f, binZ = 17.9f;
constexpr Color bronze{0.38f, 0.27f, 0.16f};
constexpr Color bark{0.34f, 0.24f, 0.16f};

struct Bed {
    float x, z, width, depth;
    bool hasTree = false;
};

constexpr Bed beds[] = {
    {-12.5f, 43.5f, 7.5f, 3.2f, true}, {12.5f, 43.5f, 7.5f, 3.2f, true},
    {-25.0f, 45.0f, 12.0f, 3.3f}, {25.0f, 45.0f, 12.0f, 3.3f},
    {-21.0f, 7.5f, 5.0f, 7.0f}, {21.0f, 7.5f, 5.0f, 7.0f},
    {-33.0f, 0.0f, 2.4f, 12.0f}, {33.0f, 0.0f, 2.4f, 12.0f},
    {-33.0f, -14.0f, 2.4f, 8.5f}, {33.0f, -14.0f, 2.4f, 8.5f},
    {-27.0f, -34.0f, 9.0f, 7.0f, true}, {27.0f, -34.0f, 9.0f, 7.0f, true},
    {-7.5f, -35.0f, 7.0f, 8.0f}, {7.5f, -35.0f, 7.0f, 8.0f},
};

constexpr float lampRows[] = {8.0f, 23.0f, 39.0f};
constexpr glm::vec2 bollards[] = {
    {-5.6f, 46.0f}, {5.6f, 46.0f},
    {-19.6f, 33.9f}, {19.6f, 33.9f},
    {-22.2f, 12.65f}, {22.2f, 12.65f},
    {-22.2f, 18.35f}, {22.2f, 18.35f},
    {-10.0f, -44.0f}, {10.0f, -44.0f},
};

struct Tree {
    float x, z, base, spread, height, yaw;
    bool branching = false;
};

constexpr Tree trees[] = {
    {-12.5f, 43.5f, 0.63f, 2.95f, 7.6f, -21}, {12.5f, 43.5f, 0.63f, 2.85f, 7.9f, 43},
    {-13.7f, 30.8f, 0.12f, 3.35f, 8.6f, 30}, {13.7f, 30.8f, 0.12f, 3.15f, 8.2f, 103},
    {-15.7f, 21.3f, 0.12f, 3.50f, 9.2f, 53, true}, {15.7f, 21.3f, 0.12f, 3.65f, 9.5f, 144, true},
    {-10.3f, 1.8f, 0.12f, 3.15f, 8.4f, -47}, {10.3f, 1.8f, 0.12f, 3.04f, 8.0f, 75},
    {-27.3f, 8.8f, 0.12f, 3.15f, 8.0f, 115}, {27.3f, 8.8f, 0.12f, 3.28f, 8.5f, -38},
    {-27.0f, -34.0f, 0.63f, 3.20f, 8.6f, -92}, {27.0f, -34.0f, 0.63f, 3.25f, 9.0f, 10},
};

void foliageVertex(float radius, float height, float angle) {
    const float x = radius * std::cos(angle);
    const float z = -radius * std::sin(angle);
    glNormal3f(x, height, z);
    glVertex3f(x, height, z);
}

// The soil covers the lower surface of each shrub.
void shrubCanopy() {
    constexpr int slices = 8;
    glBegin(GL_QUAD_STRIP);
    for (int slice = 0; slice <= slices; ++slice) {
        const float angle = tau * slice / slices;
        foliageVertex(0.82f, 0.52f, angle);
        foliageVertex(0.91f, -0.49f, angle);
    }
    glEnd();
    glBegin(GL_TRIANGLE_FAN);
    foliageVertex(0, 1, 0);
    for (int slice = 0; slice <= slices; ++slice) {
        foliageVertex(0.82f, 0.52f, tau * slice / slices);
    }
    glEnd();
}
void flowerBloom(float x, float baseY, float z,
                 float halfWidth, float halfDepth,
                 float height, Color petals) {
    color(petals);

    glVertex3f(x - halfWidth, baseY, z - halfDepth);
    glVertex3f(x, baseY + height, z);
    glVertex3f(x + halfWidth, baseY, z - halfDepth);

    glVertex3f(x - halfWidth, baseY, z + halfDepth);
    glVertex3f(x + halfWidth, baseY, z + halfDepth);
    glVertex3f(x, baseY + height, z);
}

void planter(const Bed& bed) {
    box(bed.x, 0.28f, bed.z, bed.width, 0.56f, bed.depth, baseStone);
    box(bed.x, 0.56f, bed.z, bed.width + 0.13f, 0.12f, bed.depth + 0.13f, trim);
    rectangle(bed.x, 0.625f, bed.z, bed.width - 0.35f, bed.depth - 0.35f, soil);
    for (int plant = -1; plant <= 1; ++plant) {
        if (plant == 0 && bed.hasTree) continue;
        const float spread = 0.27f * bed.width * plant;
        glPushMatrix();
        glTranslatef(bed.x + spread, 0.95f, bed.z);
        glScalef(bed.width >= 7 ? 1.48f : 0.20f * bed.width, plant == 0 ? 1.15f : 0.73f, 0.62f);
        color(plant == 0 ? paleFoliage : foliage);
        shrubCanopy();
        glPopMatrix();
    }
    glNormal3f(0, 1, 0);
glBegin(GL_TRIANGLES);

for (float side : {-1.0f, 1.0f}) {
    for (int flower = -2; flower <= 2; ++flower) {
        const float x = bed.x + flower * bed.width / 7;
        const float z = bed.z + side * (bed.depth / 2 - 0.36f);

        flowerBloom(
            x, 0.68f, z,
            0.15f, 0.12f, 0.16f,
            flower % 2 == 0 ? flowerYellow : flowerRed
        );
    }
}

glEnd();
}

void plazaLamp(const Appearance& appearance) {
    box(0, 0.14f, 0, 0.46f, 0.28f, 0.46f, baseStone);
    box(0, 1.49f, 0, 0.13f, 2.5f, 0.13f, metal);
    box(0, 2.78f, 0.27f, 0.10f, 0.12f, 0.57f, metal);
    box(0, 2.66f, 0.54f, 0.44f, 0.13f, 0.44f, metal);
    glow(appearance, Accent::lens);
    box(0, 2.49f, 0.54f, 0.35f, 0.22f, 0.35f, trim);
    glow(appearance, Accent::off);
    box(0, 2.35f, 0.54f, 0.40f, 0.07f, 0.40f, metal);
}

void bollard(glm::vec2 position, const Appearance& appearance) {
    const float x = position.x, z = position.y;
    box(x, 0.175f, z, 0.38f, 0.35f, 0.38f, baseStone);
    box(x, 0.43f, z, 0.22f, 0.28f, 0.22f, metal);
    glow(appearance, Accent::lens);
    box(x, 0.62f, z, 0.24f, 0.13f, 0.24f, trim);
    glow(appearance, Accent::off);
    box(x, 0.715f, z, 0.31f, 0.07f, 0.31f, metal);
}

void softGroundDisc(float x, float y, float z, float radius, Color tint, float opacity) {
    constexpr int segments = 16;
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(tint.red, tint.green, tint.blue, opacity);
    glVertex3f(x, y, z);
    glColor4f(tint.red, tint.green, tint.blue, 0);
    for (int step = 0; step <= segments; ++step) {
        const float angle = -tau * step / segments;
        glVertex3f(x + radius * std::cos(angle), y, z + radius * std::sin(angle));
    }
    glEnd();
}

void drawGroundAccents(bool night) {
    glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    if (night) {
        constexpr auto tint = warmWhite(1);
        for (float side : {-1.0f, 1.0f}) {
            for (float z : lampRows) softGroundDisc(side * 4.7f, 0.115f, z, 5.2f, tint, 0.34f);
        }
        for (const auto& position : bollards) {
            softGroundDisc(position.x, 0.115f, position.y, 3.7f, tint, 0.27f);
        }
        softGroundDisc(fountainX, 0.115f, fountainZ, 5.0f, tint, 0.37f);
        softGroundDisc(sundialX, 0.115f, sundialZ, 4.0f, tint, 0.26f);
    } else {
        constexpr Color shade{0.20f, 0.23f, 0.14f};
        for (const Tree& tree : trees) {
            softGroundDisc(tree.x + 0.62f, 0.097f, tree.z + 0.27f, tree.spread * 1.1f, shade, 0.36f);
        }
    }
    glPopAttrib();
}

void pavingRing(float x, float z, float inner, float outer) {
    constexpr int stones = 24;
    constexpr float y = 0.069f;
    glNormal3f(0, 1, 0);
    glBegin(GL_QUADS);
    for (int stoneIndex = 0; stoneIndex < stones; ++stoneIndex) {
        const float start = tau * stoneIndex / stones + 0.009f;
        const float end = tau * (stoneIndex + 1) / stones - 0.009f;
        const float ax = std::cos(start), az = std::sin(start);
        const float bx = std::cos(end), bz = std::sin(end);
        color(stoneIndex % 3 == 0 ? borderPaving : palePaving);
        glVertex3f(x + inner * ax, y, z + inner * az);
        glVertex3f(x + inner * bx, y, z + inner * bz);
        glVertex3f(x + outer * bx, y, z + outer * bz);
        glVertex3f(x + outer * ax, y, z + outer * az);
    }
    glEnd();
}

void seatingBay(float side) {
    rectangle(side * 19.9f, 0.073f, 15.5f, 6.5f, 6.85f, borderPaving);
    for (int slab = -2; slab <= 2; ++slab) {
        rectangle(side * 19.9f, 0.081f, 15.5f + 1.32f * slab, 6.26f, 1.27f,
                  slab % 2 == 0 ? palePaving : stone);
    }

    glPushMatrix();
    glTranslatef(side * 21, 0.081f, 15.5f);
    glRotatef(side * -90, 0, 1, 0);
    for (float x : {-1.0f, 1.0f}) {
        box(x, 0.22f, 0, 0.29f, 0.44f, 0.58f, baseStone);
        box(x, 0.63f, -0.23f, 0.12f, 0.59f, 0.13f, metal);
    }
    for (float z : {-0.20f, 0.0f, 0.20f}) {
        box(0, 0.46f, z, 2.63f, 0.075f, 0.17f, benchWood);
    }
    for (float y : {0.70f, 0.88f}) {
        box(0, y, -0.24f, 2.63f, 0.12f, 0.077f, benchWood);
    }
    glPopMatrix();
}

glm::mat3 rotationY(float angle) {
    const float c = std::cos(angle), s = std::sin(angle);
    return {c, 0, -s, 0, 1, 0, s, 0, c};
}
void basinVertex(
    const glm::mat3& rotation,
    const glm::vec2& point,
    const glm::vec3& normal
) {
    const glm::vec3 rotatedNormal = rotation * normal;
    const glm::vec3 vertex = rotation * glm::vec3(point, 0);

    glNormal3f(rotatedNormal.x, rotatedNormal.y, rotatedNormal.z);
    glVertex3f(vertex.x, vertex.y, vertex.z);
}

void basinBand(
    const glm::vec2& a,
    const glm::vec2& b,
    const std::array<glm::mat3, basinSlices>& rotations,
    Color surfaceColor
) {
    const glm::vec2 tangent = b - a;
    const glm::vec3 normal = glm::normalize(
        glm::vec3(tangent.y, -tangent.x, 0)
    );

    color(surfaceColor);

    for (int slice = 0; slice < basinSlices; ++slice) {
        const auto& left = rotations[slice];
        const auto& right = rotations[(slice + 1) % basinSlices];

        basinVertex(left, a, normal);
        basinVertex(right, a, normal);
        basinVertex(right, b, normal);
        basinVertex(left, b, normal);
    }
}

void revolvedBasin() {
    // The section follows the solid base, molded lip, and inner bowl back to the axis.
    constexpr std::array<glm::vec2, 15> profile{{
        {0, 0}, {2.84f, 0}, {3.04f, 0.10f}, {3.22f, 0.16f}, {3.20f, 0.24f},
        {3.04f, 0.29f}, {2.99f, 0.43f}, {3.13f, 0.49f}, {3.15f, 0.59f}, {3.08f, 0.67f},
        {2.90f, 0.66f}, {2.82f, 0.59f}, {2.84f, 0.46f}, {2.72f, 0.35f}, {0, 0.35f},
    }};

    std::array<glm::mat3, basinSlices> rotations{};

    for (int slice = 0; slice < basinSlices; ++slice) {
        rotations[slice] = rotationY(tau * slice / basinSlices);
    }

    glBegin(GL_QUADS);

    for (std::size_t band = 1; band < profile.size(); ++band) {
        const Color surfaceColor =
            band < 5 ? baseStone :
            band < 10 ? trim :
                        stone;

        basinBand(
            profile[band - 1],
            profile[band],
            rotations,
            surfaceColor
        );
    }

    glEnd();
}

void fountain(const Appearance& appearance) {
    glPushMatrix();
    glTranslatef(fountainX, 0.055f, fountainZ);
    revolvedBasin();
    glTranslatef(0, 0.463f, 0);
    color(water);
    citylab::shapes::disk(2.84f, 24);
    color(stone);
    citylab::shapes::cylinder(0.52f, 0.81f, 12);
    glTranslatef(0, 0.70f, 0);
    color(baseStone);
    citylab::shapes::cylinder(0.84f, 0.13f, 14);
    glTranslatef(0, 0.13f, 0);
    color(trim);
    citylab::shapes::torus(0.73f, 0.13f, 16, 5);
    color(water);
    glow(appearance, Accent::water);
    citylab::shapes::cylinder(0.68f, 0.025f, 14);
    glow(appearance, Accent::off);
    glPopMatrix();
}

void sundial() {
    pavingRing(sundialX, sundialZ, 1.77f, 2.45f);
    glPushMatrix();
    glTranslatef(sundialX, 0.055f, sundialZ);
    color(baseStone);
    citylab::shapes::cylinder(1.71f, 0.17f, 12);
    glTranslatef(0, 0.17f, 0);
    color(stone);
    citylab::shapes::cylinder(1.35f, 0.14f, 12);
    glTranslatef(0, 0.14f, 0);
    color(trim);
    citylab::shapes::cylinder(0.61f, 0.18f, 8);
    glTranslatef(0, 0.17f, 0);
    color(stone);
    citylab::shapes::cylinder(0.42f, 0.78f, 8);
    glTranslatef(0, 0.72f, 0);
    color(bronze);
    citylab::shapes::cylinder(0.93f, 0.11f, 20);
    glTranslatef(0, 0.114f, 0);
    color(palePaving);
    citylab::shapes::disk(0.86f, 20);

    color(bronze);
    glNormal3f(0, 1, 0);
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < 12; ++i) {
        const float angle = tau * i / 12;
        const float x = std::cos(angle), z = std::sin(angle);
        glVertex3f(0.81f * x - 0.024f * z, 0.009f, 0.81f * z + 0.024f * x);
        glVertex3f(0.81f * x + 0.024f * z, 0.009f, 0.81f * z - 0.024f * x);
        glVertex3f(0.69f * x, 0.009f, 0.69f * z);
    }
    glNormal3f(1, 0, 0);
    glVertex3f(0.045f, 0, -0.57f); glVertex3f(0.045f, 0.44f, -0.45f); glVertex3f(0.045f, 0, 0.57f);
    glNormal3f(-1, 0, 0);
    glVertex3f(-0.045f, 0, -0.57f); glVertex3f(-0.045f, 0, 0.57f); glVertex3f(-0.045f, 0.44f, -0.45f);
    glEnd();
    glBegin(GL_QUADS);
    glNormal3f(0, 0.92f, 0.40f);
    glVertex3f(-0.045f, 0, 0.57f); glVertex3f(0.045f, 0, 0.57f);
    glVertex3f(0.045f, 0.44f, -0.45f); glVertex3f(-0.045f, 0.44f, -0.45f);
    glNormal3f(0, 0.26f, -0.96f);
    glVertex3f(0.045f, 0, -0.57f); glVertex3f(-0.045f, 0, -0.57f);
    glVertex3f(-0.045f, 0.44f, -0.45f); glVertex3f(0.045f, 0.44f, -0.45f);
    glEnd();
    glPopMatrix();
}

void flowerIsland(float x) {
    glPushMatrix();
    glTranslatef(x, 0.055f, islandZ);
    color(baseStone);
    citylab::shapes::cylinder(1.62f, 0.46f, 8);
    glTranslatef(0, 0.39f, 0);
    color(trim);
    citylab::shapes::cylinder(1.73f, 0.14f, 8);
    glTranslatef(0, 0.144f, 0);
    color(soil);
    citylab::shapes::disk(1.46f, 8);
    glNormal3f(0, 1, 0);
glBegin(GL_TRIANGLES);

for (int ring = 1; ring <= 3; ++ring) {
    for (int flower = 0; flower < ring * 6; ++flower) {
        const float angle = tau * flower / (ring * 6) + 0.2f * ring;
        const float a = 0.39f * ring * std::cos(angle);
        const float b = 0.39f * ring * std::sin(angle);

        flowerBloom(
            a, 0.06f, b,
            0.16f, 0.12f, 0.21f,
            (flower + ring) % 3 == 0 ? flowerYellow : flowerRed
        );
    }
}

glEnd();
    glPopMatrix();
}

void litterBin(float x) {
    glPushMatrix();
    glTranslatef(x, 0.081f, binZ);
    color(bronze);
    citylab::shapes::cylinder(0.29f, 0.69f, 8);
    glTranslatef(0, 0.69f, 0);
    color(metal);
    citylab::shapes::cylinder(0.34f, 0.10f, 8);
    glTranslatef(0, 0.104f, 0);
    color({0.105f, 0.11f, 0.10f});
    citylab::shapes::disk(0.19f, 8);
    glPopMatrix();
}

void cypress(float x, float z, float height) {
    glPushMatrix();
    glTranslatef(x, 0.52f, z);
    color(soil);
    citylab::shapes::cylinder(0.14f, height * 0.25f, 6);
    glTranslatef(0, height * 0.39f, 0);
    glScalef(0.67f, height * 0.33f, 0.64f);
    color(cypressGreen);
    citylab::shapes::sphere(1, 8, 6);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(x, 0.52f + height * 0.55f, z);
    color(foliage);
    citylab::shapes::cone(0.56f, height * 0.47f, 8);
    glPopMatrix();
}

void treeWell(const Tree& tree) {
    constexpr int segments = 10;
    constexpr float inner = 0.92f, outer = 1.18f;
    glPushMatrix();
    glTranslatef(tree.x, tree.base, tree.z);
    color(soil);
    citylab::shapes::disk(inner, segments);
    glNormal3f(0, 1, 0);
    glBegin(GL_QUADS);
    for (int segment = 0; segment < segments; ++segment) {
        const float a = -tau * segment / segments;
        const float b = -tau * (segment + 1) / segments;
        color(segment % 2 == 0 ? trim : stone);
        glVertex3f(std::cos(a) * outer, 0, std::sin(a) * outer);
        glVertex3f(std::cos(b) * outer, 0, std::sin(b) * outer);
        glVertex3f(std::cos(b) * inner, 0, std::sin(b) * inner);
        glVertex3f(std::cos(a) * inner, 0, std::sin(a) * inner);
    }
    glEnd();
    glPopMatrix();
}

void crownLobe(float x, float y, float z, float w, float h, float d, Color leaves) {
    constexpr int slices = 7;
    constexpr float shoulder = 0.70710678f;
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(w, h, d);
    color(leaves);

    // Keep the sphere's three latitude rings and draw real triangles at the poles.
    constexpr float heights[] = {-shoulder, 0, shoulder};
    constexpr float radii[] = {shoulder, 1, shoulder};
    for (int ring = 1; ring < 3; ++ring) {
        glBegin(GL_QUAD_STRIP);
        for (int slice = 0; slice <= slices; ++slice) {
            const float angle = tau * slice / slices;
            foliageVertex(radii[ring], heights[ring], angle);
            foliageVertex(radii[ring - 1], heights[ring - 1], angle);
        }
        glEnd();
    }
    for (float pole : {-1.0f, 1.0f}) {
        glBegin(GL_TRIANGLE_FAN);
        foliageVertex(0, pole, 0);
        for (int slice = 0; slice <= slices; ++slice) {
            foliageVertex(shoulder, pole * shoulder, pole * tau * slice / slices);
        }
        glEnd();
    }
    glPopMatrix();
}

constexpr int branchingDepth = 2;

void recursiveBranch(float length, float radius, float crownSize, int remainingDepth) {
    color(bark);
    citylab::shapes::cylinder(radius, length, 6, false);

    glPushMatrix();
    glTranslatef(0, length, 0);
    if (remainingDepth == 0) {
        crownLobe(0, 0.47f, 0, crownSize, 0.77f * crownSize, 0.84f * crownSize, paleFoliage);
    } else {
        for (float side : {-1.0f, 1.0f}) {
            glPushMatrix();
            glRotatef(side * 28, 0, 1, 0);
            glRotatef(side * 31, 0, 0, 1);
            // Each child starts at the end of its parent, in the parent's frame.
            recursiveBranch(length * 0.57f, radius * 0.62f, crownSize, remainingDepth - 1);
            glPopMatrix();
        }
    }
    glPopMatrix();
}

void drawBranchingTree(const Tree& tree) {
    recursiveBranch(
        tree.height * 0.45f,
        0.27f,
        tree.spread * 0.58f,
        branchingDepth
    );
}

void drawLayeredTree(const Tree& tree) {
    const float h = tree.height;
    const float r = tree.spread;

    color(bark);
    citylab::shapes::cylinder(0.27f, h * 0.61f, 6);

    for (float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(0, h * 0.33f, 0);
        glRotatef(side * 37, 0, 0, 1);
        citylab::shapes::cone(0.19f, h * 0.39f, 6);
        glPopMatrix();
    }

    crownLobe(
        -0.45f * r, 0.69f * h, 0.13f * r,
        0.64f * r, 0.225f * h, 0.70f * r,
        foliage
    );

    crownLobe(
        0.51f * r, 0.72f * h, 0.12f * r,
        0.61f * r, 0.22f * h, 0.68f * r,
        {0.26f, 0.40f, 0.21f}
    );

    crownLobe(
        0, 0.81f * h, -0.23f * r,
        0.74f * r, 0.19f * h, 0.73f * r,
        {0.39f, 0.51f, 0.24f}
    );
}

void matureTree(const Tree& tree) {
    if (tree.base < 0.5f) {
        treeWell(tree);
    }

    glPushMatrix();
    glTranslatef(tree.x, tree.base, tree.z);
    glRotatef(tree.yaw, 0, 1, 0);

    if (tree.branching) {
        drawBranchingTree(tree);
    } else {
        drawLayeredTree(tree);
    }

    glPopMatrix();
}

void ironRailing(float x, float z, float width) {
    glPushMatrix();
    glTranslatef(x, 0, z);
    box(0, 0.15f, 0, width + 0.32f, 0.30f, 0.37f, baseStone);
    for (float side : {-1.0f, 1.0f}) {
        box(side * width / 2, 0.66f, 0, 0.52f, 1.32f, 0.58f, stone);
        box(side * width / 2, 1.31f, 0, 0.67f, 0.14f, 0.70f, trim);
    }
    for (float y : {0.50f, 0.99f}) box(0, y, 0, width, 0.055f, 0.075f, metal);
    color(metal);
    glBegin(GL_QUADS);
    glNormal3f(0, 0, 1);
    for (int bar = -12; bar <= 12; ++bar) {
        const float u = width * bar / 26.0f;
        glVertex3f(u - 0.018f, 0.30f, 0);
        glVertex3f(u + 0.018f, 0.30f, 0);
        glVertex3f(u + 0.018f, 1.14f, 0);
        glVertex3f(u - 0.018f, 1.14f, 0);
    }
    glEnd();
    glBegin(GL_TRIANGLES);
    for (int bar = -12; bar <= 12; ++bar) {
        const float u = width * bar / 26.0f;
        glVertex3f(u - 0.067f, 1.11f, 0);
        glVertex3f(u + 0.067f, 1.11f, 0);
        glVertex3f(u, 1.23f, 0);
    }
    glEnd();
    glPopMatrix();
}

void addCenteredCollider(
    citylab::Context& ctx,
    float x,
    float z,
    float halfWidth,
    float halfDepth,
    float bottom,
    float top
) {
    ctx.addCollider(
        {x - halfWidth, bottom, z - halfDepth},
        {x + halfWidth, top, z + halfDepth}
    );
}

}  // namespace

void drawSquareGarden(const Appearance& appearance) {
    // Plants use closed meshes and the beds face upward.
    glPushAttrib(GL_ENABLE_BIT | GL_POLYGON_BIT);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    for (const Bed& bed : beds) planter(bed);
    for (const Tree& tree : trees) matureTree(tree);
    glPopAttrib();
    pavingRing(fountainX, fountainZ, 3.24f, 4.0f);
    fountain(appearance);
    sundial();
    for (const auto& position : bollards) bollard(position, appearance);
    for (float side : {-1.0f, 1.0f}) {
        cypress(side * 21, 6.1f, 4.7f);
        cypress(side * 33, -2.0f, 5.2f);
        cypress(side * 7.5f, -35.0f, 4.0f);
        ironRailing(side * 25.0f, 47.15f, 16.0f);
        seatingBay(side);
        flowerIsland(side * islandX);
        litterBin(side * binX);

        // Dark stone borders lead from the crosswalk to the palace stair.
        rectangle(side * 4.02f, 0.061f, 12.8f, 0.28f, 24.9f, borderPaving);
        for (float z : {2.30f, 22.50f}) {
            rectangle(side * 11.6f, 0.063f, z, 14.7f, 0.32f, borderPaving);
        }
    }

    for (float side : {-1.0f, 1.0f}) {
        for (float z : lampRows) {
            glPushMatrix();
            glTranslatef(side * 5.5f, 0, z);
            glRotatef(side * -90, 0, 1, 0);
            glScalef(1, z == 8 ? 0.93f : 1.0f, 1);
            plazaLamp(appearance);
            glPopMatrix();
        }
        glPushMatrix();
        glTranslatef(side * 26, 0, -40.5f);
        glRotatef(180, 0, 1, 0);
        citylab::props::bench();
        glPopMatrix();
    }

    // Stone joints on the gate axis and a circular inlay in the forecourt.
    for (int joint = 0; joint < 10; ++joint) {
        rectangle(0, 0.105f, 27 + 2.35f * joint, 7.65f, 0.045f, baseStone);
    }
    glPushMatrix();
    glTranslatef(0, 0.068f, 8.0f);
    color(palePaving);
    citylab::shapes::disk(2.25f, 32);
    glTranslatef(0, 0.014f, 0);
    color(baseStone);
    citylab::shapes::disk(1.92f, 32);
    glPopMatrix();
    for (int ray = 0; ray < 8; ++ray) {
        glPushMatrix();
        glTranslatef(0, 0.094f, 8.0f);
        glRotatef(45.0f * ray, 0, 1, 0);
        color(palePaving);
        glNormal3f(0, 1, 0);
        glBegin(GL_TRIANGLES);
        glVertex3f(-0.15f, 0, 0.21f); glVertex3f(0, 0, 1.67f); glVertex3f(0.15f, 0, 0.21f);
        glEnd();
        glPopMatrix();
    }
    drawGroundAccents(appearance.night);
}

void addGardenColliders(citylab::Context& ctx) {
    // Planter collision boundaries.
    for (const Bed& bed : beds) {
        addCenteredCollider(
            ctx,
            bed.x, bed.z,
            bed.width / 2,
            bed.depth / 2,
            0, 0.62f
        );
    }

    // Tree trunk collision boundaries.
    for (const Tree& tree : trees) {
        constexpr float radius = 0.29f;

        addCenteredCollider(
            ctx,
            tree.x, tree.z,
            radius, radius,
            tree.base,
            tree.base + tree.height * 0.62f
        );
    }

    // Garden railings.
    for (float side : {-1.0f, 1.0f}) {
        addCenteredCollider(
            ctx,
            side * 25, 47.15f,
            8.27f, 0.29f,
            0, 1.38f
        );
    }

    // Bollards.
    for (const auto& position : bollards) {
        addCenteredCollider(
            ctx,
            position.x, position.y,
            0.19f, 0.19f,
            0, 0.75f
        );
    }

    // Sundial.
    addCenteredCollider(
        ctx,
        sundialX, sundialZ,
        0.92f, 0.92f,
        0, 1.70f
    );

    // Flower islands and litter bins.
    for (float side : {-1.0f, 1.0f}) {
        const float island = side * islandX;

        addCenteredCollider(
            ctx,
            island, islandZ,
            1.48f, 1.48f,
            0, 0.59f
        );

        const float bin = side * binX;

        addCenteredCollider(
            ctx,
            bin, binZ,
            0.30f, 0.30f,
            0, 0.88f
        );
    }

    // Seating benches.
    for (float side : {-1.0f, 1.0f}) {
        addCenteredCollider(
            ctx,
            side * 21, 15.5f,
            0.29f, 1.31f,
            0, 1.0f
        );
    }

    // Approximate the round fountain using three overlapping strips.
    for (int strip = -1; strip <= 1; ++strip) {
        const float span = strip == 0 ? 3.17f : 2.40f;
        const float x = fountainX + 1.95f * strip;

        addCenteredCollider(
            ctx,
            x, fountainZ,
            0.99f, span,
            0, 0.69f
        );
    }
}

}  // namespace team21
