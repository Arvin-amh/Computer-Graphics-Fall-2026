// team04 - Cinema Multiplex
//
// The parts of the plot that are drawn many times, and the shapes we build
// vertex by vertex. Every function draws in its own local frame.

#include "Parts.h"

#include <cmath>

namespace team04 {

using namespace citylab;

void drawBlock(float w, float h, float d) {
    glPushMatrix();
    glTranslatef(0.0f, h / 2.0f, 0.0f);  // stand on y = 0 instead of being centred
    glScalef(w, h, d);                   // non-uniform scale of a unit cube
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void drawGroundRect(const Rect& r, float y) {
    glPushMatrix();
    glTranslatef((r.x0 + r.x1) / 2.0f, y, (r.z0 + r.z1) / 2.0f);
    shapes::plane(r.x1 - r.x0, r.z1 - r.z0);
    glPopMatrix();
}

// ---------------------------------------------------------------------------
// Reusable parts
// ---------------------------------------------------------------------------

namespace {
constexpr float kSeatHeight = 0.42f;
constexpr float kSeatWidth = 0.56f;
constexpr float kSeatBackTilt = -10.0f;  // degrees about x: the back leans away from the screen
}  // namespace

void drawCinemaSeat() {
    setColour(colour::kMetal);
    drawBlock(0.12f, kSeatHeight, 0.4f);  // pedestal

    setColour(colour::kSeat);
    glPushMatrix();
    glTranslatef(0.0f, kSeatHeight, 0.0f);
    drawBlock(kSeatWidth, 0.1f, 0.5f);  // cushion
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, kSeatHeight, -0.25f);
    glRotatef(kSeatBackTilt, 1.0f, 0.0f, 0.0f);
    drawBlock(kSeatWidth, 0.6f, 0.08f);  // backrest
    glPopMatrix();

    setColour(colour::kFrame);
    for (float side : {-1.0f, 1.0f}) {  // armrests
        glPushMatrix();
        glTranslatef(side * (kSeatWidth / 2.0f + 0.03f), kSeatHeight, 0.0f);
        drawBlock(0.06f, 0.25f, 0.45f);
        glPopMatrix();
    }
}

void drawPosterStand(const Rgb& poster, const Rgb& accent) {
    setColour(colour::kMetal);
    drawBlock(1.4f, 0.1f, 0.5f);  // foot
    for (float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * 0.65f, 0.1f, 0.0f);
        drawBlock(0.08f, 2.4f, 0.08f);  // post
        glPopMatrix();
    }

    setColour(colour::kFrame);
    glPushMatrix();
    glTranslatef(0.0f, 0.5f, 0.0f);
    drawBlock(1.3f, 1.9f, 0.08f);  // frame
    glPopMatrix();

    setColour(poster);
    glPushMatrix();
    glTranslatef(0.0f, 0.6f, 0.05f);
    drawBlock(1.15f, 1.7f, 0.02f);  // the poster itself
    glPopMatrix();

    setColour(accent);
    glPushMatrix();
    glTranslatef(0.0f, 1.0f, 0.065f);
    drawBlock(0.9f, 0.25f, 0.01f);  // a stripe of artwork
    glTranslatef(0.0f, 0.85f, 0.0f);
    drawBlock(1.0f, 0.18f, 0.01f);  // the film's title
    glPopMatrix();

    setColour(colour::kBulb);
    glPushMatrix();
    glTranslatef(0.0f, 2.45f, 0.0f);
    drawBlock(1.4f, 0.25f, 0.25f);  // light box on top
    glPopMatrix();
}

namespace {

constexpr float kTrunkLength = 2.8f;
constexpr float kTrunkRadius = 0.22f;
constexpr float kBranchShrink = 0.7f;   // each level is this much shorter
constexpr float kBranchThin = 0.65f;    // ... and this much thinner
constexpr float kBranchSpread = 35.0f;  // degrees between a branch and its parent
constexpr int kBranchesPerFork = 2;
constexpr float kLeafRadius = 1.3f;

// One branch and everything above it: the branch draws its children in its
// own frame, at its tip, turned away from its axis.
void drawBranch(int depth, float length, float radius) {
    setColour(colour::kWood);
    shapes::cylinder(radius, length, 5, false);
    glPushMatrix();
    glTranslatef(0.0f, length, 0.0f);  // to the tip of this branch
    if (depth == 0) {
        setColour(colour::kLeaves);
        shapes::sphere(kLeafRadius, 5, 3);
    } else {
        for (int k = 0; k < kBranchesPerFork; ++k) {
            glPushMatrix();
            glRotatef(20.0f + 360.0f / kBranchesPerFork * k, 0.0f, 1.0f, 0.0f);
            glRotatef(kBranchSpread, 0.0f, 0.0f, 1.0f);
            drawBranch(depth - 1, length * kBranchShrink, radius * kBranchThin);
            glPopMatrix();
        }
    }
    glPopMatrix();
}

}  // namespace

