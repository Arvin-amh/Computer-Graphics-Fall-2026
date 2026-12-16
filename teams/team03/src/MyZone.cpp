#include <citylab/CityLab.h>

#include "scene/Ground.h"
#include "scene/LandscapeDetails.h"
#include "scene/Landscaping.h"
#include "scene/Layout.h"

#include "buildings/MainExterior.h"
#include "buildings/MainInterior.h"
#include "buildings/MainLibrary.h"

#include "buildings/ChildrenExterior.h"
#include "buildings/ChildrenLibrary.h"
#include "buildings/LibraryRoof.h"
#include "buildings/ReadingPavilion.h"

#include "objects/BonusGeometry.h"
#include "objects/HingedParts.h"
#include "objects/Landmark.h"

#include <stdexcept>
#include <vector>

namespace team03 {

using namespace citylab;

class MyZone : public Zone {
public:
    void init(Context& ctx) override {
        // Create the scene layout.
        layout_ = createLayout(ctx.plot());

        // Create ground and paths.
        ground_ = createGroundPlan(layout_);

        // Create landscaping.
        gardens_ = createLandscaping(layout_, ground_);

        // Main library.
        mainLibrary_ = createMainLibrary(layout_.mainLibrary);

        // Reading pavilion.
        readingPavilion_ = createReadingPavilion(layout_.readingPavilion);

        // Children's library.
        childrenLibrary_ = createChildrenLibrary(layout_.childrenLibrary);

        // Custom sawtooth roof.
        libraryRoof_ = createLibraryRoof(mainLibrary_);

        // Hinged entrance door.
        mainDoor_ = createMainDoor(mainLibrary_.placement);

        // Hinged children's window.
        childrenWindow_ = createChildrenWindow(childrenLibrary_.placement);

        // Bonus geometry.
        bonusGeometry_ = createBonusGeometry(layout_);

        // Landscape detail colliders.
        registerLandscapeDetailColliders(ctx, layout_);

        // Main library colliders.
        registerMainLibraryColliders(ctx, mainLibrary_);

        // Main exterior entrance colliders.
        registerMainExteriorColliders(ctx, mainLibrary_.placement);

        // Reading pavilion colliders.
        registerReadingPavilionColliders(ctx, readingPavilion_);

        // Children's library colliders.
        buildingParts::registerColliders(ctx, childrenLibrary_);

        // Children's exterior colliders.
        registerChildrenExteriorColliders(ctx, childrenLibrary_.placement);

        // Landmark and plaza colliders.
        registerLandmarkColliders(ctx, layout_.landmark);

        // Hinged door collider.
        registerHingedCollider(ctx, mainLibrary_.placement, mainDoor_);

        // Hinged window collider.
        registerHingedCollider(ctx, childrenWindow_.isDoor ? mainLibrary_.placement : childrenLibrary_.placement,
                               childrenWindow_);

        // Bonus geometry colliders.
        registerBonusColliders(ctx, bonusGeometry_);

        // Compile all static geometry once.
        compileDisplayList();

        ctx.log("Public library initialized");

        ctx.log("Static geometry compiled into display list");
    }

    void draw(const Context&) const override { glCallList(displayList_); }

private:
    SceneLayout layout_{};

    GroundPlan ground_;

    std::vector<GardenBed> gardens_;

    MainLibraryModel mainLibrary_{};

    SecondaryBuildingModel readingPavilion_{};

    SecondaryBuildingModel childrenLibrary_{};

    LibraryRoofModel libraryRoof_{};

    HingedPart mainDoor_{};

    HingedPart childrenWindow_{};

    BonusGeometryModel bonusGeometry_{};

    GLuint displayList_ = 0;

    // Compile the complete static scene.
    void compileDisplayList() {
        displayList_ = glGenLists(1);

        if (displayList_ == 0) {
            throw std::runtime_error("Failed to create scene display list");
        }

        glNewList(displayList_, GL_COMPILE);

        drawScene();

        glEndList();
    }

    // Draw all static scene geometry.
    void drawScene() const {
        // Ground and pedestrian paths.
        drawGround(layout_, ground_);

        // Gardens and trees.
        drawLandscaping(gardens_);

        // Outdoor decorations.
        drawLandscapeDetails(layout_, ground_, gardens_);

        // Main library and furniture.
        drawMainLibrary(mainLibrary_);

        // Main library exterior decorations.
        drawMainExterior(mainLibrary_.placement);

        // Main library interior decorations.
        drawMainInteriorDetails(mainLibrary_);

        // Reading pavilion.
        drawReadingPavilion(readingPavilion_);

        // Children's library and furniture.
        buildingParts::draw(childrenLibrary_);

        // Children's exterior decorations.
        drawChildrenExterior(childrenLibrary_.placement);

        // Custom sawtooth roof.
        drawLibraryRoof(libraryRoof_, mainLibrary_.placement);

        // Landmark and plaza furniture.
        drawLandmark(layout_.landmark);

        // Hinged entrance door.
        drawHingedPart(mainLibrary_.placement, mainDoor_);

        // Hinged children's window.
        drawHingedPart(childrenLibrary_.placement, childrenWindow_);

        // Bonus geometry.
        drawBonusGeometry(bonusGeometry_);
    }
};

}  // namespace team03

CITYLAB_REGISTER_ZONE(team03::MyZone);
