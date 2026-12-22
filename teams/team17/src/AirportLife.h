#pragma once
// Phase 2: the airport's daily life, scheduled once in init() and then only read.
//
// Flights. Each stand turns its aircraft every kCycle = 300 s (stand r is
// offset by 100 r + 20 s). In one turn: the main door and the hold door open,
// the passengers who flew in stand up front rows first and walk out, their
// bags come out of the hold down the belt loader onto cart A of the stand's
// baggage train, the train pulls forward so cart B (loaded at the make-up
// point with this flight's checked bags) stands at the loader, those bags go
// up into the hold, the hold door shuts, the train leaves, the departing
// passengers board (rear rows first) and sit, and the main door shuts. They
// stay seated until the next turn, when they are the arriving passengers.
// The number of passengers per flight follows a slow wave, so the halls
// fill up and empty out instead of repeating one loop.
//
// Baggage train lap: stand -> reclaim dock (cart A's bags are lifted onto
// the feed belt to the carousel) -> make-up point at the end of the outbound
// belt (the bags the departing passengers handed in at check-in slide onto
// cart B) -> back to the stand. Every bag is always somewhere: with its owner,
// on a belt, on a cart, in the hold or on the carousel.
//
// Passengers. Departing: arrive on foot, by car or taxi (drop-off), or
// park in the garage; entry screening, the check-in queue (bag drop), the
// stair, security and passport; then free time (duty free shopping, the
// level-2 food court, a bench), a seat near the gate, the boarding call.
// Arriving: passport, reclaim (wait at the carousel until the own bag comes
// by, lift it off), the hall, then a taxi from the rank, a pick-up car, the
// own car in the garage, a friend who waits in the hall, or on foot.
// CIP guests use the CIP building: reception, sofas, sometimes a suite.
//
// Everything is a function of the clock t (seconds since start or F8), built
// for kHorizon seconds of schedule (it starts kWarm seconds "before" t = 0,
// so the airport is already busy when it appears).
#include "FoodCourt.h"
#include "Traffic.h"
#include "TerminalInterior.h"
#include <map>
#include <optional>
#include <random>

namespace team17 {

class AirportLife {
public:
    static constexpr float kCycle = 300.0f, kHorizon = 3 * 3600.0f, kFirst = -2100.0f;
    static constexpr int kSeats = 8;
    static constexpr float kFile = 1.3f;   // pace of everyone walking in single file (deplaning, boarding)

    void build() {
        rng_.seed(17);
        people_.clear(); bags_.clear();
        buildStaff();
        buildFlights();
        buildTrains();
        buildArrivals();
        planLandside();
        runTraffic();
        buildDepartures();
        buildDiners();
        finishPeople();
    }

    // Everything visible at time t (s since start); fmod keeps 3 h of schedule.
    void update(double clock) {
        const float t = static_cast<float>(std::fmod(clock, double(kHorizon)));
        now_ = t;
        drawnPeople_.clear(); drawnBags_.clear(); drawnCars_.clear();
        const auto first = std::lower_bound(starts_.begin(), starts_.end(), t - maxSpan_);
        for (size_t i = static_cast<size_t>(first - starts_.begin()); i < people_.size() && starts_[i] <= t; ++i) {
            Pose q; Place pl;
            if (!people_[i].plan.at(t, q, pl) || q.kind == Pose::kHidden) continue;
            drawnPeople_.push_back({q, placeOf(q.p)});
        }
        for (const auto& b : bags_) {
            if (t < b.segs.front().t0 || t >= b.segs.back().t1) continue;
            BagPose bp;
            if (bagAt(b, t, bp)) drawnBags_.push_back(bp);
        }
        for (const auto& trip : traffic_.trips)
            if (t >= trip.t0 && t <= trip.end()) drawnCars_.push_back(trip.pose(t));
        for (const auto& p : parked_)
            if (t >= p.from && t < p.to) {
                CarPose c; c.p = {roads::kStallX, roads::kDeck, roads::kStalls[p.stall]}; c.heading = -90; c.style = p.style;
                drawnCars_.push_back(c);
            }
        for (int r = 0; r < 3; ++r) {
            doorAngle_[r] = doorAt(doors_[r], t, 3.0f) * 172.0f;
            holdAngle_[r] = doorAt(holds_[r], t, 3.0f) * 100.0f;
            train_[r].sigma = train_[r].track.sAt(t);
        }
    }
    static constexpr int kPeopleBudget = 7000;   // triangle corners a frame may spend on people
    float doorAngle(int r) const { return doorAngle_[r]; }
    float holdAngle(int r) const { return holdAngle_[r]; }

    // shown(place) says whether that place is drawn this frame. Level of detail
    // by distance, within a fixed budget of triangle corners for people.
    // hidden(p, r) says whether a building hides everything within r of p.
    // seat(r) moves the drawing frame from stand r to where its aircraft is now.
    template <class Shown, class Hidden, class Seat> void draw(Shown shown, Hidden hidden, Seat seat, glm::vec3 eye, bool apron, int detailedCars, int budget) const {
        // Outdoors only: the apron as seen from the city, the city side as seen from the apron.
        auto behind = [&](Place place, glm::vec3 p, float r) {
            return ((place == kLandside && eye.z < 34) || ((place == kApron || place == kConcourse) && eye.z > 14)) && hidden(p, r);
        };
        struct Item { float d; int i; };
        std::vector<Item> order;
        for (int i = 0; i < int(drawnPeople_.size()); ++i)
            if (shown(drawnPeople_[i].place) && !behind(drawnPeople_[i].place, drawnPeople_[i].q.p, .5f)) order.push_back({glm::length(drawnPeople_[i].q.p - eye), i});
        std::sort(order.begin(), order.end(), [](const Item& a, const Item& b) { return a.d < b.d; });
        for (const auto& it : order) {
            int lod = Walker::lodFor(it.d);
            while (lod < 2 && budget - kCost[lod] < kCost[2] * 40) ++lod;
            budget -= kCost[lod];
            const Drawn& who = drawnPeople_[it.i];
            if (who.place >= kCabin0 && who.place <= kCabin2) { MatrixScope m; seat(who.place - kCabin0); Walker::draw(who.q, lod); }
            else Walker::draw(who.q, lod);
        }
        for (const auto& b : drawnBags_)
            if (shown(b.place) && !behind(b.place, b.p, .5f)) {
                MatrixScope m; glTranslatef(b.p.x, b.p.y, b.p.z); glRotatef(b.heading, 0, 1, 0);
                Walker::suitcase(b.look, true, glm::length(b.p - eye) < 25);
            }
        if (shown(kLandside)) {
            // Doors, hubs and glass only on the few nearest cars (about 800 corners each, 162 without).
            order.clear();
            for (int i = 0; i < int(drawnCars_.size()); ++i) if (!behind(kLandside, drawnCars_[i].p, 2.3f)) order.push_back({glm::length(drawnCars_[i].p - eye), i});
            std::sort(order.begin(), order.end(), [](const Item& a, const Item& b) { return a.d < b.d; });
            for (int k = 0; k < int(order.size()); ++k) Vehicles::car(drawnCars_[order[k].i], k < detailedCars && order[k].d < 40 ? 0 : 1);
        }
        if (apron) for (int r = 0; r < 3; ++r) drawTrain(r, eye, hidden);
    }


private:
    // ------------------------------------------------------------------ data
    struct Person { Plan plan; };
    struct BagSeg {
        enum Kind : uint8_t { kHide, kLine, kHop, kCart, kCarousel } kind = kHide;
        float t0 = 0, t1 = 0;
        glm::vec3 a{0}, b{0};
        float heading = 0, s0 = 0;
        int8_t train = 0, cart = 0, slot = 0, carousel = 0;
    };
    struct Bag { std::vector<BagSeg> segs; int look = 0; };
    struct BagPose { glm::vec3 p; float heading; int look; Place place; };
    struct Drawn { Pose q; Place place; };
    struct Booking {
        std::vector<std::pair<float, float>> busy;
        bool free(float a, float b) const { for (auto& q : busy) if (a < q.second && q.first < b) return false; return true; }
        void book(float a, float b) { busy.push_back({a, b}); }
    };
    struct Train { Path path; Track track; float sigma = 0, sP1 = 0, sDock = 0, sMake = 0; int driver = 0; };
    struct Flight {
        int stand = 0, cycle = 0; float S = 0;
        std::vector<int> dep, arr;            // passenger ids: boarding order / deplaning order
        std::vector<int> depBags, arrBags;    // bag ids: make-up order (cart B slot) / unloading order (cart A slot)
        float dockArrive = 0, makeArrive = 0, makeLeave = 0, close = 0;
    };
    enum Mode { kWalk, kDrop, kTaxi, kGarage, kCip, kRank, kPickup, kMet, kCipCar };
    struct Pax {
        int stand = 0, cycle = 0, seat = 0, look = 0, bag = -1, mode = kWalk, out = kWalk, stallIn = -1, stallOut = -1, slot = -1;
        bool cip = false, preSeated = false;
        float pace = 1.3f, scan = 0, up = 0;          // gate scan time, stand-up time on arrival
        float door = 0, queue = 0, exitDoor = 0, ready = 0;
        Plan dep, arr;
        glm::vec3 cont{0}; float contT = 0;           // where the arrival part waits for a vehicle
        int tripIn = -1, tripOut = -1;               // car / taxi to the airport, and away from it
        float inT = 0;                                // when that car reaches its stop
    };

    std::mt19937 rng_;
    std::vector<Person> people_;
    std::vector<float> starts_;
    float maxSpan_ = 0, now_ = 0;
    std::vector<Bag> bags_;
    std::vector<Pax> pax_;
    std::vector<Flight> flights_;
    std::array<Train, 3> train_;
    std::array<std::vector<glm::vec2>, 3> doors_, holds_;   // (open, close) per turn
    TrafficSim traffic_;
    std::vector<ParkedCar> parked_;
    std::vector<Drawn> drawnPeople_;
    std::vector<BagPose> drawnBags_;
    std::vector<CarPose> drawnCars_;
    std::array<float, 3> doorAngle_{}, holdAngle_{};
    // Bookable places.
    std::vector<Booking> foodSeats_, benchUse_, shelfUse_, spotUse_[2], suites_;
    Booking checkout_, foodOrder_[5], foodPick_[5], cipSofa_[8], reception_, garage_;
    std::array<Booking, 3> stalls_;
    static constexpr int kCost[3] = {228, 132, 60};

