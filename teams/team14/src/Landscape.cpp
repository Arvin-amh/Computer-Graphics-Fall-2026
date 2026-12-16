// Everything placed from the instance lists of the layout: loungers,
// umbrellas, café tables, palms, branching trees and the city's props.

#include "Furniture.h"
#include "Primitives.h"
#include "Structures.h"

namespace team14 {

using namespace citylab;

namespace {

constexpr int kTreeDepth = 3;  // 40 branches and 27 leaf clusters per tree

// Draws `count` instances of one geometry, each with its own placement.
template <typename DrawFn>
void drawEach(const std::vector<Placement>& places, DrawFn draw) {
    for (const Placement& p : places) {
        glPushMatrix();
        applyPlacement(p);
        draw();
        glPopMatrix();
    }
}

}  // namespace

void drawLandscape(const SiteLayout& site) {
    for (const LoungerSpec& l : site.loungers) {
        glPushMatrix();
        applyPlacement(l.place);
        sunLounger(l.backrestDeg);
        glPopMatrix();
    }
    drawEach(site.umbrellas, beachUmbrella);
    drawEach(site.tables, cafeTable);
    drawEach(site.palms, palmTree);
    drawEach(site.branchingTrees, [] { branchingTree(kTreeDepth); });

    // City props: not counted as our parts, only the human-scale details.
    for (const glm::vec3& p : site.lamps) {
        glPushMatrix();
        glTranslatef(p.x, p.y, p.z);
        props::parkLamp();
        glPopMatrix();
    }
    drawEach(site.benches, [] { props::bench(); });
    drawEach(site.flowerBeds, [] { props::flowerBed(); });
}

}  // namespace team14
