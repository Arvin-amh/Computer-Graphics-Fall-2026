#include <array>
#include <cmath>
#include <initializer_list>

#include <citylab/CityLab.h>

namespace team19 {
namespace {

using citylab::Context;
using citylab::PlotInfo;
namespace shapes = citylab::shapes;
using glm::vec3;

constexpr vec3 kIvory{0.92f, 0.92f, 0.84f};
constexpr vec3 kWhite{0.99f, 0.98f, 0.91f};
constexpr vec3 kNavy{0.11f, 0.20f, 0.29f};
constexpr vec3 kGlass{0.25f, 0.58f, 0.69f};
constexpr vec3 kTeal{0.08f, 0.47f, 0.48f};
constexpr vec3 kCoral{0.78f, 0.20f, 0.18f};
constexpr vec3 kGold{0.96f, 0.69f, 0.26f};
constexpr vec3 kGrass{0.36f, 0.52f, 0.31f};
constexpr vec3 kGarden{0.41f, 0.57f, 0.37f};
constexpr vec3 kHedge{0.22f, 0.41f, 0.28f};
constexpr vec3 kPavers{0.76f, 0.75f, 0.67f};
constexpr vec3 kAsphalt{0.30f, 0.34f, 0.36f};
constexpr vec3 kWood{0.57f, 0.34f, 0.20f};

void color(vec3 value) {
    glColor3f(value.x, value.y, value.z);
}

void box(vec3 center, vec3 size, vec3 tint) {
    glPushMatrix();
    glTranslatef(center.x, center.y, center.z);
    glScalef(size.x, size.y, size.z);
    color(tint);
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void paving(float x, float z, float width, float depth, float elevation, vec3 tint) {
    glPushMatrix();
    glTranslatef(x, elevation, z);
    color(tint);
    shapes::plane(width, depth);
    glPopMatrix();
}

void rod(vec3 base, float radius, float height, vec3 tint) {
    glPushMatrix();
    glTranslatef(base.x, base.y, base.z);
    color(tint);
    shapes::cylinder(radius, height, 12);
    glPopMatrix();
}

void face(std::initializer_list<vec3> vertices) {
    const vec3* v = vertices.begin();
    const vec3 n = glm::normalize(glm::cross(v[1] - v[0], v[2] - v[0]));
    glNormal3f(n.x, n.y, n.z);
    for (const vec3& point : vertices) glVertex3f(point.x, point.y, point.z);
}

// An eight-sided solid with two caps. The caps are triangulated.
void chamferedPrism() {
    constexpr std::array<glm::vec2, 8> rim{{
        {-0.5f, -0.3f}, {-0.3f, -0.5f}, {0.3f, -0.5f}, {0.5f, -0.3f},
        {0.5f, 0.3f}, {0.3f, 0.5f}, {-0.3f, 0.5f}, {-0.5f, 0.3f},
    }};
    const auto at = [&rim](size_t index, float y) {
        return vec3{rim[index].x, y, rim[index].y};
    };
    glBegin(GL_QUADS);
    for (size_t i = 0; i < rim.size(); ++i) {
        const size_t next = (i + 1) % rim.size();
        face({at(i, -0.5f), at(i, 0.5f), at(next, 0.5f), at(next, -0.5f)});
    }
    glEnd();
    glBegin(GL_TRIANGLES);
    for (size_t i = 1; i + 1 < rim.size(); ++i) {
        face({at(0, -0.5f), at(i, -0.5f), at(i + 1, -0.5f)});
        face({at(0, 0.5f), at(i + 1, 0.5f), at(i, 0.5f)});
    }
    glEnd();
}

// Closed wedge, rising from the plaza (+z) toward the entrance (-z).
void rampMesh() {
    constexpr vec3 backLeft{-0.5f, 0.0f, -0.5f};
    constexpr vec3 backRight{0.5f, 0.0f, -0.5f};
    constexpr vec3 frontLeft{-0.5f, 0.0f, 0.5f};
    constexpr vec3 frontRight{0.5f, 0.0f, 0.5f};
    constexpr vec3 highLeft{-0.5f, 1.0f, -0.5f};
    constexpr vec3 highRight{0.5f, 1.0f, -0.5f};
    glBegin(GL_QUADS);
    face({backLeft, backRight, frontRight, frontLeft});
    face({backLeft, highLeft, highRight, backRight});
    face({highLeft, frontLeft, frontRight, highRight});
    glEnd();
    glBegin(GL_TRIANGLES);
    face({backLeft, frontLeft, highLeft});
    face({backRight, highRight, frontRight});
    glEnd();
}

void prism(vec3 position, vec3 size, vec3 tint) {
    glPushMatrix();
    glTranslatef(position.x, position.y, position.z);
    glScalef(size.x, size.y, size.z);
    color(tint);
    chamferedPrism();
    glPopMatrix();
}

void windowModule() {
    box({0, 0, 0}, {2.65f, 1.90f, 0.14f}, kNavy);
    box({-0.64f, 0, 0.085f}, {1.15f, 1.64f, 0.06f}, kGlass);
    box({0.64f, 0, 0.085f}, {1.15f, 1.64f, 0.06f}, kGlass);
    box({0, -1.0f, 0.12f}, {2.85f, 0.11f, 0.37f}, kWhite);
}

void planterModule() {
    prism({0, 0.23f, 0}, {3.4f, 0.46f, 1.50f}, kIvory);
    prism({0, 0.51f, 0}, {3.05f, 0.27f, 1.22f}, kHedge);
    for (float x : {-1.03f, 0.0f, 1.03f}) {
        rod({x, 0.58f, 0}, 0.055f, 0.18f, kHedge);
        prism({x, 0.77f, 0}, {0.25f, 0.15f, 0.24f}, x == 0 ? kCoral : kGold);
    }
}

void lampModule() {
    prism({0, 0.13f, 0}, {0.55f, 0.26f, 0.55f}, kNavy);
    rod({0, 0.22f, 0}, 0.09f, 3.4f, kNavy);
    box({0.36f, 3.55f, 0}, {0.8f, 0.12f, 0.12f}, kNavy);
    box({0.77f, 3.51f, 0}, {0.49f, 0.18f, 0.25f}, kIvory);
    box({0.77f, 3.62f, 0}, {0.56f, 0.07f, 0.31f}, kNavy);
}

void bench() {
    for (float x : {-0.86f, 0.86f}) {
        box({x, 0.24f, 0}, {0.14f, 0.48f, 0.55f}, kNavy);
        box({x, 0.66f, -0.28f}, {0.12f, 0.54f, 0.12f}, kNavy);
    }
    for (float z : {-0.18f, 0.0f, 0.18f}) {
        box({0, 0.51f, z}, {2.24f, 0.09f, 0.15f}, kWood);
    }
    for (float y : {0.72f, 0.87f}) box({0, y, -0.30f}, {2.24f, 0.11f, 0.07f}, kWood);
}

void tree() {
    rod({0, 0, 0}, 0.20f, 2.65f, kWood);
    for (const vec3 center : {vec3{-0.57f, 2.92f, 0}, {0.56f, 3.17f, 0.34f}, {0, 4.02f, -0.28f}}) {
        glPushMatrix();
        glTranslatef(center.x, center.y, center.z);
        glScalef(1.10f, 1.32f, 1.0f);
        color(center.y > 4 ? kGarden : kHedge);
        shapes::sphere(1.02f, 10, 6);
        glPopMatrix();
    }
}

struct Structure {
    float x, z, width, height, depth;
    vec3 accent;
};

struct Instance {
    float x, z, yaw, scale;
};

using DrawModel = void (*)();

void instance(Instance pose, DrawModel model) {
    glPushMatrix();
    glTranslatef(pose.x, 0, pose.z);
    glRotatef(pose.yaw, 0, 1, 0);
    glScalef(pose.scale, pose.scale, pose.scale);
    model();
    glPopMatrix();
}

void medicalCross(float x, float y, float z, float size, vec3 tint) {
    box({x, y, z}, {size, size * 0.32f, 0.10f}, tint);
    box({x, y, z + 0.025f}, {size * 0.32f, size, 0.10f}, tint);
}

void fixedDoorLeaf() {
    constexpr vec3 pivot{-0.62f, 0, 0};
    glPushMatrix();
    glTranslatef(pivot.x, pivot.y, pivot.z);  // T(p): hinge on the left jamb
    glRotatef(-32.0f, 0, 1, 0);              // R
    glTranslatef(-pivot.x, -pivot.y, -pivot.z);  // T(-p)
    box({0, 0, 0}, {1.24f, 2.16f, 0.12f}, kNavy);
    box({0, 0.08f, 0.077f}, {1.04f, 1.79f, 0.08f}, kGlass);
    box({0.47f, -0.03f, 0.18f}, {0.08f, 0.29f, 0.13f}, kIvory);
    glPopMatrix();
}

void ramp(float x, float z, float width) {
    glPushMatrix();
    glTranslatef(x, 0.028f, z);
    glScalef(width, 0.30f, 3.5f);
    color(kPavers);
    rampMesh();
    glPopMatrix();
}

void shell(const Structure& building) {
    const float front = building.depth / 2;
    box({0, building.height / 2, 0}, {building.width, building.height, building.depth}, kIvory);
    box({0, 0.20f, 0}, {building.width + 0.22f, 0.36f, building.depth + 0.20f}, kNavy);
    box({0, building.height, 0}, {building.width + 0.48f, 0.35f, building.depth + 0.48f}, building.accent);
    box({0, building.height - 0.69f, front + 0.06f}, {building.width, 0.58f, 0.17f}, kWhite);
    for (float side : {-1.0f, 1.0f}) {
        box({side * (building.width / 2 - 0.70f), building.height / 2, front + 0.12f},
            {0.86f, building.height - 0.5f, 0.45f}, building.accent);
    }
}

void entrance(const Structure& building, bool hinged) {
    const float front = building.depth / 2;
    const float width = hinged ? 5.7f : 8.8f;
    box({0, 1.48f, front + 0.12f}, {width - 1.0f, 2.70f, 0.34f}, kNavy);
    box({0.71f, 1.42f, front + 0.33f}, {1.27f, 2.13f, 0.13f}, kGlass);
    if (hinged) {
        glPushMatrix();
        glTranslatef(-0.66f, 1.42f, front + 0.40f);
        fixedDoorLeaf();
        glPopMatrix();
    } else {
        box({-0.71f, 1.42f, front + 0.33f}, {1.27f, 2.13f, 0.13f}, kGlass);
    }
    box({0, 2.99f, front + 1.57f}, {width, 0.32f, 3.30f}, building.accent);
    box({0, 2.94f, front + 3.25f}, {width, 0.15f, 0.16f}, kWhite);
    for (float side : {-1.0f, 1.0f}) {
        box({side * (width / 2 - 0.30f), 1.48f, front + 2.83f},
            {0.29f, 2.96f, 0.40f}, kNavy);
    }
    ramp(0, front + 1.75f, 3.40f);
}

void hospitalFloor(float z, float y, bool lower) {
    glPushMatrix();
    glTranslatef(0, y, z);
    for (int bay = -4; bay <= 4; ++bay) {
        if (lower && bay >= -1 && bay <= 1) continue;
        glPushMatrix();
        glTranslatef(static_cast<float>(bay) * 3.75f, 0, 0);
        windowModule();
        glPopMatrix();
    }
    glPopMatrix();
}

void mainHospital(const Structure& building) {
    const float front = building.depth / 2;
    shell(building);
    box({0, 3.88f, front + 0.15f}, {building.width - 1.5f, 0.38f, 0.48f}, kTeal);
    hospitalFloor(front + 0.14f, 1.97f, true);
    hospitalFloor(front + 0.14f, 5.70f, false);
    hospitalFloor(front + 0.14f, 9.34f, false);
    entrance(building, false);
    for (float side : {-1.0f, 1.0f}) {
        for (float z : {-8.0f, -3.0f, 2.0f, 7.0f}) {
            glPushMatrix();
            glTranslatef(side * (building.width / 2 + 0.10f), 6.22f, z);
            glRotatef(90.0f * side, 0, 1, 0);
            windowModule();
            glPopMatrix();
        }
    }
    box({0, 8.04f, front + 0.29f}, {4.3f, 1.24f, 0.35f}, kTeal);
    medicalCross(0, 8.07f, front + 0.53f, 0.85f, kWhite);
    box({-6.2f, building.height + 0.91f, -4.3f}, {7.0f, 1.8f, 4.4f}, kNavy);
    box({-6.2f, building.height + 1.92f, -4.3f}, {7.4f, 0.27f, 4.8f}, kTeal);
    for (float x : {6.2f, 8.6f, 11.0f}) {
        box({x, building.height + 0.56f, -3}, {1.8f, 1.12f, 2.4f}, kGlass);
    }
}

void annex(const Structure& building, bool emergency) {
    const float front = building.depth / 2;
    shell(building);
    entrance(building, !emergency);
    for (float x : {-7.1f, -4.1f, 4.1f, 7.1f}) {
        glPushMatrix();
        glTranslatef(x, 2.08f, front + 0.13f);
        windowModule();
        glPopMatrix();
    }
    box({0, 4.02f, front + 0.19f}, {8.25f, 0.89f, 0.31f}, building.accent);
    medicalCross(0, 4.02f, front + 0.40f, 0.66f, kWhite);
    box({3.5f, building.height + 0.48f, -2.2f}, {6.3f, 0.92f, 3.8f}, kNavy);
    if (emergency) {
        glPushMatrix();
        glTranslatef(0, 3.27f, front + 2.02f);
        glRotatef(8.0f, 1, 0, 0);
        box({0, 0, 0}, {9.85f, 0.16f, 3.20f}, kCoral);
        glPopMatrix();
    }
}

void raisedBarrier() {
    box({-1.36f, 0.78f, 0}, {0.45f, 1.55f, 0.54f}, kGold);
    box({-0.02f, 0.18f, 1.32f}, {3.1f, 0.27f, 0.29f}, kNavy);
    constexpr vec3 pivot{-1.30f, 1.4f, 0};
    glPushMatrix();
    glTranslatef(pivot.x, pivot.y, pivot.z);  // T(p): mounting pin
    glRotatef(57.0f, 0, 0, 1);                // R
    glTranslatef(-pivot.x, -pivot.y, -pivot.z);  // T(-p)
    box({0.10f, 1.4f, 0}, {2.80f, 0.14f, 0.17f}, kWhite);
    for (float x : {-0.89f, -0.28f, 0.33f, 0.94f}) {
        box({x, 1.40f, 0.091f}, {0.29f, 0.14f, 0.035f}, kCoral);
    }
    glPopMatrix();
}

void ambulance() {
    box({0, 0.83f, 0}, {2.46f, 0.73f, 5.25f}, kNavy);
    box({0, 1.81f, -0.60f}, {2.50f, 2.10f, 4.32f}, kWhite);
    box({0, 1.35f, 2.08f}, {2.44f, 1.34f, 1.61f}, kWhite);
    box({0, 2.14f, 1.62f}, {2.22f, 0.65f, 0.12f}, kGlass);
    for (float side : {-1.0f, 1.0f}) {
        box({side * 1.26f, 1.43f, -0.35f}, {0.06f, 0.24f, 4.35f}, kCoral);
        box({side * 0.77f, 1.32f, 2.91f}, {0.48f, 0.32f, 0.08f}, kGold);
        for (float z : {-1.76f, 1.90f}) {
            glPushMatrix();
            glTranslatef(side * 1.29f, 0.47f, z);
            glRotatef(-90.0f * side, 0, 0, 1);
            color(kNavy);
            shapes::cylinder(0.43f, 0.22f, 12);
            glPopMatrix();
        }
    }
    box({0, 2.91f, 0.82f}, {1.62f, 0.22f, 0.32f}, kCoral);
    medicalCross(0, 1.92f, -2.82f, 0.77f, kCoral);
}

// Modes 1 and 2 are temporary report builds; the normal scene uses mode 0.
constexpr int kReportMode = 0;
constexpr vec3 kBadgeOffset{0.88f, 4.30f, 0.46f};
constexpr vec3 kBadgeScale{0.46f, 0.90f, 1.30f};
constexpr float kBadgeYaw = 90.0f;
// T(offset) Ry(90) S applied to the prism vertex (0.5, 0.5, 0.3).
constexpr vec3 kMeasuredCorner{1.27f, 4.75f, 0.23f};

void badge() {
    glPushMatrix();
    if (kReportMode == 2) glRotatef(kBadgeYaw, 0, 1, 0);
    glTranslatef(kBadgeOffset.x, kBadgeOffset.y, kBadgeOffset.z);
    if (kReportMode != 2) glRotatef(kBadgeYaw, 0, 1, 0);
    glScalef(kBadgeScale.x, kBadgeScale.y, kBadgeScale.z);
    color(kGold);
    chamferedPrism();
    glPopMatrix();
    if (kReportMode != 0) {
        glPushMatrix();
        glTranslatef(kMeasuredCorner.x, kMeasuredCorner.y, kMeasuredCorner.z);
        color({1.0f, 0.16f, 0.77f});
        shapes::sphere(0.12f, 12, 8);
        glPopMatrix();
    }
}

void beacon() {
    prism({0, 0.15f, 0}, {3.8f, 0.30f, 2.55f}, kPavers);
    prism({0, 0.46f, 0}, {2.95f, 0.39f, 1.90f}, kNavy);
    prism({0, 2.82f, 0}, {1.15f, 4.52f, 0.77f}, kTeal);
    box({0, 3.54f, 0.425f}, {1.63f, 2.48f, 0.21f}, kNavy);
    medicalCross(0, 3.72f, 0.59f, 1.40f, kWhite);
    box({0, 4.95f, 0}, {1.30f, 0.19f, 0.91f}, kWhite);
    badge();
}

class HospitalZone : public citylab::Zone {
public:
    void init(Context& ctx) override {
        const PlotInfo& plot = ctx.plot();
        width_ = plot.width;
        depth_ = plot.depth;
        gateWidth_ = plot.gateWidth;
        structures_ = {{
            {0, -depth_ * 0.262f, width_ * 0.48f, 11.1f, depth_ * 0.25f, kTeal},
            {-width_ * 0.315f, depth_ * 0.047f, width_ * 0.245f, 5.40f, depth_ * 0.17f, kCoral},
            {width_ * 0.315f, depth_ * 0.047f, width_ * 0.245f, 5.75f, depth_ * 0.17f, kTeal},
        }};
        for (const Structure& b : structures_) {
            ctx.addCollider({b.x - b.width / 2, 0, b.z - b.depth / 2},
                            {b.x + b.width / 2, b.height, b.z + b.depth / 2});
        }
        const float bx = width_ * 0.115f;
        const float bz = depth_ * 0.325f;
        ctx.addCollider({bx - 0.60f, 0, bz - 0.49f}, {bx + 0.60f, 5.04f, bz + 0.51f});
        ctx.log("Hospital campus ready on " + plot.id);
    }

    void draw(const Context&) const override {
        drawGround();
        drawGardens();
        drawBuildings();
        drawForecourt();
    }

private:
    void drawGround() const {
        paving(0, 0, width_, depth_, 0.009f, kGrass);
        paving(0, depth_ * 0.175f, gateWidth_ * 0.86f, depth_ * 0.65f, 0.022f, kPavers);
        paving(0, depth_ * 0.196f, width_ * 0.922f, depth_ * 0.109f, 0.023f, kPavers);
        paving(0, -depth_ * 0.079f, width_ * 0.46f, depth_ * 0.105f, 0.024f, kPavers);
        for (float side : {-1.0f, 1.0f}) {
            const float x = side * width_ * 0.315f;
            paving(x, depth_ * 0.196f, width_ * 0.225f, depth_ * 0.105f, 0.025f,
                   side < 0 ? kAsphalt : kPavers);
            paving(side * width_ * 0.176f, -depth_ * 0.169f, width_ * 0.044f,
                   depth_ * 0.28f, 0.018f, kPavers);
            paving(side * width_ * 0.329f, depth_ * 0.343f, width_ * 0.27f,
                   depth_ * 0.154f, 0.021f, kAsphalt);
            paving(side * width_ * 0.315f, depth_ * 0.245f, width_ * 0.077f,
                   depth_ * 0.087f, 0.023f, kPavers);
            for (int i = -3; i <= 3; ++i) {
                paving(side * width_ * 0.329f + static_cast<float>(i) * width_ * 0.041f,
                       depth_ * 0.361f, 0.12f, depth_ * 0.103f, 0.024f, kIvory);
            }
            for (int stripe = 0; stripe < 6; ++stripe) {
                const float z = depth_ * 0.197f + static_cast<float>(stripe - 2) * 0.62f;
                paving(side * width_ * 0.197f, z, 3.1f, 0.27f, 0.028f, kWhite);
            }
        }
        for (float t : {-0.09f, 0.033f, 0.12f, 0.28f, 0.40f}) {
            paving(0, depth_ * t, gateWidth_ * 0.83f, 0.13f, 0.030f, kIvory);
        }
    }

    void drawGardens() const {
        for (float side : {-1.0f, 1.0f}) {
            for (float z : {-0.430f, -0.288f, -0.124f, 0.069f, 0.430f}) {
                const float x = side * width_ * 0.447f;
                paving(x, depth_ * z, 6.1f, 7.2f, 0.017f, kGarden);
                instance({x, depth_ * z, side * (28 + 180 * z), 0.91f + std::abs(z) * 0.30f}, tree);
            }
            for (float z : {-0.397f, -0.325f, -0.228f, -0.159f, -0.044f}) {
                const float x = side * width_ * 0.328f;
                instance({x, depth_ * z, side * (15 + 130 * z), 0.92f + std::abs(z) * 0.42f}, planterModule);
            }
            for (float z : {-0.10f, 0.024f, 0.142f, 0.293f, 0.445f}) {
                instance({side * width_ * 0.079f, depth_ * z, side * 94 + 28 * z,
                          0.94f + std::abs(z) * 0.30f}, lampModule);
            }
            for (float z : {-0.035f, 0.060f, 0.304f}) {
                const float x = side * width_ * (z > 0.30f ? 0.172f : 0.141f);
                paving(x, depth_ * z, 6.45f, 6.0f, 0.019f, kGarden);
                instance({x + side * 1.2f, depth_ * z + 1.03f, side * 16.0f, 1.06f}, tree);
                instance({x - side * 0.9f, depth_ * z - 1.05f, side * 90, 1.0f}, bench);
                instance({x, depth_ * z + 2.64f, side * 9, 1.04f}, planterModule);
            }
            for (int i = 0; i < 5; ++i) {
                const float x = side * width_ * (0.071f + 0.079f * static_cast<float>(i));
                instance({x, -depth_ * 0.464f, side * 90 + 13.0f * i, 0.78f + 0.07f * i}, tree);
            }
        }
    }

    void drawBuildings() const {
        for (size_t i = 0; i < structures_.size(); ++i) {
            const Structure& b = structures_[i];
            glPushMatrix();
            glTranslatef(b.x, 0, b.z);
            if (i == 0) mainHospital(b);
            else annex(b, i == 1);
            glPopMatrix();
        }
    }

    void drawForecourt() const {
        instance({width_ * 0.115f, depth_ * 0.325f, 0, 1}, beacon);
        instance({-width_ * 0.314f, depth_ * 0.206f, 82, 1}, ambulance);
        instance({-width_ * 0.371f, depth_ * 0.285f, 0, 1}, raisedBarrier);
        for (float side : {-1.0f, 1.0f}) {
            for (int i = 0; i < 4; ++i) {
                const float x = side * width_ * (0.258f + 0.055f * i);
                rod({x, 0.025f, depth_ * 0.262f}, 0.10f, 0.81f, kNavy);
                rod({x, 0.69f, depth_ * 0.262f}, 0.103f, 0.09f, kGold);
            }
            instance({side * width_ * 0.168f, depth_ * 0.421f, side * 28, 1.12f}, planterModule);
            instance({side * width_ * 0.325f, depth_ * 0.444f, side * 10, 1.24f}, planterModule);
        }
    }

    float width_ = 0;
    float depth_ = 0;
    float gateWidth_ = 0;
    std::array<Structure, 3> structures_{};
};

}  // namespace
}  // namespace team19

CITYLAB_REGISTER_ZONE(team19::HospitalZone);