    float uni(float a, float b) { return std::uniform_real_distribution<float>(a, b)(rng_); }
    int pick(int n) { return std::uniform_int_distribution<int>(0, n - 1)(rng_); }
    bool chance(float p) { return uni(0, 1) < p; }

    // ------------------------------------------------------------- geometry
    static float cx(int r) { return -21.9f + 25.0f * r; }
    static float standStart(int r, int k) { return kCycle * k + 100.0f * r + 20.0f; }
    static float zRow(int seat) { const float z[] = {-2.5f, -.5f, 1.5f, 3.5f}; return z[seat / 2]; }
    static float side(int seat) { return seat % 2 ? .8f : -.8f; }
    static glm::vec3 seatHip(int r, int seat) { return {cx(r) + side(seat), 2.85f - .16f, -5.5f + zRow(seat) - .1f}; }
    static glm::vec3 seatStand(int r, int seat) { return {cx(r) + side(seat), 2.25f, -5.5f + zRow(seat) + .55f}; }
    static glm::vec3 aisle(int r, int seat) { return {cx(r), 2.25f, -5.5f + zRow(seat) + .55f}; }
    static glm::vec3 cabinDoor(int r) { return Airliner::door(r); }
    static glm::vec3 loaderLow(int r) { return {cx(r) + 6.4f, .97f, -2.0f}; }
    static glm::vec3 loaderHigh(int r) { return {cx(r) + 1.55f, 1.92f, -2.0f}; }
    static glm::vec3 holdInside(int r) { return {cx(r) + .55f, 1.92f, -2.0f}; }
    static float feedX(int r) { return TerminalInterior::counterX(r) + 2.6f; }
    static int carouselOf(int r) { return r % 2; }
    static float carouselX(int c) { return TerminalInterior::reclaimCenters()[c]; }
    static constexpr float kBelt = .9f, kBeltTop = 1.06f, kCarouselSpeed = .45f, kCarR = 1.925f, kCarHalf = 1.6f;
    static float carouselLength() { return 4 * kCarHalf + 2 * kPi * kCarR; }
    static float carouselEntry() { return 4 * kCarHalf + kPi * kCarR + .5f * kPi * kCarR; }
    static glm::vec3 carouselPoint(int c, float s, float& heading) {
        s = std::fmod(s, carouselLength()); if (s < 0) s += carouselLength();
        const float straight = 2 * kCarHalf, arc = kPi * kCarR;
        glm::vec3 p;
        if (s < straight) { p = {kCarR, 0, -kCarHalf + s}; heading = 0; }
        else if ((s -= straight) < arc) { const float a = s / kCarR; p = {kCarR * std::cos(a), 0, kCarHalf + kCarR * std::sin(a)}; heading = -a * 180 / kPi; }
        else if ((s -= arc) < straight) { p = {-kCarR, 0, kCarHalf - s}; heading = 180; }
        else { const float a = (s - straight) / kCarR; p = {-kCarR * std::cos(a), 0, -kCarHalf - kCarR * std::sin(a)}; heading = 180 - a * 180 / kPi; }
        return {carouselX(c) + p.x, .95f, 23.0f + p.z};
    }
    // Pickup spots beside the carousel straights: (spot position, carousel s there, facing).
    struct Spot { glm::vec3 p; float s; float facing; };
    static Spot spot(int c, int k) {
        const float z = 21.7f + .95f * (k % 4), x = carouselX(c);
        if (k < 4) return {{x + 2.75f, .3f, z}, z - (23.0f - kCarHalf), -90};
        return {{x - 2.75f, .3f, z}, 2 * kCarHalf + kPi * kCarR + (23.0f + kCarHalf - z), 90};
    }

    // Which place a point belongs to, for visibility.
    static Place placeOf(glm::vec3 p) {
        if (p.x > 38 && p.x < 70 && p.z > 18 && p.z < 34.2f) return cipPlace(std::clamp(int((p.y + .2f) / 4), 0, 5));
        const bool hall = p.x > -40.3f && p.x < 35.3f && p.z > 14 && p.z < 34.1f;
        if (hall) {
            if (p.y < .6f) return kFloor0;
            if (p.y < 4.1f) return kStair01;
            if (p.y < 4.6f) return kFloor1;
            if (p.y < 8.1f) return kStair12;
            return kFloor2;
        }
        for (int r = 0; r < 3; ++r)
            if (std::abs(p.x - cx(r)) < 1.42f && p.z > -10 && p.z < 3.2f && p.y > 1.2f && p.y < 3) return cabinPlace(r);
        if (p.z < 14 && p.y > 1.5f) return kConcourse;
        if (p.z < 14 && p.x > -60) return kApron;
        return kLandside;
    }

    // -------------------------------------------------------------- staff
    void addPerson(Plan&& plan) { people_.push_back({std::move(plan)}); }
    void buildStaff() {
        const float a = kFirst - 100, b = kHorizon + 2000;
        // Cooks at the five food stalls: they serve (arms) now and then.
        for (int k = 0; k < 5; ++k) {
            Plan p; p.look = 300 + k;
            PlanBuilder s(p, a, FoodCourt::cookSpot(k), kFloor2);
            while (s.t < b) { s.hold(uni(6, 14), Pose::kStand, 0); s.hold(uni(2, 4), Pose::kBrowse, 0, 2); }
            addPerson(std::move(p));
        }
        // One agent behind every staffed desk, in the blue airport uniform
        // (shirt 1, dark trousers), facing the customer side of the counter.
        int m = 0;
        for (const auto& post : TerminalInterior::staffPosts()) {
            Plan p; p.look = 1 + 32 * (m++ % 31);
            PlanBuilder s(p, a, post.p, placeOf(post.p));
            while (s.t < b) { s.hold(uni(8, 18), Pose::kStand, post.heading); s.hold(uni(2, 4), Pose::kBrowse, post.heading, 2); }
            addPerson(std::move(p));
        }
    }

    // ------------------------------------------------------------ flights
    int load(int r, float S) {
        const float wave = .5f + .5f * std::sin(motion::kTwoPi * S / 1750.0f + 1.7f * r);
        return std::clamp(int(std::lround(2.5f + 5.5f * wave + uni(-1.2f, 1.2f))), 2, kSeats);
    }
    void buildFlights() {
        for (int r = 0; r < 3; ++r) {
            std::vector<int> seated;   // passengers on board from the previous turn
            for (int k = 0;; ++k) {
                const int cyc = int(std::floor((kFirst - 20 - 100.0f * r) / kCycle)) + k;
                const float S = standStart(r, cyc);
                if (S > kHorizon + 900) break;
                Flight f; f.stand = r; f.cycle = cyc; f.S = S;
                if (k == 0) {  // aircraft already loaded when the schedule begins
                    const int n = load(r, S - kCycle);
                    std::vector<int> seats{0, 1, 2, 3, 4, 5, 6, 7}; std::shuffle(seats.begin(), seats.end(), rng_);
                    for (int i = 0; i < n; ++i) { Pax p; p.stand = r; p.cycle = cyc - 1; p.seat = seats[i]; p.preSeated = true; newPax(p); seated.push_back(int(pax_.size()) - 1); }
                }
                // Deplane front rows first.
                f.arr = seated;
                std::sort(f.arr.begin(), f.arr.end(), [&](int a, int b) { return zRow(pax_[a].seat) > zRow(pax_[b].seat); });
                for (size_t j = 0; j < f.arr.size(); ++j) pax_[f.arr[j]].up = S + 3 + 4.5f * j;
                for (int id : f.arr) if (pax_[id].bag >= 0) f.arrBags.push_back(pax_[id].bag);
                // New departing passengers board rear rows first.
                const int n = load(r, S);
                std::vector<int> seats{0, 1, 2, 3, 4, 5, 6, 7}; std::shuffle(seats.begin(), seats.end(), rng_);
                seated.clear();
                int cips = 0;
                for (int i = 0; i < n; ++i) {
                    Pax p; p.stand = r; p.cycle = cyc; p.seat = seats[i];
                    p.cip = cips < 2 && chance(.13f); cips += p.cip;
                    newPax(p);
                    const int id = int(pax_.size()) - 1;
                    seated.push_back(id);
                    f.dep.push_back(id);
                }
                std::sort(f.dep.begin(), f.dep.end(), [&](int a, int b) { return zRow(pax_[a].seat) < zRow(pax_[b].seat); });
                for (size_t b = 0; b < f.dep.size(); ++b) pax_[f.dep[b]].scan = S + 60 + 4.5f * b;
                // Checked bags (none for the very first turn: no make-up lap brought them).
                for (int id : f.dep) {
                    Pax& p = pax_[id];
                    if (p.cip || k == 0 || !chance(.85f)) continue;
                    Bag bag; bag.look = p.look; bags_.push_back(bag);
                    p.bag = int(bags_.size()) - 1;
                    f.depBags.push_back(p.bag);
                }
                flights_.push_back(f);
            }
        }
    }
    void newPax(Pax& p) {
        p.look = int(pax_.size()) * 7 + 3;
        p.pace = uni(1.15f, 1.45f);
        pax_.push_back(p);
    }
    Flight* flight(int r, int cyc) {
        for (auto& f : flights_) if (f.stand == r && f.cycle == cyc) return &f;
        return nullptr;
    }

