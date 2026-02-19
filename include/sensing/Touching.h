//
// Created by pc on 2/19/2026.
//

#ifndef SCRATCH_LIKE_PROJECT_TOUCHING_H
#define SCRATCH_LIKE_PROJECT_TOUCHING_H

#include "SDL2/SDL.h"
#include "model/SpriteState.h"

bool rects_overlap (const Rect2D& a, const Rect2D& b);
bool touching_sprite (const SpriteState& a, const SpriteState& b);
bool touching_edge (const SpriteState& sprite, const Rect2D& stageRect);
bool touching_mouse (const SpriteState& sprite, int mouseX, int mouseY);
bool touching_color (const SpriteState& sprite, SDL_Surface* background, SDL_Color target);
bool color_touching_mouse (SDL_Surface* background, int mouseX, int mouseY, SDL_Color target);

#endif //SCRATCH_LIKE_PROJECT_TOUCHING_H
