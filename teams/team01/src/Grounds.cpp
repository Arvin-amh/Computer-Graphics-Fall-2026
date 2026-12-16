#include "CampusGeometry.h"
#include "Constellations.h"
#include "Plot.h"

namespace team01 {
namespace {

using namespace mesh;
using namespace citylab;

constexpr float pavilionHalfDepth = 5.3f;
constexpr float pavilionFloor = 0.14f;
constexpr float pavilionColumnX = 4.65f;
constexpr float pavilionColumnZ = 3.75f;

void face(glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d) {
    const auto normal = glm::normalize(glm::cross(b - a, c - a));
    glNormal3f(normal.x, normal.y, normal.z);
    for (const auto p : {a, b, c, d}) glVertex3f(p.x, p.y, p.z);
}

void drawPavilionRoof() {
    // Folded roof profile, extruded along z with a closed soffit and fascia.
    constexpr glm::vec2 profile[] = {
        {-5.75f, 4.40f}, {-4.20f, 4.64f}, {-2.15f, 5.36f}, {0.0f, 6.78f},
        {2.15f, 5.36f}, {4.20f, 4.64f}, {5.75f, 4.40f},
    };
    constexpr float thickness = 0.23f;
    constexpr int bays = sizeof(profile) / sizeof(profile[0]) - 1;
    glBegin(GL_QUADS);
    for (int i = 0; i < bays; ++i) {
        const auto a = profile[i], b = profile[i + 1];
        const float z = pavilionHalfDepth;
        const glm::vec3 al{a.x, a.y, -z}, ar{a.x, a.y, z};
        const glm::vec3 bl{b.x, b.y, -z}, br{b.x, b.y, z};
        constexpr glm::vec3 down{0.0f, -thickness, 0.0f};
        tint(i % 2 == 0 ? navy : Color{0.22f, 0.33f, 0.40f});
        face(ar, br, bl, al);
        tint(limestone);
        face(al + down, bl + down, br + down, ar + down);
        tint(bronze);
        face(ar + down, br + down, br, ar);
        face(al, bl, bl + down, al + down);
        if (i == 0) face(al + down, ar + down, ar, al);
        if (i == bays - 1) face(br + down, bl + down, bl, br);
    }
    glEnd();
}

void drawMeridianPavilion(float z) {
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, z);
    tint(limestone);
    box(0.0f, pavilionFloor * 0.5f, 0.0f, 11.6f, pavilionFloor, 10.85f);
    tint(navy);
    box(0.0f, 0.142f, 0.0f, 10.90f, 0.022f, 9.95f);
    tint(bronze);
    stroke(0.0f, -4.85f, 0.0f, 4.85f, 0.157f, 0.11f);
    for (int i = -4; i <= 4; ++i) {
        const float halfLength = i % 2 == 0 ? 0.57f : 0.34f;
        stroke(-halfLength, static_cast<float>(i), halfLength, static_cast<float>(i), 0.159f, 0.048f);
    }
    for (const float x : {-pavilionColumnX, pavilionColumnX}) {
        for (const float pz : {-pavilionColumnZ, 0.0f, pavilionColumnZ}) {
            tint(limestone);
            box(x, 0.37f, pz, 0.66f, 0.46f, 0.66f);
            tint(navy);
            box(x, 2.45f, pz, 0.33f, 3.77f, 0.33f);
            tint(bronze);
            box(x, 4.25f, pz, 0.54f, 0.13f, 0.54f);
        }
        tint(navy);
        box(x, 4.35f, 0.0f, 0.26f, 0.26f, 9.85f);
    }
    drawPavilionRoof();
    glPopMatrix();
}

constexpr float viewingPadRadius = 3.52f;

void drawViewingTelescope(float x, float z, float yaw) {
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    glRotatef(yaw, 0.0f, 1.0f, 0.0f);
    tint(limestone);
    shapes::cylinder(viewingPadRadius, 0.12f, 30);
    tint(navy);
    disk(0.0f, 0.126f, 0.0f, 3.23f, 30);
    tint(bronze);
    ring(2.84f, 2.91f, 0.13f, 30);
    glTranslatef(0.0f, 0.12f, 0.0f);
    tint(limestone);
    shapes::cylinder(0.54f, 0.19f, 16);
    tint(navy);
    shapes::cylinder(0.19f, 1.49f, 12);
    for (const float side : {-1.0f, 1.0f}) {
        box(side * 0.28f, 1.43f, 0.0f, 0.16f, 0.54f, 0.24f);
    }

    glTranslatef(0.0f, 1.64f, 0.0f);
    glRotatef(54.0f, 1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, -0.75f, 0.0f);
    tint(limestone);
    shapes::cylinder(0.215f, 1.62f, 16);
    glTranslatef(0.0f, 1.55f, 0.0f);
    tint(bronze);
    shapes::cylinder(0.27f, 0.20f, 16);
    glTranslatef(0.0f, 0.201f, 0.0f);
    tint(teal);
    shapes::disk(0.20f, 16);
    glPopMatrix();
}

void drawSundial(float x, float z) {
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    tint(limestone);
    shapes::cylinder(3.12f, 0.14f, 36);
    tint(navy);
    ring(2.65f, 2.94f, 0.145f);
    tint(limestone);
    disk(0.0f, 0.15f, 0.0f, 2.60f);
    tint(bronze);
    ring(2.53f, 2.58f, 0.154f);
    constexpr float sinLatitude = 0.58f;
    for (int hour = -6; hour <= 6; ++hour) {
        const float angle = pi * hour / 12.0f;
        const float markAngle = std::atan2(sinLatitude * std::sin(angle), std::cos(angle));
        const float dx = std::sin(markAngle), dz = -std::cos(markAngle);
        stroke(dx * 1.95f, dz * 1.95f, dx * 2.45f, dz * 2.45f, 0.160f, 0.066f);
    }

    // Solid bronze gnomon. The upper edge rises along the marked meridian.
    constexpr float w = 0.11f;
    constexpr glm::vec3 a{-w, 0.16f, -1.32f}, b{-w, 0.16f, 1.21f}, c{-w, 1.91f, -1.32f};
    constexpr glm::vec3 right{2.0f * w, 0.0f, 0.0f};
    glBegin(GL_QUADS);
    face(a, c, c + right, a + right);
    face(b, b + right, c + right, c);
    face(a, a + right, b + right, b);
    glEnd();
    glBegin(GL_TRIANGLES);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    for (const auto v : {a, b, c}) glVertex3f(v.x, v.y, v.z);
    glNormal3f(1.0f, 0.0f, 0.0f);
    for (const auto v : {c + right, b + right, a + right}) glVertex3f(v.x, v.y, v.z);
    glEnd();
    glPopMatrix();
}

constexpr glm::vec2 mapGroups[] = {{-1.70f, -1.60f}, {1.70f, -1.45f},
                                    {-1.72f, 1.65f}, {1.65f, 1.62f}};

void drawSkyCourt(float x, float z) {
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    tint(limestone);
    box(0.0f, 0.055f, 0.0f, 2.0f * PlotLayout::courtHalfWidth,
        0.11f, 2.0f * PlotLayout::courtHalfDepth);
    tint(navy);
    disk(0.0f, 0.124f, 0.0f, 4.55f, 48);
    tint(bronze);
    ring(4.27f, 4.36f, 0.129f, 48);
    ring(3.75f, 3.79f, 0.130f, 48);
    for (int tick = 0; tick < 24; ++tick) {
        const float angle = pi * tick / 12.0f;
        const float dx = std::sin(angle), dz = std::cos(angle);
        const float inner = tick % 6 == 0 ? 3.95f : 4.08f;
        stroke(dx * inner, dz * inner, dx * 4.24f, dz * 4.24f,
               0.135f, tick % 6 == 0 ? 0.08f : 0.042f);
    }
    for (std::size_t group = 0; group < constellations.size(); ++group) {
        const auto& pattern = constellations[group];
        const auto position = [&](int star) { return mapGroups[group] + 1.14f * pattern.stars[star]; };
        tint(teal);
        for (int i = 0; i < pattern.linkCount; ++i) {
            const auto a = position(pattern.links[i].x);
            const auto b = position(pattern.links[i].y);
            stroke(a.x, a.y, b.x, b.y, 0.137f, 0.051f);
        }
        tint(limestone);
        for (int i = 0; i < pattern.count; ++i) {
            const auto star = position(i);
            disk(star.x, 0.144f, star.y, i % 3 == 0 ? 0.11f : 0.075f, 8);
        }
    }
    tint(bronze);
    disk(0.0f, 0.14f, 0.0f, 0.12f, 10);
    glPopMatrix();
}

constexpr float courtPanelX = 6.22f;
constexpr float courtPanelZ = 2.48f;
constexpr float courtBenchZ = 5.32f;

void drawBench(float x, float z, float yaw) {
    glPushMatrix();
    glTranslatef(x, 0.11f, z);
    glRotatef(yaw, 0.0f, 1.0f, 0.0f);
    tint(navy);
    for (const float side : {-1.0f, 1.0f}) {
        box(side * 0.81f, 0.21f, 0.0f, 0.15f, 0.42f, 0.54f);
        box(side * 0.81f, 0.53f, -0.22f, 0.095f, 0.65f, 0.10f);
    }
    tint(bronze);
    box(0.0f, 0.47f, 0.0f, 2.12f, 0.10f, 0.52f);
    box(0.0f, 0.78f, -0.24f, 2.12f, 0.26f, 0.081f);
    glPopMatrix();
}

void drawConstellationPanel(const Constellation& pattern, float x, float z, float yaw) {
    glPushMatrix();
    glTranslatef(x, 0.11f, z);
    glRotatef(yaw, 0.0f, 1.0f, 0.0f);
    tint(limestone);
    box(0.0f, 0.15f, 0.0f, 1.34f, 0.3f, 0.53f);
    tint(bronze);
    box(0.0f, 0.55f, 0.0f, 0.13f, 0.62f, 0.15f);
    box(0.0f, 1.24f, 0.0f, 1.42f, 1.02f, 0.13f);
    tint(navy);
    box(0.0f, 1.25f, 0.074f, 1.30f, 0.90f, 0.044f);
    glTranslatef(0.0f, 1.26f, 0.105f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    tint(teal);
    for (int i = 0; i < pattern.linkCount; ++i) {
        const auto a = pattern.stars[pattern.links[i].x];
        const auto b = pattern.stars[pattern.links[i].y];
        stroke(a.x * 0.56f, a.y * 0.39f, b.x * 0.56f, b.y * 0.39f, 0.0f, 0.024f);
    }
    tint(limestone);
    for (int i = 0; i < pattern.count; ++i) {
        const auto star = pattern.stars[i];
        disk(star.x * 0.56f, 0.004f, star.y * 0.39f, 0.040f, 8);
    }
    glPopMatrix();
}

void drawCourtFurniture(float x, float z) {
    std::size_t index = 0;
    for (const float side : {-1.0f, 1.0f}) {
        for (const float row : {-1.0f, 1.0f}) {
            drawConstellationPanel(constellations[index++], x + side * courtPanelX, z + row * courtPanelZ,
                                   -side * 90.0f);
            drawBench(x + side * 2.35f, z + row * courtBenchZ, row > 0.0f ? 180.0f : 0.0f);
        }
    }
}

struct Planting {
    float xFraction;
    float zFraction;
    float width;
    float depth;
    int trees;
};

// Front beds frame both courts. Side and rear beds break up the long returns.
constexpr Planting plantings[] = {
    {-0.77f, 0.905f, 9.0f, 4.7f, 2}, {-0.37f, 0.905f, 9.2f, 4.2f, 1},
    {0.37f, 0.905f, 9.2f, 4.2f, 2}, {0.77f, 0.905f, 9.0f, 4.7f, 2},
    {-0.72f, 0.518f, 10.1f, 4.5f, 2}, {-0.19f, 0.552f, 5.2f, 4.6f, 1},
    {0.20f, 0.547f, 5.6f, 4.4f, 1}, {0.72f, 0.518f, 10.1f, 4.5f, 2},
    {-0.75f, 0.206f, 8.5f, 6.0f, 2}, {-0.22f, 0.170f, 7.6f, 5.2f, 2},
    {0.23f, 0.170f, 7.6f, 5.2f, 2}, {0.75f, 0.206f, 8.5f, 6.0f, 2},
    {-0.13f, -0.556f, 4.1f, 5.2f, 1}, {0.15f, -0.51f, 4.2f, 5.2f, 1},
    {-0.81f, -0.628f, 6.4f, 4.9f, 1}, {0.81f, -0.60f, 6.0f, 5.0f, 1},
    {-0.79f, -0.925f, 6.9f, 3.9f, 1}, {0.32f, -0.876f, 8.0f, 5.9f, 2},
    {0.64f, -0.876f, 9.5f, 6.3f, 2}, {0.82f, -0.880f, 5.6f, 5.5f, 1},
};

glm::vec2 bedCenter(const PlotLayout& layout, const Planting& bed) {
    return {layout.halfWidth * bed.xFraction, layout.halfDepth * bed.zFraction};
}

glm::vec2 treePosition(const Planting& bed, glm::vec2 center, int tree) {
    return center + (bed.trees == 1 ? glm::vec2{0.0f, 0.0f}
        : glm::vec2{(tree == 0 ? -0.23f : 0.23f) * bed.width,
                    (tree == 0 ? 0.12f : -0.10f) * bed.depth});
}

void drawTree(glm::vec2 place, float height, float yaw) {
    glPushMatrix();
    glTranslatef(place.x, 0.0f, place.y);
    glRotatef(yaw, 0.0f, 1.0f, 0.0f);
    glScalef(0.90f, height, 0.96f);
    tint({0.36f, 0.30f, 0.23f});
    shapes::cylinder(0.12f, 2.8f, 7);
    glTranslatef(0.0f, 2.0f, 0.0f);
    tint({0.22f, 0.37f, 0.23f});
    shapes::cone(1.23f, 2.0f, 8);
    glTranslatef(0.0f, 0.76f, 0.0f);
    tint({0.29f, 0.45f, 0.26f});
    shapes::cone(1.04f, 1.77f, 8, false);
    glTranslatef(0.0f, 0.68f, 0.0f);
    tint({0.37f, 0.50f, 0.30f});
    shapes::cone(0.76f, 1.46f, 7, false);
    glPopMatrix();
}

void drawPlantings(const PlotLayout& layout) {
    int index = 0;
    for (const auto& bed : plantings) {
        const auto center = bedCenter(layout, bed);
        glPushMatrix();
        glTranslatef(center.x, 0.0f, center.y);
        glScalef(0.5f * bed.width, 1.0f, 0.5f * bed.depth);
        tint({0.57f, 0.54f, 0.44f});
        disk(0.0f, 0.013f, 0.0f, 1.00f, 16);
        tint({0.34f, 0.32f, 0.23f});
        disk(0.0f, 0.019f, 0.0f, 0.93f, 16);
        glPopMatrix();

        for (int tree = 0; tree < bed.trees; ++tree) {
            const auto place = treePosition(bed, center, tree);
            drawTree(place, 0.76f + 0.075f * (index % 5), (index * 23) % 70);
            ++index;
        }

        for (const float side : {-1.0f, 1.0f}) {
            glPushMatrix();
            glTranslatef(center.x + side * bed.width * 0.34f, 0.0f,
                         center.y + (side < 0.0f ? -0.19f : 0.18f) * bed.depth);
            tint({0.35f, 0.49f, 0.25f});
            glScalef(1.3f, 0.70f, 1.0f);
            shapes::cone(0.52f, 0.88f, 7, false);
            glPopMatrix();
        }
    }

    for (const float x : {-11.25f, 11.25f}) {
        drawBench(x, PlotLayout::junctionZ + 3.0f, 180.0f);
    }
}

}  // namespace

void drawCampusGrounds(const PlotLayout& layout) {
    drawMeridianPavilion(layout.pavilionZ);
    drawSundial(layout.sundialX, layout.sundialZ);
    drawSkyCourt(layout.courtX, layout.courtZ);
    drawCourtFurniture(layout.courtX, layout.courtZ);
    drawPlantings(layout);
    drawViewingTelescope(layout.observatoryX - 7.1f, layout.pavilionZ, -30.0f);
    drawViewingTelescope(layout.observatoryX + 4.5f, layout.pavilionZ, 28.0f);
}

void addCampusColliders(Context& ctx, const PlotLayout& layout) {
    for (const auto& bed : plantings) {
        const auto center = bedCenter(layout, bed);
        for (int tree = 0; tree < bed.trees; ++tree) {
            const auto place = treePosition(bed, center, tree);
            collider(ctx, place.x, place.y, 0.28f, 0.28f, 2.8f);
        }
    }
    for (const float x : {-11.25f, 11.25f}) {
        collider(ctx, x, PlotLayout::junctionZ + 3.0f, 2.12f, 0.62f, 1.03f);
    }
    for (const float side : {-1.0f, 1.0f}) {
        for (const float row : {-1.0f, 1.0f}) {
            collider(ctx, layout.courtX + side * courtPanelX, layout.courtZ + row * courtPanelZ,
                     0.54f, 1.42f, 1.86f);
            collider(ctx, layout.courtX + side * 2.35f, layout.courtZ + row * courtBenchZ,
                     2.12f, 0.62f, 1.03f);
        }
    }
    collider(ctx, layout.sundialX, layout.sundialZ - 0.055f, 0.24f, 2.53f, 1.91f);
    collider(ctx, layout.observatoryX - 7.1f, layout.pavilionZ, 1.28f, 1.40f, 2.50f);
    collider(ctx, layout.observatoryX + 4.5f, layout.pavilionZ, 1.28f, 1.40f, 2.50f);
    for (const float x : {-pavilionColumnX, pavilionColumnX}) {
        for (const float z : {-pavilionColumnZ, 0.0f, pavilionColumnZ}) {
            collider(ctx, x, layout.pavilionZ + z, 0.66f, 0.66f, 4.45f);
        }
    }
}

}  // namespace team01
