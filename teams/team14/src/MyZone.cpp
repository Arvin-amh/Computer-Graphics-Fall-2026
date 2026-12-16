// team14 - Swimming Pool (plot SP-6): the team14 Aquatic Centre.
//
//     python3 tools/citylab.py run team14
//     python3 tools/citylab.py check team14

#include <citylab/CityLab.h>

#include "Layout.h"
#include "Palette.h"
#include "Scene.h"
#include "Structures.h"

namespace team14 {

using namespace citylab;

namespace {

// The kiosk awning's front-right lower corner, worked out by hand in the
// report (README, "Math in code"): M * (2.5, 0, 0.8, 1) in plot coordinates.
constexpr glm::vec3 kHandComputedVertex{15.151f, 1.903f, 3.147f};
constexpr float kMarkerRadius = 0.08f;

}  // namespace

class PoolZone : public Zone {
public:
    void init(Context& ctx) override {
        site_ = buildLayout(ctx.plot());

        staticScene_ = glGenLists(1);
        glNewList(staticScene_, GL_COMPILE);
        drawStaticScene(site_);
        glEndList();

        addSiteColliders(ctx, site_);
        ctx.log("aquatic centre ready on plot " + ctx.plot().id);
    }

    void draw(const Context&) const override {
        if (useDisplayList_)
            glCallList(staticScene_);
        else
            drawStaticScene(site_);

        drawKioskAwning(site_, swapOrder_);
        if (showMarker_) {
            glPushMatrix();
            glTranslatef(kHandComputedVertex.x, kHandComputedVertex.y, kHandComputedVertex.z);
            setColor(palette::kMarker);
            shapes::sphere(kMarkerRadius, 10, 6);
            glPopMatrix();
        }
    }

    void reset() override {
        showMarker_ = false;
        swapOrder_ = false;
        useDisplayList_ = true;
    }

    void onKey(int key) override {
        if (key == 'm') showMarker_ = !showMarker_;          // the hand-computed vertex marker
        if (key == 'o') swapOrder_ = !swapOrder_;            // the transform-order experiment
        if (key == 'l') useDisplayList_ = !useDisplayList_;  // display list on/off, for F3 timing
    }

private:
    SiteLayout site_;
    GLuint staticScene_ = 0;
    bool showMarker_ = false;
    bool swapOrder_ = false;
    bool useDisplayList_ = true;
};

}  // namespace team14

CITYLAB_REGISTER_ZONE(team14::PoolZone);
