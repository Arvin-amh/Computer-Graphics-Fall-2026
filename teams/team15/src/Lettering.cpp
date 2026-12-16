#include "Layout.h"

#include <array>

namespace team15 {
namespace {
using Glyph = std::array<unsigned,7>;
Glyph glyph(char c) {
    switch (c) {
    case 'A': return {14,17,17,31,17,17,17};
    case 'B': return {30,17,17,30,17,17,30};
    case 'C': return {14,17,16,16,16,17,14};
    case 'D': return {30,17,17,17,17,17,30};
    case 'E': return {31,16,16,30,16,16,31};
    case 'F': return {31,16,16,30,16,16,16};
    case 'G': return {14,17,16,23,17,17,14};
    case 'H': return {17,17,17,31,17,17,17};
    case 'I': return {31,4,4,4,4,4,31};
    case 'K': return {17,18,20,24,20,18,17};
    case 'L': return {16,16,16,16,16,16,31};
    case 'M': return {17,27,21,21,17,17,17};
    case 'N': return {17,25,21,19,17,17,17};
    case 'O': return {14,17,17,17,17,17,14};
    case 'P': return {30,17,17,30,16,16,16};
    case 'R': return {30,17,17,30,20,18,17};
    case 'S': return {15,16,16,14,1,1,30};
    case 'T': return {31,4,4,4,4,4,4};
    case 'U': return {17,17,17,17,17,17,14};
    case 'W': return {17,17,17,21,21,21,10};
    case 'Y': return {17,17,10,4,4,4,4};
    case '1': return {4,12,4,4,4,4,14};
    default: return {};
    }
}
}

void lettering(std::string_view text, float pixel, float z, Color c) {
    color(c);
    glNormal3f(0,0,1);
    glBegin(GL_QUADS);
    float left = -.5f*(6*text.size()-1)*pixel;
    for (const char ch : text) {
        const auto rows = glyph(ch);
        for (int row=0; row<7; ++row) {
            for (int col=0; col<5; ++col) {
                if (!(rows[row] & (16u>>col))) continue;
                const float x = left + col*pixel;
                const float y = (2.5f-row)*pixel;
                glVertex3f(x,y,z);
                glVertex3f(x+pixel,y,z);
                glVertex3f(x+pixel,y+pixel,z);
                glVertex3f(x,y+pixel,z);
            }
        }
        left += 6*pixel;
    }
    glEnd();
}
}
