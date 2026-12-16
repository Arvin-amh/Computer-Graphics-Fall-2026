#include "Common.h"

namespace team11 {

using namespace citylab;

void applyPose(const Pose& pose) {
    glTranslatef(pose.position.x, pose.position.y, pose.position.z);  // T(position)
    glRotatef(pose.yawDegrees, 0.0f, 1.0f, 0.0f);                     // Ry(yaw)
}

glm::mat4 poseMatrix(const Pose& pose) {
    const glm::mat4 translate = glm::translate(glm::mat4(1.0f), pose.position);
    return glm::rotate(translate, toRadians(pose.yawDegrees), glm::vec3(0.0f, 1.0f, 0.0f));
}

void scaledBox(float cx, float cy, float cz, float w, float h, float d) {
    glPushMatrix();
    glTranslatef(cx, cy, cz);  // T: where the middle of the box goes
    glScalef(w, h, d);         // S: stretch the unit cube (three different factors)
    shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void scaledBoxOnBase(float cx, float baseY, float cz, float w, float h, float d) {
    scaledBox(cx, baseY + 0.5f * h, cz, w, h, d);
}

void addColliderBox(Context& ctx, const glm::mat4& frame, const glm::vec3& low, const glm::vec3& high) {
    glm::vec3 lo(1.0e9f), hi(-1.0e9f);
    for (int corner = 0; corner < 8; ++corner) {
        const glm::vec3 local((corner & 1) ? high.x : low.x, (corner & 2) ? high.y : low.y,
                              (corner & 4) ? high.z : low.z);
        const glm::vec3 inPlot = glm::vec3(frame * glm::vec4(local, 1.0f));
        lo = glm::min(lo, inPlot);
        hi = glm::max(hi, inPlot);
    }
    ctx.addCollider(lo, hi);
}

void addPlotCollider(Context& ctx, float x0, float y0, float z0, float x1, float y1, float z1) {
    ctx.addCollider({x0, y0, z0}, {x1, y1, z1});
}

}  // namespace team11
