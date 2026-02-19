#include "model/SpriteState.h"

SDL_Rect ToSDLRect(const Rect2D& r)
{
    SDL_Rect out;
    out.x = r.x;
    out.y = r.y;
    out.w = r.w;
    out.h = r.h;
    return out;
}
