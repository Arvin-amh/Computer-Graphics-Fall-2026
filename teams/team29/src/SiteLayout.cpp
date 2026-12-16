#include "SiteLayout.h"

#include <cmath>

namespace team29 {
namespace {

constexpr float kPi = 3.14159265358979f;

// Across the plot (x), measured from its centre line: the gate is always there.
constexpr float kPromenadeHalfWidth = 2.5f;
constexpr float kLaneX0 = 10.0f, kLaneX1 = 16.5f;  // the truck lane
constexpr float kHallX0 = 2.0f;                    // west wall of the sorting hall

// Along the plot (z), measured from the back edge or from the street edge.
constexpr float kRoadFromBack = 35.0f, kRoadWidth = 8.0f;
constexpr float kPlazaFromStreet = 23.0f;

// Reused objects
constexpr float kBinSpacing = 0.8f;
constexpr float kBaleGap = 0.15f;
constexpr float kSkipSpacing = 4.2f;
constexpr int kBaleRows = 3;
constexpr int kVisitorFrontWindows = 6, kVisitorBackWindows = 4, kVisitorSideWindows = 2;
constexpr float kVisitorWindowY = 1.7f;     // window centre above its storey's floor
constexpr float kVisitorDoorBay = 2.5f;     // no window this close to the entrance
constexpr int kSolarRows = 2, kSolarColumns = 6;

}  // namespace

SiteLayout SiteLayout::fromPlot(const citylab::PlotInfo& plot) {
    SiteLayout s;
    const float hw = 0.5f * plot.width, hd = 0.5f * plot.depth;
    s.halfWidth = hw;
    s.halfDepth = hd;
    auto back = [hd](float d) { return -hd + d; };    // d metres in from the back fence
    auto street = [hd](float d) { return hd - d; };   // d metres in from the street
    auto left = [hw](float d) { return -hw + d; };    // d metres in from the west fence
    auto right = [hw](float d) { return hw - d; };    // d metres in from the east fence

    // ---- grounds ---------------------------------------------------------
    s.serviceRoad = {left(2.0f), right(2.0f), back(kRoadFromBack), back(kRoadFromBack + kRoadWidth)};
    s.backYard = {left(1.0f), right(1.0f), back(1.0f), s.serviceRoad.z0};
    s.promenade = {-kPromenadeHalfWidth, kPromenadeHalfWidth, s.serviceRoad.z1, hd};
    s.forecourt = {-7.0f, kLaneX0 - 2.0f, street(8.0f), hd};
    s.laneEntry = {s.forecourt.x1, kLaneX1, street(8.5f), street(2.0f)};
    s.truckLane = {kLaneX0, kLaneX1, s.serviceRoad.z0, s.laneEntry.z1};
    s.plazaCenter = {0.0f, street(kPlazaFromStreet)};

    // ---- drop-off: deck, ramp and the yards around them ------------------
    DropOffSpec& drop = s.dropOff;
    drop.deck = {right(12.0f), right(1.5f), s.serviceRoad.z1 + 2.0f, street(30.0f)};
    drop.ramp = {right(10.0f), right(1.5f), drop.deck.z1, street(20.0f)};
    s.lowerYard = {kLaneX1, drop.deck.x0, s.serviceRoad.z1, drop.deck.z1};
    s.dropOffForecourt = {kLaneX1, right(1.5f), drop.ramp.z1, street(10.0f)};

    // ---- gatehouse on the truck lane -------------------------------------
    const float laneCenter = 0.5f * (kLaneX0 + kLaneX1);
    GatehouseSpec& gate = s.gatehouse;
    gate.booth = {kLaneX1 + 1.7f, kLaneX1 + 5.3f, street(27.5f), street(23.5f)};
    gate.barrierHinge = {kLaneX1 + 0.8f, 1.0f, street(21.5f)};
    gate.weighbridge = {laneCenter - 1.7f, laneCenter + 1.7f, street(42.0f), street(28.0f)};

    // ---- sorting hall and its conveyor ------------------------------------
    SortingHallSpec& hall = s.hall;
    hall.footprint = {kHallX0, right(2.5f), back(2.5f), back(31.0f)};
    const float hallWidth = hall.footprint.width();
    hall.teeth = static_cast<int>(std::round(hallWidth / 7.0f));
    hall.truckDoorX = {-0.22f * hallWidth, 0.12f * hallWidth};
    hall.personDoorX = 0.36f * hallWidth;
    hall.signX = -0.40f * hallWidth;
    for (int i = 0; i < 8; ++i) hall.windowX.push_back(hallWidth * ((static_cast<float>(i) + 0.5f) / 8.0f - 0.5f));
    // The belt rises from its hopper and ends 0.2 m inside the west wall.
    const float run = hall.conveyorLength * std::cos(hall.conveyorAngle * kPi / 180.0f);
    hall.conveyorPivot = {hall.footprint.x0 + 0.2f - run, 1.2f, back(24.0f)};

    // ---- bale shed and silos ---------------------------------------------
    s.baleShed.footprint = {left(3.0f), left(26.5f), back(2.5f), back(18.0f)};
    for (const float d : {5.5f, 11.0f, 16.5f}) s.silos.push_back({left(31.0f), 0.0f, back(d)});

    // ---- visitor and education centre -------------------------------------
    VisitorCenterSpec& vc = s.visitorCenter;
    vc.position = {left(15.0f), 0.0f, street(41.0f)};
    const float w = vc.width, d = vc.depth;
    for (int storey = 0; storey < vc.storeys; ++storey) {
        std::vector<WindowSpec> windows;
        for (int i = 0; i < kVisitorFrontWindows; ++i) {
            const float x = w * ((static_cast<float>(i) + 0.5f) / kVisitorFrontWindows - 0.5f);
            if (storey == 0 && std::fabs(x) < kVisitorDoorBay) continue;  // the entrance is here
            windows.push_back({{x, kVisitorWindowY, 0.5f * d}, 0.0f});
        }
        for (int i = 0; i < kVisitorBackWindows; ++i) {
            const float x = w * ((static_cast<float>(i) + 0.5f) / kVisitorBackWindows - 0.5f);
            windows.push_back({{x, kVisitorWindowY, -0.5f * d}, 180.0f});
        }
        for (const float side : {-1.0f, 1.0f}) {
            for (int i = 0; i < kVisitorSideWindows; ++i) {
                const float z = d * ((static_cast<float>(i) + 0.5f) / kVisitorSideWindows - 0.5f);
                windows.push_back({{side * 0.5f * w, kVisitorWindowY, z}, 90.0f * side});
            }
        }
        vc.windows.push_back(windows);
    }
    const float roofTop = static_cast<float>(vc.storeys) * vc.storeyHeight + vc.roofThickness;
    for (int row = 0; row < kSolarRows; ++row) {
        for (int col = 0; col < kSolarColumns; ++col) {
            const float x = (w - 5.0f) * (static_cast<float>(col) / (kSolarColumns - 1) - 0.5f);
            s.visitorCenter.solarPanels.push_back({{x, roofTop, -2.6f + 3.4f * static_cast<float>(row)}, 0.0f, 1.0f});
        }
    }
    s.visitorPath = {left(5.0f), -kPromenadeHalfWidth, street(33.2f), street(30.0f)};
    s.entranceApron = {vc.position.x - 4.0f, vc.position.x + 4.0f, vc.position.z + 0.5f * d, s.visitorPath.z0};
    s.binPad = {left(4.5f), left(10.5f), vc.position.z + 0.5f * d, s.visitorPath.z0};

    // ---- garden of compost and raised beds --------------------------------
    GardenSpec& garden = s.garden;
    garden.gravel = {left(5.0f), -9.0f, street(23.0f), street(7.0f)};
    for (int i = 0; i < 3; ++i) garden.compostBays.push_back({{left(6.0f), 0.0f, street(20.0f) + 2.8f * i}, 90.0f});
    for (const float z : {street(19.0f), street(14.0f)})
        for (const float x : {-25.0f, -20.0f, -15.0f}) garden.flowerBeds.push_back({{x, 0.0f, z}, 0.0f});
    garden.infoBoard = {{-10.5f, 0.0f, street(9.0f)}, -50.0f};

    s.landmark = {s.plazaCenter.x, 0.0f, s.plazaCenter.y};

    // ---- reused objects ---------------------------------------------------
    // Wheelie bins: one row along the promenade, one at the visitor centre.
    const Stream promenadeBins[] = {Stream::Paper, Stream::Plastic, Stream::Glass, Stream::Metal, Stream::Organic};
    for (int i = 0; i < 5; ++i) {
        const glm::vec3 p{-kPromenadeHalfWidth + 0.45f, 0.0f, street(13.0f) + kBinSpacing * i};
        s.bins.push_back({{p, 90.0f}, promenadeBins[i], i == 1 ? 100.0f : 0.0f});
    }
    const Stream entranceBins[] = {Stream::Paper, Stream::Cardboard, Stream::Plastic, Stream::Glass, Stream::General};
    for (int i = 0; i < 5; ++i) {
        const glm::vec3 p{s.binPad.x0 + 0.6f + kBinSpacing * i, 0.0f, s.binPad.center().z};
        s.bins.push_back({{p, 0.0f}, entranceBins[i], i == 3 ? 70.0f : 0.0f});
    }

    // Bales: each bay of the shed holds one stream, stacked by a rule.
    const Stream bayStreams[] = {Stream::Paper, Stream::Cardboard, Stream::Plastic, Stream::Metal, Stream::Paper};
    const Rect& shed = s.baleShed.footprint;
    const float bayWidth = shed.width() / static_cast<float>(s.baleShed.bays);
    for (int bay = 0; bay < s.baleShed.bays; ++bay) {
        const float cx = shed.x0 + bayWidth * (static_cast<float>(bay) + 0.5f);
        for (int row = 0; row < kBaleRows; ++row) {
            for (int col = 0; col < 2; ++col) {
                const int layers = 3 - (bay + row + col) % 2;  // uneven stacks
                for (int layer = 0; layer < layers; ++layer) {
                    const int n = static_cast<int>(s.bales.size());
                    Placement p;
                    p.position = {cx + (static_cast<float>(col) - 0.5f) * (fixtures::kBaleWidth + kBaleGap),
                                  fixtures::kBaleHeight * static_cast<float>(layer),
                                  shed.z0 + 1.3f + (fixtures::kBaleLength + 0.2f) * static_cast<float>(row)};
                    p.yaw = 1.5f * static_cast<float>((n * 7) % 5 - 2);  // never perfectly square
                    s.bales.push_back({p, bayStreams[bay % 5]});
                }
            }
        }
    }
    // Bales waiting outside for the trucks, turned across the yard:
    // each stack is 2 x 2 bales, two high.
    const Stream yardStreams[] = {Stream::Plastic, Stream::Metal, Stream::Cardboard, Stream::Plastic};
    for (int stack = 0; stack < 4; ++stack) {
        for (int i = 0; i < 8; ++i) {
            const float along = static_cast<float>(i % 2) - 0.5f;        // along x (the bale's length)
            const float across = static_cast<float>((i / 2) % 2) - 0.5f;  // along z
            Placement p;
            p.position = {left(5.5f) + 5.5f * static_cast<float>(stack) + along * (fixtures::kBaleLength + kBaleGap),
                          fixtures::kBaleHeight * static_cast<float>(i / 4),
                          back(25.0f) + across * (fixtures::kBaleWidth + kBaleGap)};
            p.yaw = 90.0f + 1.5f * static_cast<float>((i * 3) % 4 - 1);
            s.bales.push_back({p, yardStreams[stack]});
        }
    }

    // Skips below the deck edge, one per stream.
    const Stream skipStreams[] = {Stream::Cardboard, Stream::Glass, Stream::Metal, Stream::General, Stream::Organic};
    for (int i = 0; i < 5; ++i) {
        const glm::vec3 p{drop.deck.x0 - 0.5f * fixtures::kSkipLength - 0.3f, 0.0f,
                          drop.deck.z0 + 2.5f + kSkipSpacing * static_cast<float>(i)};
        s.skips.push_back({{p, 0.0f}, skipStreams[i]});
    }

    // Trucks: one on the weighbridge, one backing up to the first hall door.
    s.trucks.push_back({{gate.weighbridge.center(0.2f), 180.0f}, palette::kRecycleGreen});
    const float doorX = hall.footprint.center().x + hall.truckDoorX[0];
    s.trucks.push_back({{{doorX, 0.0f, hall.footprint.z1 + 1.0f + fixtures::kTruckRearOverhang}, 0.0f},
                        streamColor(Stream::Paper)});

    // Trees: x, z, scale and turn of each one.
    s.trees = {
        {{left(4.0f), 0.0f, back(47.0f)}, 0.0f, 1.0f},     {{left(4.0f), 0.0f, street(26.0f)}, 80.0f, 0.95f},
        {{left(4.0f), 0.0f, street(4.5f)}, 20.0f, 1.0f},   {{left(20.0f), 0.0f, street(4.5f)}, 60.0f, 0.9f},
        {{-8.5f, 0.0f, street(38.0f)}, 10.0f, 1.0f},       {{-8.5f, 0.0f, back(48.0f)}, 70.0f, 1.1f},
        {{6.5f, 0.0f, street(12.0f)}, 30.0f, 1.0f},        {{6.5f, 0.0f, street(35.0f)}, 50.0f, 0.9f},
        {{6.5f, 0.0f, back(49.0f)}, 15.0f, 1.05f},         {{right(15.0f), 0.0f, street(4.5f)}, 45.0f, 1.0f},
        {{right(6.0f), 0.0f, street(4.5f)}, 5.0f, 0.95f},  {{right(14.5f), 0.0f, street(24.5f)}, 25.0f, 0.85f},
    };

    // Lamps: street lamps along the roads, park lamps around the plaza.
    for (const float x : {left(8.0f), left(20.0f), -8.0f, 5.5f})
        s.streetLamps.push_back({{x, 0.0f, s.serviceRoad.z1 + 0.7f}, 180.0f});
    for (const float z : {0.0f, street(24.0f)}) s.streetLamps.push_back({{kLaneX0 - 0.7f, 0.0f, z}, 90.0f});
    s.streetLamps.push_back({{right(2.0f), 0.0f, street(15.0f)}, -90.0f});
    for (int i = 0; i < 4; ++i) {
        const float a = (45.0f + 90.0f * static_cast<float>(i)) * kPi / 180.0f;
        s.parkLamps.push_back({{s.plazaCenter.x + 8.6f * std::cos(a), 0.0f, s.plazaCenter.y + 8.6f * std::sin(a)}, 0.0f});
    }
    for (const float x : {-3.3f, 3.3f}) s.parkLamps.push_back({{x, 0.0f, street(42.0f)}, 0.0f});

    // Benches on a circle round the landmark, each facing the centre.
    for (const float degrees : {25.0f, -25.0f, 155.0f, 205.0f}) {
        const float a = degrees * kPi / 180.0f;
        const glm::vec2 offset{std::cos(a), std::sin(a)};
        const float yaw = std::atan2(-offset.x, -offset.y) * 180.0f / kPi;  // turns +z towards the centre
        s.benches.push_back({{s.plazaCenter.x + 5.6f * offset.x, 0.0f, s.plazaCenter.y + 5.6f * offset.y}, yaw});
    }
    s.benches.push_back({{-20.0f, 0.0f, street(7.8f)}, 180.0f});
    s.benches.push_back({{-28.0f, 0.0f, street(7.8f)}, 180.0f});

    // Bollards guard the booth on the truck lane.
    for (int i = 0; i < 4; ++i) s.bollards.push_back({{kLaneX1 + 0.6f, 0.0f, gate.booth.z0 + 1.3f * i}, 0.0f});

    return s;
}

}  // namespace team29
