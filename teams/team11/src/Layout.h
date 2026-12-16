#pragma once

// team11 - the plan of the plot, as data.
//
// Everything that has a place in the plot is described here by numbers (a pose,
// a rectangle, a list of spots). The drawing code only reads this plan, so
// moving a building, adding a tree or changing a colour never means editing a
// vertex. The plan is made once, in Zone::init().

#include <vector>

#include "Car.h"
#include "Common.h"
#include "Props.h"

namespace team11 {

// The test-drive circuit: a closed curve made of four cubic Bezier curves.
struct Circuit {
    glm::vec2 center{0.0f, 0.0f};
    float radiusX = 27.0f, radiusZ = 13.5f;  // half sizes of the centre line
    float roadHalfWidth = 2.75f;

    std::vector<glm::vec2> points;  // the centre line, sampled (x, z)
    std::vector<glm::vec2> tangents;  // unit tangent at every sample
    std::vector<float> distance;    // length of the curve from the start to every sample
    float length = 0.0f;

    void build(const glm::vec2& middle, float rx, float rz);
    // Position and direction after travelling s metres from the start.
    void at(float s, glm::vec2& position, glm::vec2& direction) const;
    // How far (x, z) is from the centre line.
    float distanceTo(float x, float z) const;
};

struct Rect {
    float cx, cz, w, d;  // centre and size on the ground
    bool contains(float x, float z, float margin = 0.0f) const;
};

struct TreeSpot {
    float x, z, scale, yawDegrees;
    TreeKind kind;
};
struct RecursiveTreeSpot {
    float x, z, scale, yawDegrees;
    Rgb leaves;
};
struct LampSpot {
    float x, z, yawDegrees;
};
struct FlagSpot {
    float x, z, yawDegrees;
    Rgb top, bottom;
};
struct PostSpot {
    float x, z;
};
struct RopeSpan {
    float x, zFrom, zTo;  // a rope hangs between two posts that share x
};
struct BoardSpot {
    float x, z, yawDegrees;
    Rgb panel;
};
struct BenchSpot {
    float x, z, yawDegrees;
};
struct CarSpot {  // a car that stands outdoors on its own
    glm::vec3 position;
    float yawDegrees;
    CarSpec spec;
};
struct Bay {  // a parking pad with a car on it
    Rect pad;
    CarSpot car;
};
struct CarpetPiece {
    float zFrom, zTo;  // the carpet is cut where the circuit crosses it
};

struct SitePlan {
    float halfWidth = 40.0f, halfDepth = 50.0f;  // read from plot(), never typed in

    // Where the structures stand (each one is modelled in its own frame).
    Pose hall, serviceCenter, pitTower, landmark, hillClimb, outdoorTurntable;

    Circuit circuit;
    Rect plaza{0, 0, 0, 0};       // the paved apron in front of the hall
    Rect gatePlaza{0, 0, 0, 0};   // the paved square just inside the gate
    std::vector<Rect> paths;
    std::vector<Bay> bays;
    std::vector<CarSpot> circuitCars;

    float carpetHalfWidth = 2.5f;
    std::vector<CarpetPiece> carpet;
    std::vector<PostSpot> posts;
    std::vector<RopeSpan> ropes;

    std::vector<TreeSpot> trees;
    std::vector<RecursiveTreeSpot> showTrees;
    std::vector<LampSpot> lamps;
    std::vector<FlagSpot> flags;
    std::vector<BoardSpot> boards;
    std::vector<BenchSpot> benches;
    std::vector<BenchSpot> flowerBeds;
    std::vector<float> hedgeEdges;      // x where each hedge starts (the gate stays open between them)
};

SitePlan makeSitePlan(const citylab::PlotInfo& plot);

}  // namespace team11
