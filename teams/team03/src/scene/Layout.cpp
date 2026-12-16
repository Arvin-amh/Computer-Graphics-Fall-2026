#include "Layout.h"

namespace team03 {

SceneLayout createLayout(const citylab::PlotInfo& plot) {
    SceneLayout layout{};

    layout.width = plot.width;
    layout.depth = plot.depth;

    layout.halfWidth = plot.width / 2.0f;
    layout.halfDepth = plot.depth / 2.0f;

    layout.mainPathWidth = 8.0f;

    // Main library.
    layout.mainLibrary = {{0.0f, 0.0f, -0.29f * plot.depth}, {40.0f, 10.0f, 28.0f}};

    // Reading pavilion - slightly larger.
    layout.readingPavilion = {{-24.0f, 0.0f, 0.10f * plot.depth}, {28.0f, 4.8f, 28.0f}};

    // Children's library - larger and taller.
    layout.childrenLibrary = {{24.0f, 0.0f, 0.10f * plot.depth}, {28.0f, 6.0f, 28.0f}};

    // Central open-book landmark.
    layout.landmark = {{0.0f, 0.0f, 0.31f * plot.depth}, {6.4f, 5.0f, 6.4f}};

    return layout;
}

}  // namespace team03