void drawTree(int depth) { drawBranch(depth, kTrunkLength, kTrunkRadius); }

namespace {
constexpr float kCarLength = 4.4f;
constexpr float kCarWidth = 1.8f;
constexpr float kWheelRadius = 0.33f;
constexpr float kWheelWidth = 0.24f;
}  // namespace

void drawCar(const Rgb& paint) {
    setColour(paint);
    glPushMatrix();
    glTranslatef(0.0f, 0.3f, 0.0f);
    drawBlock(kCarWidth, 0.65f, kCarLength);  // body
    glTranslatef(0.0f, 0.65f, -0.3f);
    drawBlock(1.6f, 0.55f, 2.3f);  // cabin
    setColour(colour::kGlass);
    glTranslatef(0.0f, 0.05f, 0.0f);
    drawBlock(1.64f, 0.38f, 2.1f);  // windows around the cabin
    glPopMatrix();

    setColour(colour::kFrame);
    for (float sx : {-1.0f, 1.0f}) {
        for (float sz : {-1.0f, 1.0f}) {
            glPushMatrix();
            glTranslatef(sx * (kCarWidth / 2.0f - 0.05f), kWheelRadius, sz * 1.4f);
            glRotatef(90.0f, 0.0f, 0.0f, 1.0f);           // the wheel's axis along x
            glTranslatef(0.0f, -kWheelWidth / 2.0f, 0.0f);  // centre it on the axle
            shapes::cylinder(kWheelRadius, kWheelWidth, 10, true);
            glPopMatrix();
        }
    }

    for (float sx : {-1.0f, 1.0f}) {
        setColour(colour::kBulb);  // headlights
        glPushMatrix();
        glTranslatef(sx * 0.6f, 0.65f, kCarLength / 2.0f);
        drawBlock(0.35f, 0.15f, 0.04f);
        glPopMatrix();
        glColor3f(0.8f, 0.05f, 0.05f);  // tail lights
        glPushMatrix();
        glTranslatef(sx * 0.6f, 0.65f, -kCarLength / 2.0f);
        drawBlock(0.35f, 0.15f, 0.04f);
        glPopMatrix();
    }
}

void drawWindow(float w, float h) {
    constexpr float kFrameBar = 0.12f;
    setColour(colour::kGlass);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.03f);
    drawBlock(w, h, 0.04f);  // pane
    glPopMatrix();

    setColour(colour::kFrame);
    for (float side : {-1.0f, 1.0f}) {
        glPushMatrix();
        glTranslatef(side * w / 2.0f, 0.0f, 0.08f);
        drawBlock(kFrameBar, h, kFrameBar);  // jamb
        glPopMatrix();
    }
    glPushMatrix();
    glTranslatef(0.0f, h - kFrameBar / 2.0f, 0.08f);
    drawBlock(w + kFrameBar, kFrameBar, kFrameBar);  // head
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.08f);
    drawBlock(0.06f, h, 0.08f);  // mullion
    glTranslatef(0.0f, h * 0.7f, 0.0f);
    drawBlock(w, 0.06f, 0.08f);  // transom
    glPopMatrix();

    setColour(colour::kConcrete);
    glPushMatrix();
    glTranslatef(0.0f, -0.1f, 0.12f);
    drawBlock(w + 0.3f, 0.1f, 0.25f);  // sill
    glPopMatrix();
}

// ---------------------------------------------------------------------------
// Handmade shapes
// ---------------------------------------------------------------------------

namespace {

// A point of the canopy's ring sector: radius r at angle a (radians, from +z
// towards +x), height y.
void arcVertex(float r, float a, float y) { glVertex3f(r * std::sin(a), y, r * std::cos(a)); }

}  // namespace

