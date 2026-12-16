#pragma once

#include "Draw.h"

namespace team09 {

void drawPerson(const Color& shirt);            // faces +z
void drawPlant(float height);                   // potted indoor tree
void drawSofa(const Color& fabric, float width);  // faces +z
void drawChair(const Color& seat);              // faces +z
void drawTableSet(int chairs, const Color& seat, const Color* parasol = nullptr);
void drawColumn(float height, float radius);
void drawPendant(float drop);                   // hangs below the origin

} 
