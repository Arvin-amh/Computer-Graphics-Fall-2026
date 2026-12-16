#include "Plot.h"

#include <optional>

namespace team01 {
namespace {

void drawCampus(const PlotLayout& layout) {
    drawSite(layout);
    drawCampusGrounds(layout);

    glPushMatrix();
    glTranslatef(layout.observatoryX, 0.0f, layout.observatoryZ);
    drawObservatory();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(layout.planetariumX, 0.0f, layout.planetariumZ);
    drawPlanetarium();
    glPopMatrix();
}

}  // namespace

class ObservatoryZone : public citylab::Zone {
public:
    ~ObservatoryZone() override {
        if (staticCampus_ != 0) glDeleteLists(staticCampus_, 1);
    }

    void init(citylab::Context& ctx) override {
        const auto& layout = layout_.emplace(ctx.plot());
        addSiteColliders(ctx, layout);
        addCampusColliders(ctx, layout);
        addObservatoryColliders(ctx, layout);
        addPlanetariumColliders(ctx, layout);
        staticCampus_ = glGenLists(1);
        if (staticCampus_ != 0) {
            glNewList(staticCampus_, GL_COMPILE);
            drawCampus(layout);
            glEndList();
        }
    }

    void draw(const citylab::Context&) const override {
        const auto& layout = *layout_;
        if (staticCampus_ != 0) glCallList(staticCampus_);
        else drawCampus(layout);

        glPushMatrix();
        glTranslatef(layout.planetariumX, 0.0f, layout.planetariumZ);
        drawPlanetariumShade(transformDemo_);
        glPopMatrix();
    }

    void onKey(int key) override {
        if (key == 'm') transformDemo_.showVertex = !transformDemo_.showVertex;
        if (key == 'o') transformDemo_.swappedOrder = !transformDemo_.swappedOrder;
    }

    void reset() override { transformDemo_ = {}; }

private:
    GLuint staticCampus_ = 0;
    TransformDemo transformDemo_;
    std::optional<PlotLayout> layout_;
};

}  // namespace team01

CITYLAB_REGISTER_ZONE(team01::ObservatoryZone);
