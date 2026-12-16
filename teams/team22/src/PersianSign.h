#pragma once

#include <glm/glm.hpp>

namespace team22 {
enum class Notice { noCard, noRequest, premium, tanker, noParking, office, staff };

// Draw centered Persian lettering in the local XY plane, facing +Z.
void persianSign(Notice text, float x, float y, float z, float maxWidth,
                 float height, glm::vec3 color);
}