    // ------------------------------------------------------------- trains
    static constexpr float kLaneN = 4.9f, kLaneS = 7.9f;
    static Path trainPath(int r) {
        const float x = cx(r), xs = x + 8, xr = x + 12, N = kLaneN, S = kLaneS, y = .07f;
        Path p; p.start({-50, y, N});
        p.to(glm::vec2(xs - 1.5f, N)); p.arc({xs - 1.5f, N - 1.5f}, 1.5f, 90, 0);
        p.to(glm::vec2(xs, -9.5f)); p.arc({x + 10, -9.5f}, 2.0f, 180, 360);
        if (r < 2) { p.to(glm::vec2(xr, N - 1.5f)); p.arc({xr + 1.5f, N - 1.5f}, 1.5f, 180, 90); p.to(glm::vec2(38.6f, N)); p.arc({38.6f, N + 1.5f}, 1.5f, -90, 90); }
        else { p.to(glm::vec2(xr, N + 1.5f)); p.arc({38.6f, N + 1.5f}, 1.5f, 0, 90); }
        p.to(glm::vec2(-50, S)); p.arc({-50, N + 1.5f}, 1.5f, 90, 270);
        p.finish();
        return p;
    }
    // Pose of unit u (0 tug, 1 cart A, 2 cart B) of train r.
    void unitPose(int r, int u, float sigma, glm::vec3& pos, float& heading) const {
        const Train& tr = train_[r];
        float s = std::fmod(sigma - 3.0f * u, tr.path.length());
        if (s < 0) s += tr.path.length();
        pos = tr.path.at(s); heading = tr.path.heading(s);
    }
    glm::vec3 slotWorld(int r, int cart, int slot, float t) const {
        glm::vec3 pos; float h;
        unitPose(r, cart + 1, train_[r].track.sAt(t), pos, h);
        const glm::vec3 l = Vehicles::cartSlot(slot);
        const float a = h * kPi / 180;
        return pos + glm::vec3(l.x * std::cos(a) + l.z * std::sin(a), l.y, -l.x * std::sin(a) + l.z * std::cos(a));
    }
    void buildTrains() {
        for (int r = 0; r < 3; ++r) {
            Train& tr = train_[r];
            tr.path = trainPath(r);
            tr.driver = 500 + r;
            const float L = tr.path.length(), xs = cx(r) + 8;
            tr.sP1 = tr.path.project({xs, -5.0f});
            const float xf = carouselX(carouselOf(r));
            tr.sDock = tr.path.project({xf - 3.0f, kLaneS});
            tr.sMake = tr.path.project({-48.3f, kLaneS});
            bool firstLap = true;
            float base = 0;
            for (auto& f : flights_) {
                if (f.stand != r) continue;
                if (firstLap) { tr.track.begin(f.S - 60, tr.sP1); firstLap = false; }
                tr.track.wait(f.S + 31).drive(base + tr.sP1 + 3, 1.5f, 1.0f, 1.0f);
                tr.track.wait(f.S + 65).drive(base + tr.sDock, 3.5f, 2.5f, 2.5f);
                f.dockArrive = tr.track.end();
                tr.track.wait(f.dockArrive + 2 + 2.5f * f.arrBags.size() + 1.5f).drive(base + tr.sMake, 3.0f, 2.0f, 2.0f);
                f.makeArrive = tr.track.end();
                const Flight* next = flight(r, f.cycle + 1);
                const size_t nNext = next ? next->depBags.size() : 0;
                f.makeLeave = f.makeArrive + (nNext ? 6 + 7.5f * (nNext - 1) + 3 : 3);
                tr.track.wait(f.makeLeave).drive(base + L + tr.sP1, 3.5f, 2.5f, 2.5f);
                base += L;
            }
        }
        // Door timelines and the bags that move at the stand.
        for (auto& f : flights_) {
            const int r = f.stand;
            holds_[r].push_back({f.S, f.S + 61});
            // Arrival bags: hold -> loader -> cart A.
            for (size_t i = 0; i < f.arrBags.size(); ++i) {
                Bag& b = bags_[f.arrBags[i]];
                const float t = f.S + 4 + 2.5f * i;
                hide(b, t);
                line(b, holdInside(r), loaderHigh(r), t, .5f, 90);
                line(b, loaderHigh(r), loaderLow(r), b.segs.back().t1, glm::length(loaderLow(r) - loaderHigh(r)) / .8f, 90);
                const float t2 = b.segs.back().t1;
                hop(b, loaderLow(r), slotWorld(r, 0, int(i), t2 + .9f), t2, .9f);
                cartSeg(b, r, 0, int(i), b.segs.back().t1);
            }
            // Departure bags (brought by this lap's predecessor): cart B -> loader -> hold.
            for (size_t m = 0; m < f.depBags.size(); ++m) {
                Bag& b = bags_[f.depBags[m]];
                const float t = f.S + 35 + 2.5f * m;
                closeCart(b, t);
                hop(b, slotWorld(r, 1, int(m), t), loaderLow(r), t, .9f);
                line(b, loaderLow(r), loaderHigh(r), b.segs.back().t1, glm::length(loaderLow(r) - loaderHigh(r)) / .8f, -90);
                line(b, loaderHigh(r), holdInside(r), b.segs.back().t1, .5f, -90);
                hide(b, b.segs.back().t1);   // in the hold until the next turn
            }
        }
    }

    // ---------------------------------------------------------- bag pieces
    static void push(Bag& b, BagSeg s) { if (!b.segs.empty() && b.segs.back().t1 < s.t0 && b.segs.back().kind != BagSeg::kHide) b.segs.back().t1 = s.t0; b.segs.push_back(s); }
    void hide(Bag& b, float t) { BagSeg s; s.kind = BagSeg::kHide; s.t0 = t; s.t1 = t; push(b, s); }
    void line(Bag& b, glm::vec3 a, glm::vec3 c, float t, float d, float heading) { BagSeg s; s.kind = BagSeg::kLine; s.a = a; s.b = c; s.t0 = t; s.t1 = t + d; s.heading = heading; push(b, s); }
    void hop(Bag& b, glm::vec3 a, glm::vec3 c, float t, float d) { BagSeg s; s.kind = BagSeg::kHop; s.a = a; s.b = c; s.t0 = t; s.t1 = t + d; push(b, s); }
    void cartSeg(Bag& b, int r, int cart, int slot, float t) { BagSeg s; s.kind = BagSeg::kCart; s.train = int8_t(r); s.cart = int8_t(cart); s.slot = int8_t(slot); s.t0 = t; s.t1 = t + 1e6f; push(b, s); }
    void closeCart(Bag& b, float t) { if (!b.segs.empty() && b.segs.back().kind == BagSeg::kCart) b.segs.back().t1 = t; }
    // Hidden segments stretch to the next piece (with the owner / in the hold).
    void sealHidden(Bag& b) {
        for (size_t i = 0; i + 1 < b.segs.size(); ++i) if (b.segs[i].kind == BagSeg::kHide) b.segs[i].t1 = b.segs[i + 1].t0;
        if (!b.segs.empty() && b.segs.back().kind == BagSeg::kHide) b.segs.back().t1 = b.segs.back().t0;
    }
    bool bagAt(const Bag& b, float t, BagPose& out) const {
        auto it = std::upper_bound(b.segs.begin(), b.segs.end(), t, [](float v, const BagSeg& s) { return v < s.t1; });
        if (it == b.segs.end() || t < it->t0) return false;
        const BagSeg& s = *it;
        out.look = b.look;
        const float u = s.t1 > s.t0 ? std::clamp((t - s.t0) / (s.t1 - s.t0), 0.0f, 1.0f) : 1.0f;
        switch (s.kind) {
        case BagSeg::kHide: return false;
        case BagSeg::kLine: out.p = s.a + (s.b - s.a) * u; out.heading = s.heading; break;
        case BagSeg::kHop: out.p = s.a + (s.b - s.a) * u + glm::vec3(0, .55f * 4 * u * (1 - u), 0); out.heading = 0; break;
        case BagSeg::kCarousel: out.p = carouselPoint(s.carousel, s.s0 + kCarouselSpeed * (t - s.t0), out.heading); break;
        case BagSeg::kCart: {
            out.p = slotWorld(s.train, s.cart, s.slot, t);
            glm::vec3 pos; unitPose(s.train, s.cart + 1, train_[s.train].track.sAt(t), pos, out.heading);
            break;
        }
        }
        out.place = s.kind == BagSeg::kCart || (s.kind == BagSeg::kHop && out.p.z < 14) ? kApron : placeOf(out.p);
        if (s.kind == BagSeg::kLine && (out.p.z < 14 || out.p.x < -40.2f)) out.place = kApron;
        return true;
    }

