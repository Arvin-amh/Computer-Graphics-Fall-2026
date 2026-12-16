#include <array>
#include <cmath>

#include <citylab/CityLab.h>

#include "Aircraft.h"
#include "Geometry.h"
#include "Towers.h"

namespace team07 {
namespace {

void paving(float left, float right, float back, float front, float height, const glm::vec3& tone) {
    drawPaving({(left + right) / 2.0f, height, (back + front) / 2.0f}, {right - left, front - back}, tone);
}

void drawPlaza(const citylab::PlotInfo& plot, const glm::vec3& north, const glm::vec3& aircraft) {
    const float halfWidth = plot.width / 2.0f;
    const float halfDepth = plot.depth / 2.0f;
    constexpr glm::vec3 grass{0.29f, 0.37f, 0.28f};
    constexpr glm::vec3 stone{0.55f, 0.53f, 0.48f};
    constexpr glm::vec3 seam{0.40f, 0.38f, 0.35f};
    constexpr glm::vec3 curb{0.78f, 0.74f, 0.62f};
    constexpr glm::vec3 asphalt{0.28f, 0.30f, 0.29f};

    const ModelMatrix plaza;
    glTranslatef(0, kPodium, 0);
    paving(-halfWidth, halfWidth, -halfDepth, kPlazaFront, -.012f, grass);

    const float spine = plot.gateWidth / 2.0f + 1.0f;
    const float courtBack = north.z + kTowerHalfWidth;
    paving(-spine, spine, courtBack, kPlazaFront, 0.022f, stone);
    paving(-0.276f * plot.width, 0.276f * plot.width, courtBack, 5.0f, 0.030f, stone);
    for (float z = kPlazaFront - 2.4f; z > 5.0f; z -= 2.4f) {
        paving(-spine, spine, z - 0.013f, z + 0.013f, 0.025f, seam);
    }
    for (const float x : {-spine + 0.70f, spine - 0.70f}) {
        paving(x - 0.065f, x + 0.065f, 5.0f, kPlazaFront, 0.028f, curb);
    }

    constexpr float apronHalfWidth = 10.1f;
    constexpr float apronHalfLength = 11.18f;
    constexpr float stepsOffset = 2.615f;
    paving(spine - 0.09f, aircraft.x - apronHalfWidth, aircraft.z + stepsOffset - 1.64f,
           aircraft.z + stepsOffset + 1.64f, 0.025f, stone);
    paving(aircraft.x - apronHalfWidth, aircraft.x + apronHalfWidth, aircraft.z - apronHalfLength,
           aircraft.z + apronHalfLength, 0.020f, asphalt);
    for (float offset : {-9.58f, 9.58f}) {
        const float x = aircraft.x + offset;
        paving(x - 0.05f, x + 0.05f, aircraft.z - 10.72f, aircraft.z + 10.72f, 0.027f, curb);
    }
    for (float z : {-9.70f, -8.75f, 8.75f, 9.70f}) {
        paving(aircraft.x - 0.96f, aircraft.x + 0.96f, aircraft.z + z - 0.08f, aircraft.z + z + 0.08f, 0.028f, curb);
    }
    paving(aircraft.x - apronHalfWidth, aircraft.x - 4.65f, aircraft.z + stepsOffset - 0.12f,
           aircraft.z + stepsOffset + 0.12f, 0.029f, curb);
}

}  // namespace

class OfficePlot final : public citylab::Zone {
public:
    void init(citylab::Context& ctx) override {
        const auto& plot = ctx.plot();
        towers_ = {{
            {{-0.156f * plot.width, kPodium, -0.17f * plot.depth}, true},
            {{0.156f * plot.width, kPodium, -0.06f * plot.depth}, false},
        }};
        towers_.back().scranton = loadScrantonOffice(ctx);
        finishes_.init(ctx, towers_.back().scranton);
        addPodiumColliders(ctx);
        aircraft_ = {0.273f * plot.width, kPodium, 0.234f * plot.depth};
        for (const Tower& tower : towers_) {
            addTowerColliders(ctx, tower);
        }
        addAircraftColliders(ctx, aircraft_);
        flightSkyline_ = ctx.loadTexture("assets/skyline.png");
        reset();
    }

    void reset() override {
        aboard_ = false;
        ride_ = -1;
    }

    void onKey(int key) override {
        if (key == 'p' && aboard_) ride_ = ride_ < 0 ? 0.f : -1.f;
    }

    void update(const citylab::Frame& frame) override {
        const auto local = frame.cameraPosition - aircraft_;
        aboard_ =
            std::abs(local.x) < 1.01f && local.z > -5.02f && local.z < 4.96f && local.y > 1.44f && local.y < 3.69f;
        if (ride_ >= 0) {
            ride_ += frame.dt;
            if (!aboard_ || ride_ >= kRideDuration) ride_ = -1;
        }
    }

    void draw(const citylab::Context& ctx) const override {
        if (ride_ >= 0) {
            drawAircraft(aircraft_, finishes_.signs, flightSkyline_, ride_);
            return;
        }
        const auto eye = ctx.frame().cameraPosition;
        drawPodium(ctx, finishes_);
        // Past the first bend the maze has no view of the plaza.
        if (eye.y < kPodium && eye.z < kPlazaFront - 10.f && std::abs(eye.x) < ctx.plot().width * .5f &&
            eye.z > -ctx.plot().depth * .5f)
            return;
        drawPlaza(ctx.plot(), towers_.front().position, aircraft_);
        for (const Tower& tower : towers_) {
            drawTower(tower, ctx.frame(), finishes_);
        }
        drawAircraft(aircraft_, finishes_.signs, flightSkyline_, ride_);
    }

private:
    std::array<Tower, 2> towers_{};
    glm::vec3 aircraft_{0.0f};
    Finishes finishes_;
    GLuint flightSkyline_{};
    bool aboard_{};
    float ride_{-1.f};
};

}  // namespace team07

CITYLAB_REGISTER_ZONE(team07::OfficePlot);