void drawArcCanopy(float r1, float r2, float halfAngleDeg, float t, int segments) {
    const float a0 = glm::radians(-halfAngleDeg);
    const float step = glm::radians(2.0f * halfAngleDeg) / static_cast<float>(segments);

    // Every face is counter-clockwise seen from outside the slab. The city
    // lights by the last normal, so one normal is given before each glBegin.
    glNormal3f(0.0f, 1.0f, 0.0f);

    glBegin(GL_QUAD_STRIP);  // top, facing +y: inner, then outer
    for (int i = 0; i <= segments; ++i) {
        arcVertex(r1, a0 + i * step, t);
        arcVertex(r2, a0 + i * step, t);
    }
    glEnd();

    glBegin(GL_QUAD_STRIP);  // bottom, facing -y: outer, then inner
    for (int i = 0; i <= segments; ++i) {
        arcVertex(r2, a0 + i * step, 0.0f);
        arcVertex(r1, a0 + i * step, 0.0f);
    }
    glEnd();

    glBegin(GL_QUAD_STRIP);  // outer rim, facing away from the centre: top, then bottom
    for (int i = 0; i <= segments; ++i) {
        arcVertex(r2, a0 + i * step, t);
        arcVertex(r2, a0 + i * step, 0.0f);
    }
    glEnd();

    glBegin(GL_QUAD_STRIP);  // inner rim, facing the centre: bottom, then top
    for (int i = 0; i <= segments; ++i) {
        arcVertex(r1, a0 + i * step, 0.0f);
        arcVertex(r1, a0 + i * step, t);
    }
    glEnd();

    const float a1 = a0 + segments * step;
    glBegin(GL_QUADS);
    // Start cap, facing the -angle direction.
    arcVertex(r1, a0, 0.0f);
    arcVertex(r2, a0, 0.0f);
    arcVertex(r2, a0, t);
    arcVertex(r1, a0, t);
    // End cap, facing the +angle direction.
    arcVertex(r1, a1, 0.0f);
    arcVertex(r1, a1, t);
    arcVertex(r2, a1, t);
    arcVertex(r2, a1, 0.0f);
    glEnd();
}

void drawRampWedge(float w, float h, float len) {
    const float x = w / 2.0f;
    // Corners: A, B at the foot of the back wall, C, D at its top,
    // E, F where the slope meets the ground.
    const glm::vec3 A{-x, 0.0f, 0.0f}, B{x, 0.0f, 0.0f}, C{x, h, 0.0f}, D{-x, h, 0.0f};
    const glm::vec3 E{-x, 0.0f, len}, F{x, 0.0f, len};
    auto v = [](const glm::vec3& p) { glVertex3f(p.x, p.y, p.z); };

    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    v(A); v(B); v(F); v(E);  // bottom, facing -y
    v(A); v(D); v(C); v(B);  // back wall, facing -z
    v(D); v(E); v(F); v(C);  // slope, facing up and towards +z
    glEnd();
    glBegin(GL_TRIANGLES);
    v(A); v(E); v(D);  // left side, facing -x
    v(B); v(C); v(F);  // right side, facing +x
    glEnd();
}

namespace {

// Ry(phi) * p, written out: [cos 0 sin; 0 1 0; -sin 0 cos] * p.
glm::vec3 rotateY(float phi, const glm::vec3& p) {
    const float c = std::cos(phi), s = std::sin(phi);
    return {c * p.x + s * p.z, p.y, -s * p.x + c * p.z};
}

}  // namespace

RevolvedMesh makeRevolvedMesh(const std::vector<ProfilePoint>& profile, int segments) {
    RevolvedMesh mesh;
    mesh.segments = segments;
    mesh.profilePoints = static_cast<int>(profile.size());
    const float step = glm::radians(360.0f) / static_cast<float>(segments);
    for (const ProfilePoint& p : profile)
        for (int j = 0; j <= segments; ++j)  // the last column repeats the first, closing the seam
            mesh.vertex.push_back(rotateY(j * step, {p.r, p.y, 0.0f}));
    return mesh;
}

void drawRevolvedMesh(const RevolvedMesh& mesh) {
    const int columns = mesh.segments + 1;
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (int i = 0; i + 1 < mesh.profilePoints; ++i) {
        glBegin(GL_QUAD_STRIP);  // the band between ring i and ring i+1: upper, then lower
        for (int j = 0; j < columns; ++j) {
            const glm::vec3& upper = mesh.vertex[(i + 1) * columns + j];
            const glm::vec3& lower = mesh.vertex[i * columns + j];
            glVertex3f(upper.x, upper.y, upper.z);
            glVertex3f(lower.x, lower.y, lower.z);
        }
        glEnd();
    }
}

void multShearXByY(float k) {
    // Column-major, as OpenGL stores it: the second column carries x += k * y.
    const GLfloat shear[16] = {1.0f, 0.0f, 0.0f, 0.0f,
                               k,    1.0f, 0.0f, 0.0f,
                               0.0f, 0.0f, 1.0f, 0.0f,
                               0.0f, 0.0f, 0.0f, 1.0f};
    glMultMatrixf(shear);
}

}  // namespace team04
