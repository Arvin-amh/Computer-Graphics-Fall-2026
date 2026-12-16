#pragma once

namespace team03 {

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Color {
    float r;
    float g;
    float b;
};

struct Transform {
    Vec3 position{0.0f, 0.0f, 0.0f};
    Vec3 rotationAxis{0.0f, 1.0f, 0.0f};
    float rotationAngle = 0.0f;
    Vec3 scale{1.0f, 1.0f, 1.0f};
};

struct BuildingPlacement {
    Vec3 position;
    Vec3 dimensions;
};

}  // namespace team03
