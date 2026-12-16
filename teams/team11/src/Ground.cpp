#include "Ground.h"

#include <cmath>

namespace team11 {

using namespace citylab;

namespace {

// Heights of the layers above the lawn (a few centimetres apart: no z-fighting).
constexpr float kLawnStripeY = 0.01f;
constexpr float kPlazaY = 0.03f, kTileY = 0.04f, kPathY = 0.05f, kPadY = 0.06f;
constexpr float kRoadY = 0.08f, kMarkingY = 0.10f, kCarpetY = 0.12f, kCarpetTrimY = 0.13f;
constexpr float kHedgeHeight = 1.0f, kHedgeThickness = 1.2f;

void flatRect(float cx, float y, float cz, float w, float d) {
    glPushMatrix();
    glTranslatef(cx, y, cz);
    shapes::plane(w, d);
    glPopMatrix();
}

void flatRect(const Rect& r, float y) { flatRect(r.cx, y, r.cz, r.w, r.d); }

// A paved rectangle with a chequer of darker tiles on it.
void tiledRect(const Rect& r, float tile) {
    setColor(palette::kPaving);
    flatRect(r, kPlazaY);
    setColor(palette::kPavingDark);
    const int nx = static_cast<int>(r.w / tile), nz = static_cast<int>(r.d / tile);
    for (int i = 0; i < nx; ++i)
        for (int j = 0; j < nz; ++j)
            if ((i + j) % 2 == 0)
                flatRect(r.cx - 0.5f * r.w + tile * (static_cast<float>(i) + 0.5f), kTileY,
                         r.cz - 0.5f * r.d + tile * (static_cast<float>(j) + 0.5f), tile, tile);
}

// A band that follows the circuit, `offset` metres to the side of the centre line.
void ribbon(const Circuit& c, float offset, float width, float y, size_t first, size_t count, size_t step = 1) {
    const size_t n = c.points.size();
    glBegin(GL_QUAD_STRIP);
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (size_t k = 0; k <= count; k += step) {
        const size_t i = (first + k) % n;
        const glm::vec2 side(-c.tangents[i].y, c.tangents[i].x);
        const glm::vec2 a = c.points[i] + side * (offset - 0.5f * width);
        const glm::vec2 b = c.points[i] + side * (offset + 0.5f * width);
        glVertex3f(a.x, y, a.y);
        glVertex3f(b.x, y, b.y);
    }
    glEnd();
}

void drawCircuit(const Circuit& c) {
    const size_t n = c.points.size();
    setColor(palette::kAsphalt);
    ribbon(c, 0.0f, 2.0f * c.roadHalfWidth, kRoadY, 0, n);
    setColor(palette::kLineWhite);  // edge lines
    ribbon(c, c.roadHalfWidth - 0.35f, 0.15f, kMarkingY, 0, n);
    ribbon(c, -(c.roadHalfWidth - 0.35f), 0.15f, kMarkingY, 0, n);
    setColor(palette::kLineYellow);  // dashed centre line: two samples drawn, two skipped
    for (size_t i = 0; i < n; i += 4) ribbon(c, 0.0f, 0.15f, kMarkingY, i, 2);
    for (size_t i = 0; i < n; i += 2) {  // red and white kerbs on both edges
        setColor((i / 2) % 2 == 0 ? palette::kRed : palette::kWhite);
        ribbon(c, c.roadHalfWidth + 0.25f, 0.5f, kMarkingY, i, 2);
        ribbon(c, -(c.roadHalfWidth + 0.25f), 0.5f, kMarkingY, i, 2);
    }
}

void drawBay(const Rect& pad) {
    setColor({0.26f, 0.27f, 0.30f});
    flatRect(pad, kPadY);
    setColor(palette::kLineWhite);
    const float hx = 0.5f * pad.w - 0.15f, hz = 0.5f * pad.d - 0.15f;
    flatRect(pad.cx, kPadY + 0.01f, pad.cz - hz, pad.w - 0.3f, 0.12f);
    flatRect(pad.cx, kPadY + 0.01f, pad.cz + hz, pad.w - 0.3f, 0.12f);
    flatRect(pad.cx - hx, kPadY + 0.01f, pad.cz, 0.12f, pad.d - 0.3f);
    flatRect(pad.cx + hx, kPadY + 0.01f, pad.cz, 0.12f, pad.d - 0.3f);
}

glm::mat4 frameAt(float x, float z, float yawDegrees) {
    return poseMatrix({{x, 0.0f, z}, yawDegrees});
}

}  // namespace

void drawGround(const SitePlan& plan) {
    const float halfW = plan.halfWidth, halfD = plan.halfDepth;

    // lawn with mown stripes
    setColor(palette::kGrass);
    flatRect(0.0f, 0.0f, 0.0f, 2.0f * halfW, 2.0f * halfD);
    setColor(palette::kGrassLight);
    for (float z = -halfD + 2.5f; z < halfD - 2.0f; z += 10.0f) flatRect(0.0f, kLawnStripeY, z, 2.0f * halfW, 5.0f);

    tiledRect(plan.plaza, 4.0f);
    tiledRect(plan.gatePlaza, 2.5f);
    setColor(palette::kPaving);
    for (const Rect& p : plan.paths) flatRect(p, kPathY);

    drawCircuit(plan.circuit);
    for (const Bay& b : plan.bays) drawBay(b.pad);

    // red carpet in pieces (the road crosses it) with gold trim
    for (const CarpetPiece& piece : plan.carpet) {
        const float length = piece.zTo - piece.zFrom, middle = 0.5f * (piece.zFrom + piece.zTo);
        setColor(palette::kCarpet);
        flatRect(0.0f, kCarpetY, middle, 2.0f * plan.carpetHalfWidth, length);
        setColor({0.70f, 0.55f, 0.18f});
        for (float side : {-1.0f, 1.0f}) flatRect(side * (plan.carpetHalfWidth - 0.15f), kCarpetTrimY, middle, 0.12f, length);
    }

    // hedges along the street: two stretches with the gate left open between them
    setColor(palette::kHedge);
    for (size_t i = 0; i + 1 < plan.hedgeEdges.size(); i += 2) {
        const float x0 = plan.hedgeEdges[i], x1 = plan.hedgeEdges[i + 1];
        scaledBoxOnBase(0.5f * (x0 + x1), 0.0f, halfD - 1.6f, x1 - x0, kHedgeHeight, kHedgeThickness);
    }
}

void drawScenery(const SitePlan& plan) {
    for (const TreeSpot& t : plan.trees) {
        glPushMatrix();
        glTranslatef(t.x, 0.0f, t.z);
        glRotatef(t.yawDegrees, 0.0f, 1.0f, 0.0f);
        glScalef(t.scale, t.scale, t.scale);
        drawTree(t.kind);
        glPopMatrix();
    }
    for (const RecursiveTreeSpot& t : plan.showTrees) {
        glPushMatrix();
        glTranslatef(t.x, 0.0f, t.z);
        glRotatef(t.yawDegrees, 0.0f, 1.0f, 0.0f);
        glScalef(t.scale, t.scale, t.scale);
        drawRecursiveTree(t.leaves);
        glPopMatrix();
    }
    for (const LampSpot& l : plan.lamps) {
        glPushMatrix();
        glTranslatef(l.x, 0.0f, l.z);
        glRotatef(l.yawDegrees, 0.0f, 1.0f, 0.0f);
        drawLampPost();
        glPopMatrix();
    }
    for (const FlagSpot& f : plan.flags) {
        glPushMatrix();
        glTranslatef(f.x, 0.0f, f.z);
        glRotatef(f.yawDegrees, 0.0f, 1.0f, 0.0f);
        drawFlagPole(f.top, f.bottom);
        glPopMatrix();
    }
    for (const BoardSpot& b : plan.boards) {
        glPushMatrix();
        glTranslatef(b.x, 0.0f, b.z);
        glRotatef(b.yawDegrees, 0.0f, 1.0f, 0.0f);
        drawModelBoard(b.panel);
        glPopMatrix();
    }
    for (const PostSpot& p : plan.posts) {
        glPushMatrix();
        glTranslatef(p.x, kCarpetY, p.z);
        drawStanchion();
        glPopMatrix();
    }
    for (const RopeSpan& r : plan.ropes) {
        glPushMatrix();
        glTranslatef(r.x, kCarpetY, r.zFrom);
        glRotatef(-90.0f, 0.0f, 1.0f, 0.0f);  // Ry(-90): the rope's +x now runs along +z
        drawRope(r.zTo - r.zFrom);
        glPopMatrix();
    }
    for (const BenchSpot& b : plan.benches) {
        glPushMatrix();
        glTranslatef(b.x, 0.0f, b.z);
        glRotatef(b.yawDegrees, 0.0f, 1.0f, 0.0f);
        props::bench();
        glPopMatrix();
    }
    for (const BenchSpot& b : plan.flowerBeds) {
        glPushMatrix();
        glTranslatef(b.x, 0.0f, b.z);
        glRotatef(b.yawDegrees, 0.0f, 1.0f, 0.0f);
        props::flowerBed();
        glPopMatrix();
    }
    auto placeCar = [](const CarSpot& c) {
        glPushMatrix();
        glTranslatef(c.position.x, c.position.y, c.position.z);
        glRotatef(c.yawDegrees, 0.0f, 1.0f, 0.0f);
        drawCar(c.spec);
        glPopMatrix();
    };
    for (const Bay& b : plan.bays) placeCar(b.car);
    for (const CarSpot& c : plan.circuitCars) placeCar(c);
}

void addSceneryColliders(Context& ctx, const SitePlan& plan) {
    for (const TreeSpot& t : plan.trees) addPlotCollider(ctx, t.x - 0.35f, 0.0f, t.z - 0.35f, t.x + 0.35f, 4.0f, t.z + 0.35f);
    for (const RecursiveTreeSpot& t : plan.showTrees) addPlotCollider(ctx, t.x - 0.3f, 0.0f, t.z - 0.3f, t.x + 0.3f, 4.0f, t.z + 0.3f);
    for (const LampSpot& l : plan.lamps) addPlotCollider(ctx, l.x - 0.25f, 0.0f, l.z - 0.25f, l.x + 0.25f, kLampHeight, l.z + 0.25f);
    for (const FlagSpot& f : plan.flags) addPlotCollider(ctx, f.x - 0.2f, 0.0f, f.z - 0.2f, f.x + 0.2f, kFlagPoleHeight, f.z + 0.2f);
    for (const BoardSpot& b : plan.boards)
        addColliderBox(ctx, frameAt(b.x, b.z, b.yawDegrees), {-1.2f, 0.0f, -0.15f}, {1.2f, 2.0f, 0.15f});
    for (const BenchSpot& b : plan.benches) addColliderBox(ctx, frameAt(b.x, b.z, b.yawDegrees), {-1.0f, 0.0f, -0.4f}, {1.0f, 0.9f, 0.4f});
    for (const BenchSpot& b : plan.flowerBeds) addColliderBox(ctx, frameAt(b.x, b.z, b.yawDegrees), {-1.5f, 0.0f, -0.6f}, {1.5f, 0.6f, 0.6f});
    auto carCollider = [&](const CarSpot& c) {
        const float l = 0.5f * carLength(c.spec.style), w = 0.5f * carWidth(c.spec.style);
        addColliderBox(ctx, frameAt(c.position.x, c.position.z, c.yawDegrees), {-l, 0.0f, -w}, {l, 1.5f, w});
    };
    for (const Bay& b : plan.bays) carCollider(b.car);
    for (const CarSpot& c : plan.circuitCars) carCollider(c);
    for (size_t i = 0; i + 1 < plan.hedgeEdges.size(); i += 2)
        addPlotCollider(ctx, plan.hedgeEdges[i], 0.0f, plan.halfDepth - 2.2f, plan.hedgeEdges[i + 1], kHedgeHeight, plan.halfDepth - 1.0f);
}

}  // namespace team11
