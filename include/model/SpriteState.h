//
// Created by pc on 2/19/2026.
//

#ifndef SCRATCH_LIKE_PROJECT_SPRITESTATE_H
#define SCRATCH_LIKE_PROJECT_SPRITESTATE_H

#include <bits/stdc++.h>
#include <SDL2/SDL.h>

struct Rect2D {
    int x, y, w, h;
};

struct SpriteState {
    Rect2D rect;
    bool visible;
};

SDL_Rect ToSDLRect (const Rect2D& r);

#endif //SCRATCH_LIKE_PROJECT_SPRITESTATE_H