    // -------------------------------------------------- arriving passengers
    std::vector<glm::vec3> cabinToL1(int r, int seat, float laneZ) const {
        const float gx = TerminalInterior::gateX(r), bx = cx(r) - 3.1f;
        const glm::vec3 d = cabinDoor(r);
        return {aisle(r, seat), {cx(r), 2.25f, d.z}, d, Airliner::turn(r) + glm::vec3(0, 0, .2f), {bx, 4.3f, 7.0f},
                {bx, 4.3f, laneZ}, {gx, 4.3f, laneZ}, {gx, 4.3f, 13}, {gx, 4.3f, 17.4f}, {gx + .8f, 4.3f, 19.7f}};
    }
    // Free carousel pickup spot from time a; returns -1 if none.
    int freeSpot(int c, float a, float b) {
        std::vector<int> order{0, 1, 2, 3, 4, 5, 6, 7}; std::shuffle(order.begin(), order.end(), rng_);
        for (int k : order) if (spotUse_[c][k].free(a, b)) return k;
        return -1;
    }
    void buildArrivals() {
        for (auto& s : spotUse_) s.assign(8, Booking{});
        // Reclaim: cart A at the dock, bags lifted onto the feed belt, then the carousel.
        std::array<std::vector<std::pair<float, int>>, 2> onCarousel;  // (time entered, bag) for spacing
        for (auto& f : flights_) {
            const int r = f.stand, c = carouselOf(r);
            const float xf = carouselX(c);
            for (size_t i = 0; i < f.arrBags.size(); ++i) {
                Bag& b = bags_[f.arrBags[i]];
                const float t = f.dockArrive + 2 + 2.5f * i;
                closeCart(b, t);
                hop(b, slotWorld(r, 0, int(i), t), {xf, .99f, 10.0f}, t, 1.4f);
                const glm::vec3 feedEnd{xf, .99f, 23.0f - kCarHalf - kCarR};
                line(b, {xf, .99f, 10.0f}, feedEnd, b.segs.back().t1, (feedEnd.z - 10.0f) / kBelt, 0);
                float tin = b.segs.back().t1;
                // Wait at the end of the feed until the carousel has a gap there.
                for (int guard = 0; guard < 200; ++guard) {
                    bool clear = true;
                    for (auto& e : onCarousel[c]) {
                        const float ds = std::fmod(kCarouselSpeed * (tin - e.first) + 1000 * carouselLength(), carouselLength());
                        const Bag& o = bags_[e.second];
                        if (o.segs.back().t1 > tin && (ds < .75f || ds > carouselLength() - .75f)) { clear = false; break; }
                    }
                    if (clear) break;
                    tin += .25f;
                }
                if (tin > b.segs.back().t1) line(b, feedEnd, feedEnd, b.segs.back().t1, tin - b.segs.back().t1, 0);
                BagSeg s; s.kind = BagSeg::kCarousel; s.carousel = int8_t(c); s.s0 = carouselEntry(); s.t0 = tin; s.t1 = tin + 1e6f;
                push(b, s);
                onCarousel[c].push_back({tin, f.arrBags[i]});
            }
        }
        // Passengers: deplane, passport, reclaim, hall.
        for (auto& f : flights_) {
            for (size_t j = 0; j < f.arr.size(); ++j) {
                Pax& p = pax_[f.arr[j]];
                const int r = f.stand;
                Plan& plan = p.arr;
                plan.look = p.look;
                PlanBuilder b(plan, p.up + .8f, seatStand(r, p.seat), kHiddenPlace, false);
                b.go(cabinToL1(r, p.seat, 9.8f), kFile);
                if (p.cip) {
                    b.go({{25.4f, 4.3f, 19.7f}, {25.6f, 4.3f, 31.8f}, {31.5f, 4.3f, 32.4f}, {35.0f, 4.3f, 29.5f}, {41.1f, 4.3f, 29.5f}, {44.6f, 4.3f, 28.0f}}, kFile);
                    cipStairs(b, 1, 0, kFile);
                    b.go({{44.5f, .3f, 29.0f}, {52.5f, .3f, 32.6f}, {54.0f, .3f, 33.6f}, {53.6f, .22f, 35.55f}}, kFile);
                    b.hold(.5f, Pose::kStand, 180);
                    p.out = kCipCar; p.cont = b.p; p.contT = b.t; p.ready = b.t;
                    continue;
                }
                b.go({{25.4f, 4.3f, 19.7f}, {25.6f, 4.3f, 31.8f}, {29.4f, 4.3f, 32.2f}, {29.4f, 4.3f, 29.8f}}, kFile);
                b.hold(3.6f, Pose::kStand, -90);   // passport desk (shorter than the 4.5 s spacing)
                b.go({{29.4f, 4.3f, 16.9f}, {32, 4.3f, 16.9f}, {32, 4.3f, 17.3f}, {32, .3f, 27.3f}, {32, .3f, 28.0f}, {29.2f, .3f, 28.0f}}, kFile);
                if (p.bag >= 0) {
                    const int c = carouselOf(r);
                    Bag& bag = bags_[p.bag];
                    const BagSeg& cs = bag.segs.back();
                    int k = -1; float arrive = 0, picked = 0;
                    for (int attempt = 0; attempt < 6 && k < 0; ++attempt) {
                        k = pick(8);
                        const Spot sp = spot(c, k);
                        arrive = b.t + PlanBuilder::duration(b.p, {{{sp.p.x, .3f, 27.6f}, kHiddenPlace, p.pace}, {sp.p, kHiddenPlace, p.pace}});
                        const float ready = std::max(arrive + 1.0f, cs.t0 + .5f);
                        float ds = std::fmod(sp.s - (cs.s0 + kCarouselSpeed * (ready - cs.t0)), carouselLength());
                        if (ds < 0) ds += carouselLength();
                        picked = ready + ds / kCarouselSpeed;
                        if (!spotUse_[c][k].free(arrive - 1, picked + 2)) k = -1;
                    }
                    if (k < 0) { k = pick(8); }
                    const Spot sp = spot(c, k);
                    spotUse_[c][k].book(arrive - 1, picked + 2);
                    b.go({{sp.p.x, .3f, 27.6f}, sp.p}, p.pace);
                    b.until(picked - .8f, Pose::kStand, sp.facing);
                    b.hold(1.6f, Pose::kLift, sp.facing, 1);
                    bag.segs.back().t1 = picked;        // off the carousel, in the hand
                    hide(bag, picked);
                    b.suitcase = true;
                    b.go({{sp.p.x, .3f, 27.6f}}, p.pace);
                }
                b.go({{20.0f, .3f, 27.9f}, {20.0f, .3f, 28.7f}, {20.5f, .3f, 31.5f}, {24.0f, .3f, 33.0f}, {24.0f, .3f, 34.0f}, {24.0f, .22f, 34.8f}}, p.pace);
                p.exitDoor = b.t;
                arrivalOut(p, b);
            }
        }
    }
    // Arrival hall -> taxi island / pick-up kerb / garage / meeting friend / on foot.
    void arrivalOut(Pax& p, PlanBuilder& b) {
        const float roll = uni(0, 1);
        if (roll < .32f) {
            p.out = kRank;
            b.go({{30.0f, .22f, 35.45f}, {61.2f, .22f, 35.45f}, {62.0f, .22f, 37.9f}, {62.0f, .22f, 44.4f}, {61.6f, .3f, 44.9f}}, p.pace);
            p.cont = b.p; p.contT = b.t; p.ready = b.t;
        } else if (roll < .55f) {
            p.out = kPickup;
            b.go({{15.0f, .22f, 35.6f}, {12.1f, .22f, 35.55f}}, p.pace);
            b.hold(.3f, Pose::kStand, 180);
            p.cont = b.p; p.contT = b.t; p.ready = b.t;
        } else if (roll < .70f) {
            p.out = kGarage;  // the stall is chosen later; continue on the promenade
            b.go({{22.0f, .22f, 35.65f}, {-25.0f, .22f, 35.65f}, {-36.5f, .22f, 35.65f}, {-44.0f, .22f, 36.4f}, {-48.3f, .22f, 38.1f}, {-54.3f, .3f, 38.0f},
                  {-54.3f, 3.5f, 16.0f}, {-54.3f, 3.5f, 15.6f}, {-65.0f, 3.5f, 15.6f}}, p.pace);
            p.cont = b.p; p.contT = b.t; p.ready = b.t;
        } else if (roll < .86f) {
            p.out = kMet;
            meetFriend(p, b);
        } else {
            p.out = kWalk;
            walkOut(b, p.pace, 0);
        }
    }
    void walkOut(PlanBuilder& b, float pace, float offset) {
        b.go({{24.0f + offset, .22f, 37.9f}, {24.0f + offset, .22f, 44.6f}, {23.0f, .22f, 45.2f + offset}, {4.8f + offset, .22f, 45.2f + offset}, {4.8f + offset, .22f, 50.6f}}, pace);
    }
    // A friend walks in from the city, waits outside the arrivals door and leaves with the passenger.
    void meetFriend(Pax& p, PlanBuilder& b) {
        const glm::vec3 meet{25.6f + uni(0, 2.5f), .22f, 36.1f + uni(0, .5f)};
        const float pace = uni(1.15f, 1.4f);
        const std::vector<glm::vec3> in{{3.6f, .22f, 45.2f}, {3.6f, .22f, 44.6f}, {3.6f, .22f, 37.9f}, {4.4f, .22f, 36.4f}, {meet.x - 1.0f, .22f, 36.4f}, meet};
        std::vector<Waypoint> w; for (auto q : in) w.push_back({q, kHiddenPlace, pace});
        const float walkIn = PlanBuilder::duration({3.6f, .22f, 50.6f}, w);
        b.go({{meet.x + .7f, .22f, meet.z}}, p.pace);
        const float meetT = b.t;
        Plan f; f.look = p.look + 11;
        PlanBuilder fb(f, meetT - uni(30, 150) - walkIn, {3.6f, .22f, 50.6f}, kLandside);
        fb.go(in, pace);
        fb.until(meetT, Pose::kStand, 0);
        fb.hold(3.5f, Pose::kStand, 90);
        b.hold(3.5f, Pose::kStand, -90);
        walkOut(b, 1.25f, 0);
        walkOut(fb, 1.25f, .6f);
        addPerson(std::move(f));
    }
    void cipStairs(PlanBuilder& b, int from, int to, float pace) {
        if (to > from) {
            for (int f = from; f < to; ++f) {
                const float y = .3f + 4 * f;
                b.go({{42.6f, y, 26.9f}, {42.6f, y, 26.0f}, {42.6f, y + 2, 20.9f}, {43.95f, y + 2, 20.6f}, {45.3f, y + 2, 21.0f}, {45.3f, y + 4, 26.1f}, {45.3f, y + 4, 26.8f}}, pace);
            }
        } else {
            for (int f = from; f > to; --f) {
                const float y = .3f + 4 * (f - 1);
                b.go({{45.3f, y + 4, 26.8f}, {45.3f, y + 4, 26.1f}, {45.3f, y + 2, 21.0f}, {43.95f, y + 2, 20.6f}, {42.6f, y + 2, 20.9f}, {42.6f, y, 26.0f}, {42.6f, y, 26.9f}}, pace);
            }
        }
    }

