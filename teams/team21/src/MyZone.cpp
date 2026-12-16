#include "Geometry.h"
#include "CivicBuildings.h"
#include "Palace.h"
#include "SquareGarden.h"

namespace team21 {
namespace {

constexpr Color lawn{0.34f, 0.43f, 0.26f};
constexpr Color paving{0.65f, 0.61f, 0.54f};
constexpr Color edge{0.48f, 0.46f, 0.41f};
constexpr float nightDaylightThreshold = 0.22f;

void drawSidePaths(float side, float halfWidth, float halfDepth, float plotDepth) {
    constexpr float crossing = 0.10f;

    rectangle(side * 4.3f, crossing, halfDepth / 2 + 13.5f, 0.4f, halfDepth - 27, edge);
    rectangle(side * (halfWidth - 4), 0.15f, 0, 3.2f, plotDepth - 14, paving);
    rectangle(side * (halfWidth - 14), crossing, -23, 18, 3.2f, paving);
    rectangle(side * (halfWidth - 15), crossing, 14, 23, 3.2f, paving);
    rectangle(side * 15, crossing, -36, 3.2f, 24, paving);
    rectangle(side * 25, crossing, 32.7f, 6, 5.3f, paving);
}

void drawSquare(const citylab::PlotInfo& plot) {
    const float halfWidth = plot.width / 2.0f;
    const float halfDepth = plot.depth / 2.0f;
    constexpr float path = 0.05f;
    constexpr float crossing = 0.10f;
    rectangle(0, 0, 0, plot.width, plot.depth, lawn);
    rectangle(0, crossing, halfDepth / 2, 8, halfDepth, paving);
    rectangle(0, path, 14, 53, 26, paving);
    rectangle(0, path, -0.6f, 8, 3.2f, paving);
    rectangle(0, path, 37, plot.width - 8, 5.5f, paving);
    rectangle(0, path, -23, plot.width - 30, 7, paving);
    for (float side : {-1.0f, 1.0f}) {
        drawSidePaths(side, halfWidth, halfDepth, plot.depth);
    }
    rectangle(0, path, -44, plot.width - 8, 3.2f, paving);
}

constexpr GLsizei listCount = 2;

}  // namespace

class CivicSquareZone : public citylab::Zone {
public:
    ~CivicSquareZone() override {
        if (scenery_ != 0) glDeleteLists(scenery_, listCount);
    }

    void init(citylab::Context& ctx) override {
        addPalaceColliders(ctx);
        addCivicColliders(ctx);
        addGardenColliders(ctx);

        scenery_ = glGenLists(listCount);
        if (scenery_ == 0) return;

        // Record complete day and night frames so each draw replays a flat list.
        glNewList(scenery_, GL_COMPILE);
        drawScenery(ctx.plot(), {false});
        glEndList();
        glNewList(scenery_ + 1, GL_COMPILE);
        drawScenery(ctx.plot(), {true});
        glEndList();
    }

    void update(const citylab::Frame& frame) override {
        night_ = frame.daylight < nightDaylightThreshold;
    }

    void draw(const citylab::Context& ctx) const override {
        if (night_) enableNightLights();
        if (scenery_ != 0) {
            glCallList(scenery_ + (night_ ? 1 : 0));
        } else {
            drawScenery(ctx.plot(), {night_});
        }
    }

private:
    static void drawScenery(const citylab::PlotInfo& plot, const Appearance& appearance) {
        drawSquare(plot);
        drawPalace(appearance);
        drawCivicBuildings(appearance);
        drawSquareGarden(appearance);
    }

    GLuint scenery_ = 0;
    bool night_ = false;
};

}  // namespace team21

CITYLAB_REGISTER_ZONE(team21::CivicSquareZone);
