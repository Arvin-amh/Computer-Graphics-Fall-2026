#pragma once

#include "StadiumLayout.h"
#include <citylab/OpenGL.h>

namespace team12 {

inline constexpr float previewMarkingHeight = 0.23f;

class ScopedMatrix {
public:
    ScopedMatrix();
    ~ScopedMatrix();
    ScopedMatrix(const ScopedMatrix&) = delete;
    ScopedMatrix& operator=(const ScopedMatrix&) = delete;
};

class DisplayList {
public:
    DisplayList() = default;
    ~DisplayList();
    DisplayList(const DisplayList&) = delete;
    DisplayList& operator=(const DisplayList&) = delete;

    template <class Draw>
    void compile(const Draw& draw) {
        id_ = glGenLists(1);
        if (id_ == 0) return;
        glNewList(id_, GL_COMPILE);
        draw();
        glEndList();
    }

    template <class Draw>
    void draw(const Draw& fallback) const {
        if (id_ != 0) glCallList(id_);
        else fallback();
    }

private:
    GLuint id_ = 0;
};

struct Triangle {
    glm::vec3 a;
    glm::vec3 b;
    glm::vec3 c;
    glm::vec3 normal;
};

using Mesh = std::vector<Triangle>;

glm::vec2 ovalPoint(const glm::vec2& radii, float angle);
void addTriangle(Mesh& mesh, glm::vec3 a, glm::vec3 b, glm::vec3 c);
void addQuad(Mesh& mesh, glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d);
void addWedge(Mesh& mesh, const std::array<glm::vec2, 4>& outline, float bottom, float top);
void drawMesh(const Mesh& mesh, const glm::vec3& color);
void drawBox(glm::vec3 center, glm::vec3 size, glm::vec3 color);
void drawPad(const Footprint& footprint, float height, const glm::vec3& color, float yawDegrees = 0.0f);

}  // namespace team12