    // ------------------------------------------- landside requests (pre-sim)
    struct Departure { int pax; float doorTarget; };
    std::vector<int> walkers_;      // passengers / friends whose plans cross roads
    void planLandside() {
        // Departing passengers: when should they be at the terminal door?
        for (auto& f : flights_) {
            const Flight* prev = flight(f.stand, f.cycle - 1);
            for (size_t m = 0; m < f.depBags.size(); ++m) {
                // Check-in slot m: the bag must land on cart B at make-up arrival + 6 + 7.5 m.
                const float land = prev ? prev->makeArrive + 6 + 7.5f * m : f.S - 200;
                const float slot = land - beltTime(f.stand) - .8f - 2.5f;
                slots_.push_back({f.stand, f.cycle, int(m), slot, -1});
            }
            for (int id : f.dep) {
                Pax& p = pax_[id];
                if (p.cip) { p.mode = kCip; p.door = p.scan - uni(330, 600); continue; }
                const float roll = uni(0, 1);
                p.mode = roll < .3f ? kWalk : roll < .58f ? kDrop : roll < .78f ? kTaxi : roll < .9f ? kGarage : kWalk;
                if (p.bag >= 0) {
                    // Aim at the queue a little before a slot of this flight.
                    const size_t idx = std::find(f.depBags.begin(), f.depBags.end(), p.bag) - f.depBags.begin();
                    const float slot = slotTime(f.stand, f.cycle, int(idx));
                    p.queue = slot - uni(25, 90);
                    p.door = p.queue - toQueue(f.stand, p.pace);
                } else {
                    p.door = p.scan - uni(300, 1300) - toPassport(f.stand, p.pace);
                }
            }
        }
        // Garage: one car movement at a time, at least 150 s apart; three stalls.
        std::array<int, 3> occupied{1, 0, 1};   // 1: a car is parked there
        std::array<float, 3> since{-1e9f, -1e9f, -1e9f};
        std::vector<std::pair<float, int>> events;   // (time, +pax departing / -(pax+1) arriving)
        for (int i = 0; i < int(pax_.size()); ++i) {
            if (pax_[i].mode == kGarage) events.push_back({pax_[i].door - 120, i});
            if (pax_[i].out == kGarage) events.push_back({pax_[i].contT, -(i + 1)});
        }
        std::sort(events.begin(), events.end());
        float last = -1e9f;
        for (auto& e : events) {
            const bool in = e.second >= 0;
            Pax& p = pax_[in ? e.second : -e.second - 1];
            int stall = -1;
            if (e.first - last > 150)
                for (int s = 0; s < 3; ++s) {
                    if (in && !occupied[s]) { stall = s; break; }
                    if (!in && occupied[s] && e.first - since[s] > 200) { stall = s; break; }
                }
            if (stall < 0) {
                if (in) p.mode = kWalk;
                else { p.out = kWalk; }   // continues on foot (see below)
                continue;
            }
            (in ? p.stallIn : p.stallOut) = stall; last = e.first; since[stall] = e.first; occupied[stall] = in;
        }
        // Arrivals whose garage plan failed walk out from where they are.
        for (auto& p : pax_) {
            if (p.preSeated && p.arr.segs.empty()) continue;
            if (p.out == kWalk && p.arr.segs.size() && p.contT > 0 && p.stallOut < 0 && p.cont.x < -60) {
                PlanBuilder b(p.arr, p.contT, p.cont, kLandside, p.bag >= 0);
                b.go({{-54.3f, 3.5f, 15.6f}, {-54.3f, 3.5f, 16.0f}, {-54.3f, .3f, 38.0f}, {-48.3f, .22f, 38.1f}, {-44.0f, .22f, 37.6f}, {-44.0f, .22f, 45.2f}, {-30.0f, .22f, 45.2f}, {-30.0f, .22f, 50.6f}}, 1.3f);
            }
        }
        for (auto& p : pax_) {
            if (p.out == kGarage && p.stallOut >= 0) {
                PlanBuilder b(p.arr, p.contT, p.cont, kLandside, p.bag >= 0);
                const float z = roads::kStalls[p.stallOut];
                b.go({{-65.0f, 3.5f, z + 1.45f}, {-73.4f, 3.5f, z + 1.45f}}, p.pace);
                b.hold(.6f, Pose::kStand, -90);
                p.contT = b.t; p.cont = b.p;
            }
        }
    }
    struct Slot { int stand, cycle, m; float time; int pax; };
    std::vector<Slot> slots_;
    float slotTime(int r, int cyc, int m) const {
        for (const auto& s : slots_) if (s.stand == r && s.cycle == cyc && s.m == m) return s.time;
        return 0;
    }
    // Seconds of belt from the counter's feed belt to the make-up chute end.
    static float beltPath(int r, std::vector<glm::vec3>& v) {
        const float lane = (r - 1) * .3f, fx = feedX(r);
        v = {{fx, kBeltTop, 22.3f}, {fx, kBeltTop, 16.5f + lane}, {-42.3f, kBeltTop, 16.5f + lane}, {-42.3f, kBeltTop, 9.5f}, {-42.3f, .98f, 8.9f}};
        float d = 0; for (size_t i = 1; i < v.size(); ++i) d += glm::length(v[i] - v[i - 1]);
        return d;
    }
    static float beltTime(int r) { std::vector<glm::vec3> v; return beltPath(r, v) / kBelt; }

    // Walking routes inside the terminal (departures).
    static float lane(int r) { return float(r - 1); }
    static std::vector<glm::vec3> doorToScreening(int r) {
        const float l = lane(r);
        return {{-17.2f + l * .8f, .22f, 35.65f}, {-17.6f + l * .7f, .3f, 34.4f}, {-18.0f + l * .7f, .3f, 33.0f}, {-16.6f, .3f, 32.2f + l * .55f}, {-13.6f, .3f, 32.2f + l * .55f}};
    }
    static glm::vec3 queueSpot(int r, int q) { return {TerminalInterior::counterX(r) + .6f, .3f, 23.6f + .95f * q}; }
    static glm::vec3 queueEntry(int r) { return {TerminalInterior::counterX(r) + .6f, .3f, 28.3f}; }
    static std::vector<glm::vec3> toStairAndL1(int r) {
        const float l = lane(r), sx = -34.0f + l * .9f;
        return {{-29.5f, .3f, 26.2f + l * .6f}, {-31.0f, .3f, 31.8f + l * .3f}, {sx, .3f, 31.6f}, {sx, .3f, 30.8f}, {sx, 4.3f, 20.8f}, {sx, 4.3f, 19.9f},
                {-29.0f, 4.3f, 18.0f + l * .5f}, {TerminalInterior::kPassportX, 4.3f, 18.0f + l * .5f}};
    }
    // After the passport booth: through the door into the airside hall.
    static std::vector<glm::vec3> afterPassport(int r) {
        const float l = lane(r);
        return {{-18.5f, 4.3f, 19.4f + l * .5f}, {-17.3f, 4.3f, 20.3f}};
    }
    static constexpr float kPassportStop = 2.5f;
    void upThroughPassport(PlanBuilder& b, int r, float pace) {
        b.go(toStairAndL1(r), pace);
        b.hold(kPassportStop, Pose::kStand, 180);   // facing the officer at the booth
        b.go(afterPassport(r), pace);
    }
    float toQueue(int r, float pace) const {
        std::vector<Waypoint> w; for (auto q : doorToScreening(r)) w.push_back({q, kHiddenPlace, pace});
        w.push_back({queueEntry(r), kHiddenPlace, pace});
        return PlanBuilder::duration(doorToScreening(r).front(), w) + 2;
    }
    float toPassport(int r, float pace) const {
        std::vector<Waypoint> w; for (auto q : doorToScreening(r)) w.push_back({q, kHiddenPlace, pace});
        for (auto q : toStairAndL1(r)) w.push_back({q, kHiddenPlace, std::abs(q.y - w.back().p.y) > .5f ? pace * .55f : pace});
        for (auto q : afterPassport(r)) w.push_back({q, kHiddenPlace, pace});
        return PlanBuilder::duration(doorToScreening(r).front(), w) + kPassportStop;
    }

    // ----------------------------------------------------------- traffic
    static constexpr float kDropDwell = 4.5f;
    void runTraffic() {
        auto& T = traffic_;
        for (auto& p : pax_) if (!p.preSeated && p.mode == kWalk) walkIn(p);
        for (int i = 0; i < int(pax_.size()); ++i) {
            Pax& p = pax_[i];
            if (p.preSeated) continue;
            if (p.mode == kDrop || p.mode == kTaxi || p.mode == kCip) {
                TrafficSim::Request q; q.tag = i; q.taxi = p.mode == kTaxi; q.style = q.taxi ? 4 : pick(4);
                roads::gateIn(q.path);
                TrafficSim::Stop st; st.kind = TrafficSim::StopKind::kTimed; st.dwell = kDropDwell; st.person = i;
                float walk = 0;
                if (p.mode == kCip) { roads::rightIn(q.path); roads::eastLoop(q.path); st.index = roads::cipBay(q.path); roads::outLeft(q.path); walk = 0; }
                else {
                    roads::leftIn(q.path); st.index = roads::westBay(q.path); roads::westLoop(q.path);
                    if (q.taxi) { roads::eastTo(q.path, -1.5f); q.rankOptional = true; } else roads::outRight(q.path);
                    walk = (std::abs(-17.2f - roads::kWestStop) + 1) / p.pace;
                }
                q.stops.push_back(st);
                const float driveEst = p.mode == kCip ? 26.0f : 14.0f;
                q.spawn = p.door - walk - 1.5f - driveEst - (p.mode == kCip ? 0 : 0);
                T.requests.push_back(std::move(q));
            } else if (p.mode == kGarage && p.stallIn >= 0) {
                TrafficSim::Request q; q.tag = i; q.style = pick(4);
                roads::gateIn(q.path); roads::leftIn(q.path); roads::garageIn(q.path, roads::kStalls[p.stallIn]);
                TrafficSim::Stop st; st.kind = TrafficSim::StopKind::kPark; st.index = q.path.pts.size() - 1; st.person = i;
                q.stops.push_back(st);
                q.spawn = p.door - 120 - 40;
                T.requests.push_back(std::move(q));
            }
            // Leaving.
            if (p.out == kPickup || p.out == kCipCar) {
                TrafficSim::Request q; q.tag = -(i + 2); q.style = pick(4);
                roads::gateIn(q.path); roads::rightIn(q.path); roads::eastLoop(q.path);
                TrafficSim::Stop st; st.kind = TrafficSim::StopKind::kPickup; st.ready = p.ready; st.dwell = 3.2f; st.person = i;
                st.index = p.out == kCipCar ? roads::cipBay(q.path) : roads::eastBay(q.path);
                roads::outLeft(q.path);
                q.stops.push_back(st);
                q.spawn = p.ready - 30 + uni(-25, 25);
                T.requests.push_back(std::move(q));
            } else if (p.out == kGarage && p.stallOut >= 0) {
                TrafficSim::Request q; q.tag = -(i + 2); q.style = pick(4);
                const size_t cusp = roads::garageOut(q.path, roads::kStalls[p.stallOut]);
                roads::outRight(q.path);
                q.reverseUntilIndex = float(cusp);
                TrafficSim::Stop st; st.kind = TrafficSim::StopKind::kCusp; st.index = cusp;
                q.stops.push_back(st);
                q.spawn = p.contT + 1.6f;
                T.requests.push_back(std::move(q));
            } else if (p.out == kRank) {
                T.rankQueue.push_back({p.ready, i, 0, -1});
            }
        }
        std::sort(T.rankQueue.begin(), T.rankQueue.end(), [](const auto& a, const auto& b) { return a.ready < b.ready; });
        // Island spots: first free of six, in order of arrival.
        std::array<float, 6> freeAt{}; freeAt.fill(-1e9f);
        for (auto& q : T.rankQueue) { q.spot = 0; q.boardWalk = 0; }
        // Walkers that may cross a road (yielding): all landside plans built so far.
        for (auto& p : pax_) { if (!p.arr.segs.empty()) T.walkers.push_back(&p.arr); if (!p.dep.segs.empty()) T.walkers.push_back(&p.dep); }
        for (auto& person : people_) T.walkers.push_back(&person.plan);
        // Island spot and boarding time are fixed per passenger before the run.
        for (auto& q : T.rankQueue) {
            int k = 0; for (; k < 6; ++k) if (freeAt[k] < q.ready) break;
            q.spot = std::min(k, 5);
            const glm::vec3 sp = islandSpot(q.spot);
            q.boardWalk = glm::length(sp - glm::vec3(59.9f, .3f, 45.75f)) / 1.2f + 2.4f;
            freeAt[q.spot] = 1e9f;   // released once picked (approximation: reuse after 60 s)
            freeAt[q.spot] = q.ready + 60;
        }
        T.run(kFirst - 400, kHorizon + 900);
        // Read back: stop times, door movements, parked cars.
        for (size_t k = 0; k < T.trips.size(); ++k) {
            Trip& trip = T.trips[k];
            const int tag = T.tripTag[k];
            for (const auto& st : T.tripStops[k]) {
                if (st.arrive < -1e8f) continue;
                if (st.kind == TrafficSim::StopKind::kTimed && st.person >= 0) {
                    pax_[st.person].tripIn = int(k);
                    pax_[st.person].inT = st.arrive;
                    pax_[st.person].cont = trip.path.at(st.s);
                    trip.doors.push_back({3, st.arrive + .3f, st.arrive + 3.2f});
                }
                if (st.kind == TrafficSim::StopKind::kPickup && st.person >= 0) {
                    pax_[st.person].tripOut = int(k);
                    const float go = std::max(st.arrive, st.ready);
                    pax_[st.person].ready = go;
                    pax_[st.person].cont = trip.path.at(st.s);
                    trip.doors.push_back({3, go + .6f, st.leave - .9f});
                }
                if (st.kind == TrafficSim::StopKind::kRank && st.person >= 0) {
                    for (auto& q : T.rankQueue) if (q.person == st.person) { q.picked = st.ready; q.taxi = int(k); }
                    trip.doors.push_back({1, st.ready + st.dwell - 2.6f, st.leave - .9f});
                }
                if (st.kind == TrafficSim::StopKind::kPark && st.person >= 0) {
                    Pax& p = pax_[st.person];
                    p.inT = st.arrive; p.tripIn = int(k);
                    trip.doors.push_back({0, st.arrive + .5f, st.arrive + 3.2f});
                }
            }
            if (tag <= -2 && pax_[-tag - 2].out == kGarage) {
                Pax& p = pax_[-tag - 2];
                trip.doors.push_back({0, p.contT - .2f, p.contT + 1.3f});
                garageStarts_.push_back({p.stallOut, trip.t0});
            }
            if (tag >= 0 && pax_[tag].mode == kGarage) garageEnds_.push_back({pax_[tag].stallIn, trip.end() + 0.0f, trip.style, trip.t0});
        }
        // Parked cars: from parking (or always) until the owner drives off.
        for (int s = 0; s < 3; ++s) {
            std::vector<std::pair<float, int>> arrive{{-1e9f, s == 1 ? -1 : s}}, leave;
            if (s == 1) arrive.clear();
            for (auto& e : garageEnds_) if (e.stall == s) arrive.push_back({e.time, e.style});
            for (auto& e : garageStarts_) if (e.first == s) leave.push_back({e.second, 0});
            std::sort(arrive.begin(), arrive.end()); std::sort(leave.begin(), leave.end());
            for (auto& a : arrive) {
                float until = 1e9f;
                for (auto& l : leave) if (l.first > a.first) { until = l.first; break; }
                parked_.push_back({s, a.first, until, a.second < 0 ? 1 : a.second});
            }
        }
    }
    struct GarageEnd { int stall; float time; int style; float t0; };
    std::vector<GarageEnd> garageEnds_;
    std::vector<std::pair<int, float>> garageStarts_;
    static glm::vec3 islandSpot(int k) { return {59.3f - .85f * k, .3f, 44.95f}; }

