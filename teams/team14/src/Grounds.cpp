#include <algorithm>
#include <vector>

#include "Primitives.h"
#include "Structures.h"

namespace team14 {

using namespace citylab;

namespace {

// Layer heights above the ground, a few centimetres apart against z-fighting.
constexpr float kLawnY = 0.01f, kPathY = 0.02f, kDeckY = 0.025f, kPlazaY = 0.03f;
constexpr float kFenceHeight = 1.1f, kFenceInset = 0.3f;

// The lawn covers the whole plot except the pool openings: the plot is cut
// into bands at every hole edge, and each band is filled between the holes.
void drawLawnWithHoles(const SiteLayout& site, const std::vector<Rect>& holes) {
    std::vector<float> zs = {-site.halfDepth, site.halfDepth};
    for (const Rect& h : holes) {
        zs.push_back(h.z0);
        zs.push_back(h.z1);
    }
    std::sort(zs.begin(), zs.end());
    for (size_t b = 0; b + 1 < zs.size(); ++b) {
        const float z0 = zs[b], z1 = zs[b + 1];
        if (z1 - z0 < 1e-3f) continue;
        std::vector<Rect> cuts;  // holes that cover this band, left to right
        for (const Rect& h : holes)
            if (h.z0 <= z0 && h.z1 >= z1) cuts.push_back(h);
        std::sort(cuts.begin(), cuts.end(), [](const Rect& a, const Rect& c) { return a.x0 < c.x0; });
        float x = -site.halfWidth;
        for (const Rect& h : cuts) {
            if (h.x0 > x) patch(x, z0, h.x0, z1, kLawnY);
            x = std::max(x, h.x1);
        }
        if (x < site.halfWidth) patch(x, z0, site.halfWidth, z1, kLawnY);
    }
}

// A deck ring of the given width around a pool opening.
void drawDeckAround(const Rect& hole, float width) {
    patch(hole.x0 - width, hole.z1, hole.x1 + width, hole.z1 + width, kDeckY);
    patch(hole.x0 - width, hole.z0 - width, hole.x1 + width, hole.z0, kDeckY);
    patch(hole.x0 - width, hole.z0, hole.x0, hole.z1, kDeckY);
    patch(hole.x1, hole.z0, hole.x1 + width, hole.z1, kDeckY);
}

// The plaza is paved in two tones, a grid of square slabs.
void drawPlaza(const Rect& plaza) {
    constexpr float kSlab = 3.5f;
    int row = 0;
    for (float z = plaza.z0; z < plaza.z1 - 1e-3f; z += kSlab, ++row) {
        int col = 0;
        for (float x = plaza.x0; x < plaza.x1 - 1e-3f; x += kSlab, ++col) {
            setColor((row + col) % 2 ? palette::kPlaza : palette::kPaving);
            patch(x, z, std::min(x + kSlab, plaza.x1), std::min(z + kSlab, plaza.z1), kPlazaY);
        }
    }
}

// A glass fence around the plot with the gate left open.
void drawFence(const SiteLayout& site) {
    const float W = site.halfWidth - kFenceInset, D = site.halfDepth - kFenceInset;
    const float gate = site.gateHalfWidth + 0.5f;
    struct Run {
        glm::vec3 centre;
        float length, yawDeg;
    };
    const Run runs[] = {
        {{0.0f, 0.0f, -D}, 2.0f * W, 0.0f},                          // back
        {{-W, 0.0f, 0.0f}, 2.0f * D, 90.0f},                         // left
        {{W, 0.0f, 0.0f}, 2.0f * D, 90.0f},                          // right
        {{-(W + gate) * 0.5f, 0.0f, D}, W - gate, 0.0f},             // front, left of the gate
        {{(W + gate) * 0.5f, 0.0f, D}, W - gate, 0.0f},              // front, right of the gate
    };
    for (const Run& r : runs) {
        glPushMatrix();
        glTranslatef(r.centre.x, r.centre.y, r.centre.z);
        glRotatef(r.yawDeg, 0.0f, 1.0f, 0.0f);
        setColor(palette::kSteel);
        railing(r.length, kFenceHeight, 2.5f);
        setColor(palette::kHedge);  // a low hedge along the inside of the fence
        blockAt({0.0f, 0.0f, 0.0f}, r.length, 0.5f, 0.6f);
        glPopMatrix();
    }
}

}  // namespace

void drawGrounds(const SiteLayout& site) {
    const std::vector<Rect> holes = {site.leisurePool.hole(), site.divingPool.hole(), site.splashPool.hole()};
    setColor(palette::kLawn);
    drawLawnWithHoles(site, holes);

    setColor(palette::kPaving);
    for (const Rect& p : site.paths) patch(p.x0, p.z0, p.x1, p.z1, kPathY);

    setColor(palette::kDeck);
    drawDeckAround(site.leisurePool.hole(), 2.5f);
    drawDeckAround(site.divingPool.hole(), 2.0f);
    drawDeckAround(site.splashPool.hole(), 1.0f);

    drawPlaza(site.plaza);
    drawFence(site);
}

}  // namespace team14
