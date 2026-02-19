//
// Created by pc on 2/19/2026.
//

#ifndef SCRATCH_LIKE_PROJECT_DISTANCE_H
#define SCRATCH_LIKE_PROJECT_DISTANCE_H

#include "model/SpriteState.h"

double distance_points (double x1, double y1, double x2, double y2);
double distance_to_mouse (const SpriteState& sprite, int mouseX, int mouseY);
double distance_to_sprite (const SpriteState& a, const SpriteState& b);

#endif //SCRATCH_LIKE_PROJECT_DISTANCE_H
