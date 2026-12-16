// team08 - Shopping Mall (plot CO-2)
//
// A three-storey glass mall crowned by a glass dome, a food court with a
// vaulted roof and a terrace, and a parking garage, around a boulevard and a
// fountain plaza that lead in from the street gate.
//
//     python3 tools/citylab.py run team08      build and walk straight to the plot
//     python3 tools/citylab.py check team08    the same checks the graders run
//
// Keys at the plot:  O  swap two transforms of the garage barrier (order experiment)
//                    V  show the hand-computed awning vertex (report)

#include <memory>
#include <sstream>

#include <citylab/CityLab.h>
#include <glm/gtc/matrix_transform.hpp>

#include "Buildings.h"
#include "CustomShapes.h"
#include "Layout.h"
#include "Site.h"

namespace team08 {

using namespace citylab;

namespace {
// The front-left bottom corner of the food-court awning (vertex A of the
// unit wedge), worked out by hand in the report:
//     M = T(fc) . T(anchor) . T(p) . Rx(15) . T(-p) . S(21, 0.3, 2.2)
constexpr float kAwningVertexX = 16.500f;
constexpr float kAwningVertexY = 2.841f;
constexpr float kAwningVertexZ = 15.047f;

// The same matrix product, computed by glm, to check the hand calculation.
glm::vec3 awningVertexByMatrix(const SiteLayout& layout) {
    const float d = kAwningDepth, t = kAwningThickness;
    glm::mat4 M(1.0f);
    M = glm::translate(M, glm::vec3(layout.foodCourt.x, layout.foodCourt.y, layout.foodCourt.z));
    M = glm::translate(M, glm::vec3(0.0f, kAwningY, kFoodCourtDepth * 0.5f + d * 0.5f));
    M = glm::translate(M, glm::vec3(0.0f, t, -d * 0.5f));
    M = glm::rotate(M, glm::radians(kAwningTiltDegrees), glm::vec3(1.0f, 0.0f, 0.0f));
    M = glm::translate(M, glm::vec3(0.0f, -t, d * 0.5f));
    M = glm::scale(M, glm::vec3(kAwningWidth, t, d));
    return glm::vec3(M * glm::vec4(-0.5f, 0.0f, 0.5f, 1.0f));
}
}  // namespace

class MallZone : public Zone {
public:
    void init(Context& ctx) override {
        layout_ = std::make_unique<SiteLayout>(ctx.plot());
        dome_.build(kDomeRadius, kDomeHeight, 32, 12);  // Ry-revolved profile, computed once

        // Everything that never moves is compiled once into a display list.
        scenery_ = glGenLists(1);
        glNewList(scenery_, GL_COMPILE);
        drawSite(*layout_, dome_);
        drawMall(*layout_, dome_);
        drawFoodCourt(*layout_);
        drawGarage(*layout_);
        glEndList();

        addSiteColliders(ctx, *layout_);
        addBuildingColliders(ctx, *layout_);

        const glm::vec3 v = awningVertexByMatrix(*layout_);
        std::ostringstream msg;
        msg << "awning vertex by glm: (" << v.x << ", " << v.y << ", " << v.z << "), by hand: ("
            << kAwningVertexX << ", " << kAwningVertexY << ", " << kAwningVertexZ << ")";
        ctx.log(msg.str());
    }

    void update(const Frame&) override {}  // nothing moves in phase 1

    void draw(const Context&) const override {
        glCallList(scenery_);
        drawBarrier(*layout_, swappedOrder_);

        if (showVertex_) {  // a small sphere on the hand-computed vertex
            glPushMatrix();
            glTranslatef(kAwningVertexX, kAwningVertexY, kAwningVertexZ);
            glColor3f(1.0f, 0.1f, 0.6f);
            shapes::sphere(0.15f, 12, 8);
            glPopMatrix();
        }
    }

    void reset() override {
        swappedOrder_ = false;
        showVertex_ = false;
    }

    void onKey(int key) override {
        if (key == 'o') swappedOrder_ = !swappedOrder_;
        if (key == 'v') showVertex_ = !showVertex_;
    }

private:
    std::unique_ptr<SiteLayout> layout_;
    RevolvedDome dome_;
    GLuint scenery_ = 0;
    bool swappedOrder_ = false;
    bool showVertex_ = false;
};

}  // namespace team08

CITYLAB_REGISTER_ZONE(team08::MallZone);
