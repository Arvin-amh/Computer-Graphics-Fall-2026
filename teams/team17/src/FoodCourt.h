#pragma once
// Level 2 food court (floor top y = 8.3): five open food stalls along the
// north wall, a walkway in front of them, a dining hall of four-seat tables
// and a communal high table. The same layout lists drive the drawing and the
// diners' plans (where to order, where to sit and how to get there).
#include "InteriorProps.h"
#include <string>

namespace team17 {

class FoodCourt {
public:
    static constexpr float kFloor = 8.3f, kWalkway = 19.9f;
    struct Seat { glm::vec3 hip; float facing; glm::vec3 stand; float lane; float aisle; };
    static std::array<float, 5> stalls() { return {-34, -26, -18, -10, -2}; }
    static std::vector<glm::vec2> tables() {
        std::vector<glm::vec2> v;
        for (float z : {23.5f, 28.5f}) {
            for (float x : {-33.f, -26.f, -19.f, -12.f, -5.f}) v.push_back({x, z});
            v.push_back({27, z});
        }
        return v;
    }
    static float laneAbove(float z) { return z < 25 ? kWalkway : 26.0f; }
    static float laneBelow(float z) { return z < 25 ? 26.0f : 30.8f; }
    static std::vector<Seat> seats() {
        std::vector<Seat> v;
        const float hip = kFloor + .46f;
        for (auto t : tables()) {
            const float aisle = t.x > 20 ? 24.2f : t.x + 3.5f;
            v.push_back({{t.x, hip, t.y - .80f}, 0, {t.x - .65f, kFloor, t.y - .95f}, laneAbove(t.y), aisle});      // north chair
            v.push_back({{t.x - .80f, hip, t.y}, 90, {t.x - 1.45f, kFloor, t.y - .55f}, laneAbove(t.y), aisle});    // west chair
            v.push_back({{t.x + .80f, hip, t.y}, -90, {t.x + 1.45f, kFloor, t.y - .55f}, laneAbove(t.y), aisle});   // east chair
            v.push_back({{t.x, hip, t.y + .80f}, 180, {t.x + .65f, kFloor, t.y + .95f}, laneBelow(t.y), aisle});    // south chair
        }
        for (float z : {25.0f, 26.5f, 28.0f}) {                                                                      // high table stools
            v.push_back({{9.25f, kFloor + .75f, z}, 90, {8.6f, kFloor, z}, kWalkway, 7.4f});
            v.push_back({{10.75f, kFloor + .75f, z}, -90, {11.4f, kFloor, z}, kWalkway, 12.6f});
        }
        return v;
    }
    // Where a diner orders, waits for the tray and where the cook stands.
    static glm::vec3 orderSpot(int k) { return {stalls()[k] - 1.3f, kFloor, 18.15f}; }
    static glm::vec3 pickupSpot(int k) { return {stalls()[k] + 1.4f, kFloor, 18.15f}; }
    static glm::vec3 cookSpot(int k) { return {stalls()[k], kFloor, 15.9f}; }
    // Staff / crew door in the north wall, east of the kitchens.
    static glm::vec3 staffDoor() { return {6.5f, kFloor, 13.7f}; }