    // -------------------------------------------- departing passengers (post-sim)
    void buildDepartures() {
        // Finish the arrival parts that waited for a vehicle.
        for (int i = 0; i < int(pax_.size()); ++i) {
            Pax& p = pax_[i];
            if (p.arr.segs.empty()) continue;
            if (p.out == kPickup || p.out == kCipCar) {
                PlanBuilder b(p.arr, p.contT, p.arr.segs.back().b, kLandside, p.bag >= 0);
                if (p.tripOut < 0) { walkOut(b, p.pace, 0); continue; }
                const Trip& trip = traffic_.trips[p.tripOut];
                const glm::vec3 door = doorPoint(trip, trip.end() > 0 ? p.ready : p.ready, 3);
                b.until(p.ready, Pose::kStand, 180);
                b.go({{door.x, .22f, door.z}}, 1.0f);
                b.hold(.6f, Pose::kStand, 0);
                b.hide(trip.end() + 1);
            } else if (p.out == kRank) {
                const auto* q = rankEntry(i);
                PlanBuilder b(p.arr, p.contT, p.arr.segs.back().b, kLandside, p.bag >= 0);
                if (!q || q->picked < 0) { b.hold(30, Pose::kStand, 0); continue; }
                const glm::vec3 sp = islandSpot(q->spot);
                b.go({sp}, p.pace);
                b.until(q->picked, Pose::kStand, 0);
                b.go({{59.9f, .3f, 45.6f}}, 1.1f);
                b.hold(.8f, Pose::kStand, 0);
                b.hide(traffic_.trips[q->taxi].end() + 1);
            } else if (p.out == kGarage && p.stallOut >= 0) {
                PlanBuilder b(p.arr, p.contT, p.cont, kLandside, false);
                b.hide(p.contT + 600);
            }
        }
        // Check-in slots go to passengers in the order they reach the queue.
        std::vector<Booking> unused;
        foodSeats_.assign(FoodCourt::seats().size(), Booking{});
        benchUse_.assign(benches().size(), Booking{});
        shelfUse_.assign(18, Booking{});
        suites_.assign(8, Booking{});
        for (auto& f : flights_) {
            // 1. Each departing passenger's trip to the queue / passport.
            std::vector<std::pair<float, int>> queueOrder;
            for (int id : f.dep) {
                Pax& p = pax_[id];
                p.dep.look = p.look;
                if (p.cip) { cipDeparture(p, f); continue; }
                auto start = landsideArrival(p);
                if (!start) continue;
                PlanBuilder& b = *start;
                b.go(doorToScreening(f.stand), p.pace);
                if (p.bag >= 0) {
                    b.go({queueEntry(f.stand)}, p.pace);
                    queueOrder.push_back({b.t, id});
                    p.queue = b.t;
                } else {
                    b.go({{-14.5f, .3f, 28.0f}, {-16.0f, .3f, 26.2f + lane(f.stand) * .6f}}, p.pace);
                    upThroughPassport(b, f.stand, p.pace);
                    airside(p, f, b);
                }
            }
            // 2. The queue: slot m in arrival order; people step forward when the one ahead leaves.
            std::sort(queueOrder.begin(), queueOrder.end());
            std::vector<float> leaves;
            for (size_t m = 0; m < queueOrder.size(); ++m) {
                Pax& p = pax_[queueOrder[m].second];
                const float slot = slotTime(f.stand, f.cycle, int(m));
                PlanBuilder b(p.dep, p.dep.end(), queueEntry(f.stand), kFloor0, true);
                const float counterWalk = 1.0f;
                // Position in the queue at each moment = number ahead still waiting.
                int ahead = 0; for (float l : leaves) if (l > b.t) ++ahead;
                ahead = std::min(ahead, 4);
                b.go({queueSpot(f.stand, ahead)}, p.pace);
                std::vector<float> later; for (float l : leaves) if (l > b.t) later.push_back(l);
                std::sort(later.begin(), later.end());
                for (float l : later) {
                    if (ahead == 0) break;
                    b.until(std::max(b.t, l + .6f), Pose::kStand, 180);
                    --ahead;
                    b.go({queueSpot(f.stand, std::min(ahead, 4))}, 1.0f);
                }
                const float start = std::max(slot, b.t + counterWalk);
                b.until(start - counterWalk, Pose::kStand, 180);
                leaves.push_back(start - counterWalk);
                const float cxr = TerminalInterior::counterX(f.stand);
                b.go({{cxr + 1.2f, .3f, 23.1f}}, 1.0f);
                b.until(start, Pose::kStand, 180);
                b.hold(2.5f, Pose::kLift, 180, 1);
                // The bag goes onto the feed belt and rides to the make-up point.
                const float drop = b.t;
                b.suitcase = false;
                b.hold(4.5f, Pose::kStand, 180);
                departureBag(p, f, cxr, drop);
                b.go({{cxr - .8f, .3f, 23.3f}, {cxr - .8f, .3f, 27.4f}}, p.pace);
                if (chance(.15f)) {   // a stop at the currency exchange
                    const float x = chance(.5f) ? -22.2f : -18.1f;
                    b.go({{-16.0f, .3f, 26.2f + lane(f.stand) * .6f}, {x, .3f, 24.3f}}, p.pace);
                    b.hold(uni(6, 10), Pose::kStand, 180);
                    b.go({{x - 1.0f, .3f, 26.2f + lane(f.stand) * .6f}}, p.pace);
                } else b.go({{-16.0f, .3f, 26.2f + lane(f.stand) * .6f}}, p.pace);
                upThroughPassport(b, f.stand, p.pace);
                airside(p, f, b);
            }
            // 3. Close the main door after the last passenger has passed it.
            float last = f.S + 70;
            for (int id : f.dep) last = std::max(last, doorPass(pax_[id], f.stand));
            f.close = last + 2.5f;
            doors_[f.stand].push_back({f.S, f.close});
        }
        for (auto& b : bags_) sealHidden(b);
    }
    float doorPass(const Pax& p, int r) const {
        const glm::vec3 d = cabinDoor(r);
        for (const auto& s : p.dep.segs) if (s.kind == Pose::kWalk && glm::length(s.b - d) < .05f) return s.t1 + 1.5f;
        return p.scan + 30;
    }
    const TrafficSim::RankPassenger* rankEntry(int person) const {
        for (const auto& q : traffic_.rankQueue) if (q.person == person) return &q;
        return nullptr;
    }
    static glm::vec3 doorPoint(const Trip& trip, float t, int door) {
        CarPose c = trip.pose(t);
        const float a = c.heading * kPi / 180;
        // Rear doors at local z -.5, right side x = -.86 (left +.86); a passenger stands .45 m out.
        const glm::vec3 l{door < 2 ? 1.3f : -1.3f, 0, door % 2 ? -.55f : .45f};
        return c.p + glm::vec3(l.x * std::cos(a) + l.z * std::sin(a), 0, -l.x * std::sin(a) + l.z * std::cos(a));
    }
    // From the car / city edge to the terminal door; nothing if the trip did not happen.
    std::optional<PlanBuilder> landsideArrival(Pax& p) {
        std::optional<PlanBuilder> b;
        const float l = lane(p.stand);
        if (p.mode == kDrop || p.mode == kTaxi) {
            if (p.tripIn < 0) return b;
            const Trip& trip = traffic_.trips[p.tripIn];
            const glm::vec3 d = doorPoint(trip, p.inT + 1, 3);
            b.emplace(p.dep, p.inT + 1.2f, glm::vec3(d.x, .22f, d.z), kLandside, p.bag >= 0);
            b->hold(.4f, Pose::kStand, 180);
            b->go({{d.x + 1.5f, .22f, 35.65f}, {-17.2f + l * .8f, .22f, 35.65f}}, p.pace);
        } else if (p.mode == kGarage) {
            if (p.tripIn < 0) return b;
            const float z = roads::kStalls[p.stallIn];
            b.emplace(p.dep, p.inT + 1.3f, glm::vec3(-73.4f, 3.5f, z + 1.45f), kLandside, p.bag >= 0);
            b->go({{-65.0f, 3.5f, z + 1.45f}, {-65.0f, 3.5f, 15.6f}, {-54.3f, 3.5f, 15.6f}, {-54.3f, 3.5f, 16.0f}, {-54.3f, .3f, 38.0f}, {-48.3f, .22f, 38.1f},
                   {-44.0f, .22f, 36.4f}, {-36.5f, .22f, 35.65f}, {-17.2f + l * .8f, .22f, 35.65f}}, p.pace);
        } else {
            if (p.dep.segs.empty()) walkIn(p);   // built before the traffic run
            b.emplace(p.dep, p.dep.end(), p.dep.segs.back().b, kLandside, p.bag >= 0);
        }
        return b;
    }
    // On foot from the city edge over the zebra at x = 4.2, reaching the door at p.door.
    void walkIn(Pax& p) {
        const float l = lane(p.stand);
        const std::vector<glm::vec3> in{{3.6f, .22f, 45.2f}, {3.6f, .22f, 44.6f}, {3.6f, .22f, 37.9f}, {3.0f, .22f, 35.65f}, {-17.2f + l * .8f, .22f, 35.65f}};
        std::vector<Waypoint> w; for (auto q : in) w.push_back({q, kHiddenPlace, p.pace});
        p.dep.look = p.look;
        PlanBuilder b(p.dep, p.door - PlanBuilder::duration({3.6f, .22f, 50.6f}, w), {3.6f, .22f, 50.6f}, kLandside, p.bag >= 0);
        b.go(in, p.pace);
    }
    // Counter -> feed belt -> outbound belt -> chute -> cart B at the make-up point.
    // The pieces at the stand (cart B -> hold -> next turn) already exist: put these in front.
    void departureBag(Pax& p, const Flight& f, float cxr, float drop) {
        Bag& bag = bags_[p.bag];
        std::vector<BagSeg> later;
        later.swap(bag.segs);
        std::vector<glm::vec3> v; beltPath(f.stand, v);
        hop(bag, {cxr + 1.5f, .75f, 22.9f}, v[0], drop - .8f, .8f);
        for (size_t i = 1; i < v.size(); ++i) {
            const glm::vec3 d = v[i] - v[i - 1];
            line(bag, v[i - 1], v[i], bag.segs.back().t1, glm::length(d) / kBelt, std::abs(d.x) > std::abs(d.z) ? 90.0f : 0.0f);
        }
        int slot = 0;
        for (size_t k = 0; k < f.depBags.size(); ++k) if (f.depBags[k] == p.bag) slot = int(k);
        const float t = bag.segs.back().t1;
        hop(bag, v.back(), slotWorld(f.stand, 1, slot, t + .6f), t, .6f);
        cartSeg(bag, f.stand, 1, slot, bag.segs.back().t1);
        if (!later.empty()) bag.segs.back().t1 = later.front().t0;
        if (bag.segs.back().t1 <= bag.segs.back().t0) ++lateBags_;
        for (auto& s : later) bag.segs.push_back(s);
    }
    int lateBags_ = 0;

