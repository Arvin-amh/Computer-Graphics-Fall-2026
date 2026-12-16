#pragma once
// One shared wind for the whole airport. The windsock, the apron flags and
// the forecourt fountain all read it, so they always lean the same way.
#include "Motion.h"
#include <glm/glm.hpp>

namespace team17 {

struct Wind {
    // Heading = the direction the wind blows TOWARD, in degrees about +y as
    // glRotatef uses it: Ry(heading) (1,0,0) = (cos h, 0, -sin h). 0 = east.
    static constexpr float kMeanHeading = 0.0f;    // deg, prevailing westerly, blows toward +x
    static constexpr float kVeerAmplitude = 32.0f; // deg, slow veering either side
    static constexpr float kVeerPeriod = 26.0f;    // s
    static constexpr float kMeanSpeed = 4.5f;      // m/s
    static constexpr float kGustAmplitude = 3.0f;  // m/s, slow change 1.5 .. 7.5 m/s
    static constexpr float kGustPeriod = 17.0f;    // s
    static constexpr float kFlutterAmplitude = 0.8f; // m/s, short gusts on top
    static constexpr float kFlutterPeriod = 5.1f;    // s

    // Pure functions of time, so a part can ask for the wind a moment ago
    // (lag gives follow-through along the windsock).
    static float heading(double t) {
        return motion::oscillate(kMeanHeading, kVeerAmplitude, kVeerPeriod, 0.0f, t)
             + motion::oscillate(0.0f, 7.0f, 7.3f, 1.0f, t);
    }
    static float speed(double t) {
        return motion::oscillate(kMeanSpeed, kGustAmplitude, kGustPeriod, -1.2f, t)
             + motion::oscillate(0.0f, kFlutterAmplitude, kFlutterPeriod, 2.0f, t);
    }
    static glm::vec3 velocity(double t) {
        const float h = glm::radians(heading(t));
        return speed(t) * glm::vec3(std::cos(h), 0.0f, -std::sin(h));
    }
};

}  // namespace team17
