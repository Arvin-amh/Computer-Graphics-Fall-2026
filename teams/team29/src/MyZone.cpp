// team29 - Recycling Plant (plot EN-5)
//
// A recycling plant a visitor can walk through: from the gate along the
// promenade to the recycling symbol on the plaza, then left to the visitor
// centre, right to the weighbridge and the citizens' drop-off deck, and on to
// the sorting hall, the bale shed and the silos at the back.
//
//     python3 tools/citylab.py run team29      build and walk straight to the plot
//     python3 tools/citylab.py check team29    the checks the graders run
//
// Files:
//   SiteLayout   where everything goes, as data computed from the plot size
//   Primitives   block() and the hand-made shapes (vertex by vertex)
//   Fixtures     reusable objects: bins, bales, skips, trees, windows, truck
//   Buildings    sorting hall, conveyor, visitor centre, bale shed, silos
//   Yard         gatehouse, weighbridge, barrier, drop-off deck, landmark
//   Grounds      lawns, roads, paths, markings, fence, garden
//   Site         draws the whole plot and registers the colliders

#include <citylab/CityLab.h>

#include "Site.h"

namespace team29 {

using namespace citylab;

// Everything on the plot is static in phase 1, so it is compiled once into a
// display list and draw() only replays it. Set to false to draw it directly;
// the report compares the draw() time of both.
constexpr bool kUseDisplayList = true;

class RecyclingPlantZone : public Zone {
public:
    void init(Context& ctx) override {
        site_ = SiteLayout::fromPlot(ctx.plot());
        meshes_ = buildMeshes();
        if constexpr (kUseDisplayList) {
            scene_ = glGenLists(1);
            glNewList(scene_, GL_COMPILE);
            drawSite(site_, meshes_);
            glEndList();
        }
        addColliders(ctx, site_);
        ctx.log("recycling plant ready on plot " + ctx.plot().id);
    }

    void draw(const Context&) const override {
        if constexpr (kUseDisplayList) {
            glCallList(scene_);
        } else {
            drawSite(site_, meshes_);
        }
    }

private:
    SiteLayout site_;
    SiteMeshes meshes_;
    GLuint scene_ = 0;
};

}  // namespace team29

CITYLAB_REGISTER_ZONE(team29::RecyclingPlantZone);
