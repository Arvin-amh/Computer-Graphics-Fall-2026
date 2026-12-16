#pragma once

#include "Geometry.h"

namespace team12 {

std::array<unsigned, 7> stadiumGlyph(char letter);

struct RoofSupport {
    glm::vec3 columnTop;
    glm::vec3 beamCenter;
    float beamLength;
    float yaw;
    float pitch;
};

struct StadiumRoof {
    Mesh membrane;
    Mesh fascia;
    Mesh liner;
    Mesh banners;
    Mesh lettering;
    Mesh scoreboard;
    Mesh scoreText;
    Mesh clockText;
    Mesh trusses;
    Mesh roofRing;
    Mesh lampHousings;
    Mesh lampFaces;
    std::array<glm::vec3, 6> bannerFixtures;
    std::vector<RoofSupport> supports;
    glm::vec3 canopyHinge;
};

StadiumRoof makeStadiumRoof(const StadiumLayout& layout);
void drawStadiumRoof(const StadiumRoof& roof);

class RoofSignLists {
public:
    void compile(const StadiumRoof& roof);
    void draw(const StadiumRoof& roof, float nightLight) const;

private:
    DisplayList fixtures_;
    DisplayList lampFaces_;
    DisplayList banners_;
    DisplayList lettering_;
    DisplayList scoreboard_;
};

}  // namespace team12
