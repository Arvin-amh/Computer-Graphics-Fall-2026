#pragma once

#include "Geometry.h"

namespace team12 {

struct StadiumShell {
    Mesh plinth;
    Mesh walls;
    Mesh portalFrames;
    Mesh redPanels;
    Mesh whitePanels;
    Mesh lightPanels;
};

StadiumShell makeStadiumShell(const StadiumLayout& layout, citylab::Context& ctx);

class ArchitectureLists {
public:
    void compile(const StadiumShell& shell);
    void draw(const StadiumShell& shell, float nightLight) const;

private:
    DisplayList base_;
    std::array<DisplayList, 3> panels_;
};

}  // namespace team12
