#pragma once
// Four flags beside the visitor gate. Each flag is a periodic motion
//   z(x, t) = c + A(x) sin(2 pi t / T - 2 pi x / lambda + phi_i)
// with c = 0 (the flat flag plane), amplitude A(x) growing from 0 at the
// pole to kWaveAmplitude at the free edge, period T, wavelength lambda and a
// different phase phi_i per flag, so the four never flap in step.
// The flags turn with the shared wind and hang lower when it drops.
#include "AirportGeometry.h"
#include "Wind.h"
#include <array>

namespace team17 {

class EntranceFlags {
public:
    static constexpr int kFlags = 4;
    static constexpr std::array<float, kFlags> kPoleX{-9.2f, -6.6f, 6.0f, 8.6f};  // m
    static constexpr float kPoleZ = 48.4f;          // m, garden strip beside the gate
    static constexpr float kPoleHeight = 7.0f;      // m
    static constexpr float kFlagLength = 1.8f;      // m
    static constexpr float kFlagHeight = 1.1f;      // m
    static constexpr float kWavePeriod = 1.1f;      // s, T
    static constexpr float kWavelength = 1.5f;      // m, lambda
    static constexpr float kWaveAmplitude = 0.16f;  // m at the free edge in full wind
    static constexpr std::array<float, kFlags> kPhase{0.0f, 1.7f, 3.1f, 4.6f};  // rad, phi_i
    static constexpr float kDroopCalm = 55.0f;      // deg, flag hangs in light air
    static constexpr float kDroopFull = 6.0f;       // deg, flag flies straight out
    static constexpr int kColumns = 8, kRows = 3;

    void update(double t) {
        const float speed = Wind::speed(t);
        const float strength = motion::clamp01(speed / 7.5f);
        heading_ = Wind::heading(t);
        droop_ = motion::lerp(kDroopCalm, kDroopFull, strength);
        for (int f = 0; f < kFlags; ++f)
            for (int c = 0; c <= kColumns; ++c) {
                const float x = kFlagLength * c / kColumns;
                const float amplitude = kWaveAmplitude * (0.35f + 0.65f * strength) * (x / kFlagLength);
                wave_[f][c] = motion::oscillate(0.0f, amplitude, kWavePeriod, kPhase[f] - motion::kTwoPi * x / kWavelength, t);
            }
    }

    void draw() const {
        for (int f = 0; f < kFlags; ++f) {
            MatrixScope m;
            glTranslatef(kPoleX[f], 0, kPoleZ);
            color(.80f, .82f, .80f); closedCylinder(.05f, kPoleHeight, 6);
            color(.90f, .72f, .26f); box(0, kPoleHeight + .06f, 0, .14f, .12f, .14f);
            glTranslatef(0, kPoleHeight - .12f, 0);   // hinge at the top of the hoist
            glRotatef(heading_, 0, 1, 0);           // fly downwind
            glRotatef(-droop_, 0, 0, 1);            // hang in light air
            cloth(f);
        }
    }

private:
    float heading_ = 0, droop_ = 30;
    std::array<std::array<float, kColumns + 1>, kFlags> wave_{};

    void cloth(int f) const {
        // Three horizontal stripes; flag colours differ per pole.
        static constexpr float palette[kFlags][kRows][3] = {
            {{.10f, .38f, .45f}, {.95f, .93f, .86f}, {.10f, .38f, .45f}},
            {{.92f, .70f, .22f}, {.13f, .30f, .36f}, {.92f, .70f, .22f}},
            {{.13f, .30f, .36f}, {.92f, .70f, .22f}, {.13f, .30f, .36f}},
            {{.95f, .93f, .86f}, {.10f, .38f, .45f}, {.95f, .93f, .86f}}};
        for (int r = 0; r < kRows; ++r) {
            glColor3fv(palette[f][r]);
            const float y0 = -kFlagHeight * (r + 1) / kRows, y1 = -kFlagHeight * r / kRows;
            glBegin(GL_QUAD_STRIP);
            for (int c = 0; c <= kColumns; ++c) {
                const float x = kFlagLength * c / kColumns;
                const int a = std::max(c - 1, 0), b = std::min(c + 1, kColumns);
                const float slope = (wave_[f][b] - wave_[f][a]) / (kFlagLength * (b - a) / kColumns);
                const glm::vec3 n = glm::normalize(glm::vec3(-slope, 0, 1));
                glNormal3f(n.x, n.y, n.z);
                glVertex3f(x, y1, wave_[f][c]);
                glVertex3f(x, y0, wave_[f][c]);
            }
            glEnd();
        }
    }
};

}  // namespace team17