    // Free time on level 1 (and 2) until the gate call, then a seat near the gate.
    struct Bench { glm::vec3 hip; float facing; glm::vec3 stand; std::vector<glm::vec3> via; int gate; };
    static std::vector<Bench> benches() {
        std::vector<Bench> v;
        const float hip = 4.91f;
        for (float bx : {-13.5f, -9.5f}) for (float dx : {-1.0f, 0.0f, 1.0f})
            v.push_back({{bx + dx, hip, 21.3f}, 180, {bx + dx, 4.3f, 20.7f}, {{bx + dx, 4.3f, 20.3f}}, 0});
        for (float bx : {8.0f, 11.5f}) for (float bz : {25.0f, 30.0f}) for (float dz : {-1.0f, 0.0f, 1.0f}) {
            const float aisle = bx - 1.2f;
            v.push_back({{bx + .05f, hip, bz + dz}, -90, {bx - .55f, 4.3f, bz + dz}, {{aisle, 4.3f, 20.3f}, {aisle, 4.3f, bz + dz}}, 1});
        }
        return v;
    }
    static float walkTime(glm::vec3 from, const std::vector<glm::vec3>& path, float pace) {
        float d = 0;
        for (const auto& q : path) { d += glm::length(q - from) / (std::abs(q.y - from.y) > .5f ? pace * .55f : pace); from = q; }
        return d;
    }
    void airside(Pax& p, const Flight& f, PlanBuilder& b) {
        const int r = f.stand;
        const float gx = TerminalInterior::gateX(r);
        const glm::vec3 scanner{gx, 4.3f, 17.4f};
        // Food court (needs time), duty free, then a seat; everyone reaches the scanner at its slot.
        if (p.scan - b.t > 240 && chance(p.scan - b.t > 420 ? .9f : .6f)) foodCourt(p, b, p.scan - 140);
        if (p.scan - b.t > 110 && chance(.65f)) shop(p, b, p.scan - 70);
        const auto bs = benches();
        int best = -1;
        for (int i = 0; i < int(bs.size()); ++i) {
            if ((bs[i].gate == 0) != (r == 0)) continue;
            if (benchUse_[i].free(b.t + 20, p.scan) && (best < 0 || chance(.35f))) best = i;
        }
        bool seated = false;
        if (best >= 0) {
            const Bench& s = bs[best];
            std::vector<glm::vec3> back(s.via.rbegin(), s.via.rend());
            back.push_back({gx, 4.3f, 20.0f}); back.push_back(scanner);
            const float leave = p.scan - 1.0f - walkTime(s.stand, back, p.pace);
            const float there = b.t + walkTime(b.p, {{b.p.x, 4.3f, 20.3f}}, p.pace) + walkTime({b.p.x, 4.3f, 20.3f}, s.via, p.pace) + walkTime(s.via.back(), {s.stand}, p.pace);
            if (leave - there > 30) {
                b.go({{b.p.x, 4.3f, 20.3f}}, p.pace);
                b.go(s.via, p.pace); b.go({s.stand}, p.pace);
                benchUse_[best].book(b.t - 1, leave + 2);
                b.sit(s.hip, s.facing, leave);
                back.pop_back(); back.pop_back();
                b.go(back, p.pace);
                seated = true;
            }
        }
        if (!seated) {
            const glm::vec3 w{gx + 2.2f + uni(-.4f, 1.8f), 4.3f, 20.3f + uni(0, .9f)};
            b.go({{b.p.x, 4.3f, 20.3f}, w}, p.pace);
            b.until(p.scan - 1.0f - walkTime(w, {{gx, 4.3f, 20.0f}, scanner}, p.pace), Pose::kStand, 180);
        }
        // Boarding: scan, concourse, airbridge, door, seat (single file).
        b.go({{gx, 4.3f, 20.0f}, scanner}, p.pace);
        b.until(p.scan, Pose::kStand, 180);
        b.hold(2.5f, Pose::kStand, 180);
        const float bx = cx(r) - 3.1f;
        b.go({{gx, 4.3f, 13.0f}, {gx, 4.3f, 9.0f}, {bx, 4.3f, 9.0f}, {bx, 4.3f, 7.0f}, Airliner::turn(r) + glm::vec3(0, 0, .2f), cabinDoor(r),
              {cx(r), 2.25f, cabinDoor(r).z}, aisle(r, p.seat), seatStand(r, p.seat)}, kFile);
        b.hold(.3f, Pose::kStand, 0);
        // Seated until the next turn's deplaning.
        const float up = p.up > 0 ? p.up : f.S + kCycle + 600;
        b.sit(seatHip(r, p.seat), 0, up + .8f);
    }
    void shop(Pax& p, PlanBuilder& b, float until) {
        static const float shelves[] = {-13, -7, -1};
        b.go({{b.p.x, 4.3f, 20.3f}, {-4.0f, 4.3f, 20.3f}, {-4.0f, 4.3f, 22.6f}, {-4.0f, 4.3f, 25.0f}}, p.pace);
        const int visits = 1 + pick(3);
        for (int v = 0; v < visits && b.t < until - 30; ++v) {
            const int k = pick(18), shelf = k / 6, sideK = (k / 3) % 2, row = k % 3;
            const float sx = shelves[shelf], z = 26.6f + 1.6f * row;
            const float spotX = sideK ? sx + .85f : sx - .85f;
            const float aisleX = sideK ? (shelf == 2 ? 1.3f : sx + 3.0f) : (shelf == 0 ? -14.6f : sx - 3.0f);
            const float dwell = uni(6, 14);
            if (!shelfUse_[k].free(b.t + 5, b.t + 20 + dwell)) continue;
            b.go({{aisleX, 4.3f, 25.0f}, {aisleX, 4.3f, z}, {spotX, 4.3f, z}}, p.pace);
            shelfUse_[k].book(b.t - 1, b.t + dwell + 1);
            b.hold(dwell, Pose::kBrowse, sideK ? -90.0f : 90.0f, 2);
            b.go({{aisleX, 4.3f, z}, {aisleX, 4.3f, 25.0f}}, p.pace);
        }
        if (chance(.7f) && checkout_.free(b.t + 5, b.t + 20)) {
            b.go({{-3.0f, 4.3f, 25.0f}, {-2.6f, 4.3f, 22.85f}, {1.0f, 4.3f, 22.85f}}, p.pace);
            checkout_.book(b.t - 1, b.t + 7);
            b.hold(uni(4, 7), Pose::kStand, 0);
            b.go({{-2.6f, 4.3f, 22.75f}, {-4.0f, 4.3f, 22.6f}, {-4.0f, 4.3f, 20.3f}}, p.pace);
        } else b.go({{-4.0f, 4.3f, 25.0f}, {-4.0f, 4.3f, 22.6f}, {-4.0f, 4.3f, 20.3f}}, p.pace);
    }
    void foodCourt(Pax& p, PlanBuilder& b, float until) {
        const int k = pick(5);
        // Up the stair, order, wait for the tray.
        b.go({{b.p.x, 4.3f, 20.3f}, {17.0f, 4.3f, 20.3f}, {17.0f, 4.3f, 32.6f}, {19.2f, 4.3f, 32.6f}, {19.2f, 4.3f, 31.3f}, {19.2f, 8.3f, 21.3f}, {19.2f, 8.3f, FoodCourt::kWalkway}}, p.pace);
        dine(b, k, p.pace, until, 140, 480);
        b.go({{20.8f, 8.3f, FoodCourt::kWalkway}, {20.8f, 8.3f, 21.3f}, {20.8f, 4.3f, 31.3f}, {20.8f, 4.3f, 32.6f}, {17.0f, 4.3f, 32.6f}, {17.0f, 4.3f, 20.3f}}, p.pace);
    }
    // Order at stall k, wait for the tray, then eat at a free seat until "until" at the latest.
    void dine(PlanBuilder& b, int k, float pace, float until, float stayMin, float stayMax) {
        const auto seats = FoodCourt::seats();
        const glm::vec3 order = FoodCourt::orderSpot(k), pickup = FoodCourt::pickupSpot(k);
        b.go({{order.x, 8.3f, FoodCourt::kWalkway}}, pace);
        // Wait in line if someone is ordering.
        float start = b.t + 1.5f;
        while (!foodOrder_[k].free(start, start + 9)) start += 1.0f;
        if (start > b.t + 1.5f) { b.go({order + glm::vec3(0, 0, 1.0f)}, pace); b.until(start - 1, Pose::kStand, 180); }
        b.go({order}, 1.0f);
        foodOrder_[k].book(b.t - .5f, b.t + 8.5f);
        b.hold(uni(6, 8), Pose::kBrowse, 180, 2);
        b.go({pickup}, 1.0f);
        b.hold(uni(5, 9), Pose::kStand, 180);
        // A free seat, eat, back down.
        const float eatUntil = std::min(until, b.t + uni(140, 480));
        std::vector<int> order2(seats.size()); for (size_t i = 0; i < seats.size(); ++i) order2[i] = int(i);
        std::shuffle(order2.begin(), order2.end(), rng_);
        int chosen = -1;
        for (int i : order2) if (foodSeats_[i].free(b.t, eatUntil + 4)) { chosen = i; break; }
        if (chosen >= 0 && eatUntil - b.t > 30) {
            const auto& s = seats[chosen];
            const float lane = s.lane;
            b.go({{s.aisle, 8.3f, FoodCourt::kWalkway}, {s.aisle, 8.3f, lane}, {s.stand.x, 8.3f, lane}, s.stand}, pace);
            foodSeats_[chosen].book(b.t - 1, eatUntil + 2);
            b.sit(s.hip, s.facing, eatUntil);
            b.go({{s.stand.x, 8.3f, lane}, {s.aisle, 8.3f, lane}, {s.aisle, 8.3f, FoodCourt::kWalkway}}, pace);
        }
    }
    // Airport staff and crew on a break: in through the staff door on level 2,
    // a meal, out again. They come more often when the flights are busy.
    void buildDiners() {
        const glm::vec3 door = FoodCourt::staffDoor();
        int n = 0;
        for (float t = kFirst; t < kHorizon + 600; ) {
            const float wave = .5f + .5f * std::sin(motion::kTwoPi * t / 1750.0f + .6f);
            Plan p; p.look = 500 + n++;
            const float pace = uni(1.1f, 1.4f);
            PlanBuilder b(p, t, door, kFloor2);
            b.go({door + glm::vec3(0, 0, 1.5f), {door.x, 8.3f, FoodCourt::kWalkway - .6f}}, pace);
            dine(b, pick(5), pace, b.t + 600, 160, 520);
            b.go({{door.x + .5f, 8.3f, FoodCourt::kWalkway - .6f}, door + glm::vec3(.5f, 0, 1.5f), door + glm::vec3(.5f, 0, 0)}, pace);
            addPerson(std::move(p));
            t += uni(.6f, 1.4f) * (22.0f + 70.0f * (1 - wave));
        }
    }
    // CIP guest: car to the CIP door, reception, sofa, perhaps a suite, then the terminal connection.
    void cipDeparture(Pax& p, const Flight& f) {
        if (p.tripIn < 0) return;
        const Trip& trip = traffic_.trips[p.tripIn];
        const glm::vec3 d = doorPoint(trip, p.inT + 1, 3);
        PlanBuilder b(p.dep, p.inT + 1.2f, {d.x, .22f, d.z}, kLandside, false);
        b.hold(.4f, Pose::kStand, 180);
        b.go({{54.0f, .3f, 33.6f}, {52.0f, .3f, 31.5f}, {49.4f, .3f, 30.5f}}, p.pace);
        b.hold(uni(6, 10), Pose::kStand, -90);
        const float call = p.scan - 70;
        // Sofa on the ground floor: four sofas, two seats each.
        int seat = -1;
        for (int attempt = 0; attempt < 8 && seat < 0; ++attempt) { const int s = pick(8); if (cipSofa_[s].free(b.t, call - 60)) seat = s; }
        if (seat >= 0 && call - b.t > 120) {
            const float sx = (seat / 4) ? 58.0f : 51.5f, dx = seat % 2 ? .5f : -.5f;
            const bool front = (seat / 2) % 2 == 0;   // sofa at z 25 facing +z, or at 28.2 facing -z
            const glm::vec3 hip{sx + dx, .3f + .65f, front ? 24.9f : 28.3f};
            const glm::vec3 stand{sx + dx, .3f, front ? 25.75f : 27.45f};
            const float leave = std::min(call - 60, b.t + uni(90, 240));
            b.go({{sx - 3.0f, .3f, 30.2f}, {sx - 3.0f, .3f, stand.z}, stand}, p.pace);
            cipSofa_[seat].book(b.t - 1, leave + 2);
            b.sit(hip, front ? 0.0f : 180.0f, leave);
            b.go({{sx - 3.0f, .3f, stand.z}, {sx - 3.0f, .3f, 30.2f}}, p.pace);
        }
        // A suite on floors 2..5 when there is plenty of time.
        if (call - b.t > 260 && chance(.6f)) {
            const int s = pick(8), floor = 2 + s / 2, i = s % 2;
            const float x = 50.5f + 10.5f * i, y = .3f + 4 * floor;
            const float leave = call - 30 - 20.0f * floor;
            if (suites_[s].free(b.t, leave + 60) && leave - b.t > 120 + 25.0f * floor) {
                suites_[s].book(b.t, leave + 60);
                b.go({{44.0f, .3f, 28.0f}}, p.pace);
                cipStairs(b, 0, floor, p.pace);
                b.go({{46.5f, y, 28.6f}, {x + 1.9f, y, 28.6f}, {x + 1.9f, y, 26.8f}, {x + .3f, y, 24.6f}}, p.pace);
                b.lie({x + 1.0f, y + .73f, 23.1f}, 90, leave);
                b.go({{x + 1.9f, y, 26.8f}, {x + 1.9f, y, 28.6f}, {46.5f, y, 28.6f}}, p.pace);
                cipStairs(b, floor, 1, p.pace);
            } else {
                b.go({{44.0f, .3f, 28.0f}}, p.pace);
                cipStairs(b, 0, 1, p.pace);
            }
        } else {
            b.go({{44.0f, .3f, 28.0f}}, p.pace);
            cipStairs(b, 0, 1, p.pace);
        }
        // Floor 1 -> terminal connection -> level 1 -> gate.
        b.go({{44.0f, 4.3f, 28.6f}, {41.1f, 4.3f, 29.5f}, {35.0f, 4.3f, 29.5f}, {31.5f, 4.3f, 32.6f}, {25.8f, 4.3f, 32.6f}, {24.6f, 4.3f, 20.3f}}, p.pace);
        airside(p, f, b);
    }

