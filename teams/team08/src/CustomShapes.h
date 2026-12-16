#pragma once

// Shapes that the SDK does not have, modelled vertex by vertex. Each one is
// built in its own local frame around a convenient origin, so it can be
// placed with a simple transform. Faces are counter-clockwise seen from
// outside.

#include <vector>

#include <glm/glm.hpp>

namespace team08 {

// A closed wedge (triangular prism): a ramp or a sloped awning.
// Origin at the centre of the bottom face; the slope rises from the front
// edge (z = +depth/2, y = 0) to the back edge (z = -depth/2, y = height).
// 5 faces: bottom, back, slope and two triangular sides.
void wedge(float width, float height, float depth);

// A closed barrel vault: half a cylinder lying along z, standing on y = 0.
// Origin at the centre of the flat base. With `segments` = 12 it has
// 12 curved faces + 1 base + 2 x 12 triangles in the end caps.
void barrelVault(float radius, float length, int segments = 12);

// A dome made as a surface of revolution (bonus 4): a 2D profile in the
// x-y plane is turned about the y axis, and every vertex is computed with
// the rotation matrix Ry(theta). The mesh is computed once in build() (from
// init()) and draw() only sends it to OpenGL.
class RevolvedDome {
public:
    // radius at the base, height at the top, slices around y, stacks up the profile
    void build(float radius, float height, int slices, int stacks);
    void draw() const;  // origin at the centre of the base, dome towards +y
    int vertexCount() const { return static_cast<int>(positions_.size()); }

private:
    int slices_ = 0, stacks_ = 0;
    std::vector<glm::vec3> positions_;  // (stacks+1) rings x (slices+1) vertices
    std::vector<glm::vec3> normals_;
    const glm::vec3& at(int stack, int slice) const { return positions_[stack * (slices_ + 1) + slice]; }
    const glm::vec3& normalAt(int stack, int slice) const { return normals_[stack * (slices_ + 1) + slice]; }
};

}  // namespace team08