    static void draw(const InteriorProps& p) {
        const char* names[] = {"COFFEE HOUSE", "ARTISAN BAKERY", "WORLD KITCHEN", "NOODLE BAR", "FRESH / HEALTHY"};
        const char* details[] = {"ESPRESSO / TEA / CAKE", "BREAD / PASTRY / SANDWICH", "GRILL / RICE / CURRY", "RAMEN / DUMPLINGS", "SALADS / JUICE / FRUIT"};
        const glm::vec3 tints[] = {{.55f, .33f, .20f}, {.78f, .56f, .25f}, {.62f, .20f, .17f}, {.17f, .40f, .44f}, {.33f, .55f, .30f}};
        for (int k = 0; k < 5; ++k) {
            const float x = stalls()[k];
            const glm::vec3 c = tints[k];
            at(x, kFloor, 0, [&] {
                color(.29f, .30f, .29f); paint(0, .012f, 16.0f, 6.8f, 3.6f);                            // kitchen floor
                color(.80f, .78f, .70f); box(0, .45f, 14.65f, 6.4f, .9f, .7f);                           // back counter
                color(.60f, .62f, .60f); box(-1.8f, 1.05f, 14.6f, 1.0f, .30f, .55f);                     // cooker / coffee machine
                color(c.x * .6f, c.y * .6f, c.z * .6f); box(0, 2.15f, 14.25f, 5.6f, 1.2f, .08f);          // menu board
                color(c.x, c.y, c.z); box(0, .52f, 17.0f, 5.6f, 1.04f, .7f);                            // front counter
                color(.42f, .31f, .21f); box(0, 1.08f, 17.0f, 5.8f, .07f, .82f);                         // counter top
                color(.86f, .84f, .76f); for (float dx : {-.6f, .4f, 1.4f}) box(dx, 1.20f, 16.9f, .42f, .18f, .32f); // food on display
                color(.64f, .55f, .39f); for (int s : {-1, 1}) box(s * 3.45f, 1.5f, 15.9f, .10f, 3.0f, 3.4f);       // stall partitions
                color(c.x, c.y, c.z); box(0, 3.05f, 17.55f, 7.0f, .55f, .24f);                           // illuminated fascia
                p.signAt(names[k], details[k], 0, 2.82f, 17.70f, 6.2f);
            });
            GlassScope glass; glColor4f(.55f, .75f, .78f, .18f);
            face({{x - 2.6f, kFloor + 1.12f, 16.62f}, {x + 2.6f, kFloor + 1.12f, 16.62f}, {x + 2.6f, kFloor + 1.55f, 16.62f}, {x - 2.6f, kFloor + 1.55f, 16.62f}});
        }
        // Dining hall: rugs mark the table groups, four block chairs per table.
        for (auto t : tables()) at(t.x, kFloor, t.y, [] {
            color(.36f, .30f, .24f); paint(0, .013f, 0, 3.0f, 3.0f);
            color(.56f, .44f, .30f); box(0, .75f, 0, .92f, .06f, .92f);
            color(.30f, .32f, .31f); box(0, .36f, 0, .12f, .72f, .12f);
            for (int i = 0; i < 4; ++i) { MatrixScope m; glRotatef(90.0f * i, 0, 1, 0); glTranslatef(0, 0, -.80f); chair(i); }
        });
        // Communal high table with six stools.
        at(10, kFloor, 26.5f, [] {
            color(.30f, .27f, .22f); paint(0, .013f, 0, 4.0f, 5.6f);
            color(.48f, .36f, .24f); box(0, 1.04f, 0, 1.1f, .07f, 4.6f);
            color(.30f, .32f, .31f); for (float z : {-1.8f, 1.8f}) box(0, .5f, z, .12f, 1.0f, .5f);
            color(.20f, .42f, .45f); for (int s : {-1, 1}) for (float z : {-1.5f, 0.0f, 1.5f}) box(s * .75f, .37f, z, .38f, .74f, .38f);
        });
        // Planters divide the hall from the walkway; the window bar stays.
        for (float x : {-36.6f, 14.5f}) at(x, kFloor, 21.2f, [] { InteriorProps::plant(); });
        color(.43f, .31f, .21f); box(-18.5f, 9.22f, 33.3f, 6.1f, .12f, .70f); box(-18.5f, 8.74f, 33.55f, 5.9f, .88f, .10f);
        p.signAt("WINDOW BAR / CHARGING", "AIRPORT DINING", -18.5f, 11.3f, 33.55f, 6.2f, 180);
        p.signAt("AP FOOD COURT", "FIVE KITCHENS / SEATING FOR 54", -7, 11.35f, 32.9f, 11, 180);
        p.signAt("DOWN TO BOARDING", "GATES A01 A02 A03", 20, 11.4f, 20.4f, 8);
        at(31, kFloor, 31, [] { InteriorProps::bin(1); });
        // Staff / crew door: frame, dark doorway and a sign.
        at(6.75f, kFloor, 14.0f, [] {
            color(.62f, .64f, .62f); box(-.78f, 1.2f, .08f, .12f, 2.4f, .16f); box(.78f, 1.2f, .08f, .12f, 2.4f, .16f); box(0, 2.46f, .08f, 1.68f, .14f, .16f);
            color(.05f, .06f, .07f); box(0, 1.2f, .03f, 1.44f, 2.4f, .02f);
            color(.85f, .62f, .12f); paint(0, .012f, .7f, 1.44f, 1.2f);
        });
        p.signAt("STAFF / CREW ONLY", "", 6.75f, 11.1f, 14.12f, 2.4f, 0);
        at(-38.8f, kFloor, 33.2f, [] { InteriorProps::plant(); });
    }

private:
    template <class F> static void at(float x, float y, float z, F fn) { MatrixScope m; glTranslatef(x, y, z); fn(); }
    // Block chair facing +z (its back toward -z): seat top .46 m.
    static void chair(int i) {
        const float tint = .04f * (i % 2);
        color(.18f + tint, .38f, .42f - tint); box(0, .23f, 0, .46f, .46f, .46f);
        box(0, .78f, -.20f, .46f, .64f, .06f);
    }
};

}  // namespace team17
