// team04 - Cinema Multiplex
//
// The zone the city calls. init() works out the plan and records everything
// that never moves in a display list; draw() only draws.
//
//     py tools\citylab.py run team04      build and walk straight to the plot
//     py tools\citylab.py check team04    the same checks the graders run
//
// Keys at the plot: L switches the display list off and on, to compare the
// draw time (F3) with and without it. V shows a marker on a canopy vertex
// whose plot position we computed by hand (README.md, "Hand calculation").

#include "Scene.h"

namespace team04 {

using namespace citylab;

namespace {
// The outer top corner of the canopy at +55 degrees, carried by hand through
// T_b * T_e * T_canopy into plot coordinates (on a 100 m deep plot).
constexpr float kHandVertex[3] = {6.553f, 5.25f, -9.911f};
}  // namespace

class CinemaZone : public Zone {
public:
    void init(Context& ctx) override {
        scene_ = makeScene(ctx.plot());

        staticList_ = glGenLists(1);
        glNewList(staticList_, GL_COMPILE);
        drawStaticScene(scene_);
        glEndList();

        addColliders(ctx, scene_.layout);
        ctx.log("Cinema Multiplex on plot " + ctx.plot().id);
    }

    void draw(const Context& ctx) const override {
        if (useList_)
            glCallList(staticList_);
        else
            drawStaticScene(scene_);
        drawLamps(scene_.layout, 1.0f - ctx.frame().daylight);

        if (showMarker_) {
            glColor3f(1.0f, 0.0f, 1.0f);
            glPushMatrix();
            glTranslatef(kHandVertex[0], kHandVertex[1], kHandVertex[2]);
            shapes::sphere(0.25f, 8, 6);
            glPopMatrix();
        }
    }

    void onKey(int key) override {
        if (key == 'l') useList_ = !useList_;
        if (key == 'v') showMarker_ = !showMarker_;
    }

private:
    Scene scene_;
    GLuint staticList_ = 0;
    bool useList_ = true;
    bool showMarker_ = false;
};

}  // namespace team04

CITYLAB_REGISTER_ZONE(team04::CinemaZone);
