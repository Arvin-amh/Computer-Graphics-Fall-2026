#include "CellConcrete.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace team07 {
namespace {

constexpr int kTextureSide = 128;
constexpr float kTau = 6.2831853f;

float concreteLight(const glm::vec3& vertex) {
    const glm::vec3 leftSlot{1.15f, 3.48f, -1.6f};
    const glm::vec3 rightSlot{6.65f, 3.48f, -1.6f};
    const glm::vec3 left = vertex - leftSlot;
    const glm::vec3 right = vertex - rightSlot;
    return std::min(1.0f, 0.27f + 0.67f / (1.0f + 0.23f * glm::dot(left, left))
                          + 0.57f / (1.0f + 0.23f * glm::dot(right, right)));
}

}  // namespace

GLuint createCellConcrete(citylab::Context& ctx) {
    std::array<unsigned char, kTextureSide * kTextureSide * 4> pixels{};
    for (int y = 0; y < kTextureSide; ++y) {
        for (int x = 0; x < kTextureSide; ++x) {
            const float u = x * kTau / kTextureSide;
            const float v = y * kTau / kTextureSide;
            std::uint32_t grain = (static_cast<std::uint32_t>(y) * 19349663u)
                                ^ (static_cast<std::uint32_t>(x) * 73856093u);
            grain ^= grain >> 15u;
            const float patch = 9.0f * std::sin(3.0f * u + std::cos(2.0f * v))
                              + 7.0f * std::cos(2.0f * v - 4.0f * u)
                              + 4.0f * std::sin(11.0f * u + 9.0f * v);
            const float streak = 17.0f * std::pow((1.0f + std::sin(13.0f * u)) * 0.5f, 8.0f);
            const int value = static_cast<int>(166.0f + patch - streak + (grain & 15u));
            const std::size_t index = 4u * (y * kTextureSide + x);
            pixels[index] = static_cast<unsigned char>(value);
            pixels[index + 1] = static_cast<unsigned char>(value + 2);
            pixels[index + 2] = static_cast<unsigned char>(value - 5);
            pixels[index + 3] = 255;
        }
    }
    return ctx.createTexture(kTextureSide, kTextureSide, pixels.data());
}

void drawCellConcrete(const glm::vec3& origin, const glm::vec3& across, const glm::vec3& up,
                      const glm::vec3& tint) {
    const float width = glm::length(across);
    const float height = glm::length(up);
    constexpr float patchWidth = 1.04f;
    const int columns = std::max(1, static_cast<int>(std::ceil(width / patchWidth)));
    const int rows = std::max(1, static_cast<int>(std::ceil(height / patchWidth)));
    const auto vertex = [&](int column, int row) {
        const float u = static_cast<float>(column) / columns;
        const float v = static_cast<float>(row) / rows;
        const glm::vec3 point = origin + across * u + up * v;
        const float light = concreteLight(point);
        glColor3f(tint.x * light, tint.y * light, tint.z * light);
        glTexCoord2f(0.32f * width * u, 0.32f * height * v);
        glVertex3fv(&point.x);
    };
    glBegin(GL_QUADS);
    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            vertex(column, row);
            vertex(column + 1, row);
            vertex(column + 1, row + 1);
            vertex(column, row + 1);
        }
    }
    glEnd();
}

}  // namespace team07