    // ------------------------------------------------------------ finish
    void finishPeople() {
        for (auto& p : pax_) {
            Plan plan; plan.look = p.look;
            if (p.preSeated) {
                PlanBuilder b(plan, kFirst - 200, seatStand(p.stand, p.seat), kHiddenPlace, false);
                b.sit(seatHip(p.stand, p.seat), 0, p.up + .8f);
            } else plan = p.dep;
            plan.look = p.look;
            if (!plan.segs.empty() && !p.arr.segs.empty() && std::abs(plan.end() - p.arr.start()) < .05f)
                for (auto& s : p.arr.segs) plan.segs.push_back(s);
            else if (plan.segs.empty()) plan = p.arr;
            if (!plan.segs.empty()) addPerson(std::move(plan));
        }
        std::sort(people_.begin(), people_.end(), [](const Person& a, const Person& b) { return a.plan.start() < b.plan.start(); });
        starts_.clear(); maxSpan_ = 0;
        for (auto& p : people_) { starts_.push_back(p.plan.start()); maxSpan_ = std::max(maxSpan_, p.plan.end() - p.plan.start()); }
    }

    // ------------------------------------------------------------- drawing
    static float doorAt(const std::vector<glm::vec2>& v, float t, float travel) {
        for (const auto& d : v) {
            if (t < d.x || t > d.y + travel) continue;
            return motion::smoothstep((t - d.x) / travel) * (1 - motion::smoothstep((t - d.y) / travel));
        }
        return 0;
    }
    template <class Hidden> void drawTrain(int r, glm::vec3 eye, Hidden hidden) const {
        const Train& tr = train_[r];
        for (int u = 0; u < 3; ++u) {
            glm::vec3 pos; float h;
            unitPose(r, u, tr.sigma, pos, h);
            if (hidden(pos, 2.0f)) continue;
            const int lod = glm::length(pos - eye) < 45 ? 0 : 1;
            const float spin = (tr.sigma - 3.0f * u) / .32f * 180.0f / kPi;
            MatrixScope m;
            glTranslatef(pos.x, pos.y, pos.z);
            glRotatef(h, 0, 1, 0);
            if (u == 0) Vehicles::tug(spin, lod, tr.driver);
            else Vehicles::cart(spin, lod);
        }
    }
};

}  // namespace team17
