#include "sensing/Touching.h"

static bool get_surface_rgb (SDL_Surface* surface, int x, int y, Uint8& r, Uint8& g, Uint8& b)
{
    if (!surface)
        return false;
    if (x<0 || y<0 || x>=surface->w || y>=surface->h)
        return false;
    if (SDL_MUSTLOCK(surface))
    {
        if (SDL_LockSurface(surface)!=0)
            return false;
    }

    int bpp = surface->format->BytesPerPixel;
    Uint8* p = (Uint8*) surface->pixels + y*surface->pitch + x*bpp;

    Uint32 pixel = 0;

    if (bpp==1)
        pixel = *p;
    else if (bpp==2)
        pixel = *(Uint16*)p;
    else if (bpp==3)
    {
        if (SDL_BYTEORDER == SDL_BIG_ENDIAN)
            pixel = (p[0]<<16) | (p[1]<<8) | p[2];
        else
            pixel = p[0] | (p[1]<<8) | (p[2]<<16);
    }
    else if (bpp==4)
        pixel = *(Uint32*)p;
    else
    {
        if (SDL_MUSTLOCK(surface))
            SDL_UnlockSurface(surface);
        return false;
    }

    SDL_GetRGB (pixel, surface->format, &r, &g, &b);

    if (SDL_MUSTLOCK(surface))
        SDL_UnlockSurface(surface);

    return true;
}

bool rects_overlap (const Rect2D& a, const Rect2D& b)
{
    if (a.w<=0 || a.h<=0 || b.w<=0 || b.h<=0)
        return false;

    bool noOverlap = ((a.x+a.w <= b.x)|| (b.x+b.w <= a.x) || (a.y+a.h <= b.y) || (b.y+b.h <= a.y));

    return !noOverlap;
}

bool touching_sprite (const SpriteState& a, const SpriteState& b)
{
    if (!a.visible || !b.visible)
        return false;
    return rects_overlap(a.rect, b.rect);
}

bool touching_edge (const SpriteState& sprite, const Rect2D& stageRect)
{
    if (!sprite.visible)
        return false;

    const Rect2D& r = sprite.rect;

    return ((r.x < stageRect.x)||(r.y < stageRect.y)||(r.x+r.w > stageRect.x+stageRect.w)||(r.y+r.h > stageRect.y+stageRect.h));

}

bool touching_mouse (const SpriteState& sprite, int mouseX, int mouseY)
{
    if (!sprite.visible)
        return false;

    const Rect2D& r = sprite.rect;

    return ((mouseX >= r.x)&&(mouseX < r.x+r.w)&&(mouseY >= r.y)&&(mouseY < r.y+r.h));
}

bool touching_color (const SpriteState& sprite, SDL_Surface* background, SDL_Color target)
{
    if (!sprite.visible)
        return false;
    if (!background)
        return false;

    int startX = sprite.rect.x;
    int startY = sprite.rect.y;
    int endX =  sprite.rect.x +  sprite.rect.w;
    int endY =  sprite.rect.y +  sprite.rect.h;

    if (startX<0)
        startX=0;
    if (startY<0)
        startY=0;
    if (endX>background->w)
        endX=background->w;
    if (endY>background->h)
        endY=background->h;

    for (int y=startY; y<endY; y++)
    {
        for (int x=startX; x<endX; x++)
        {
            Uint8 r, g, b;
            if (!get_surface_rgb(background, x, y, r, g, b))
                continue;
            if (r==target.r && g==target.g && b==target.b)
                return true;
        }
    }

    return false;
}

bool color_touching_mouse (SDL_Surface* background, int mouseX, int mouseY, SDL_Color target)
{
    if (!background)
        return false;

    Uint8 r, g, b;
    if (!get_surface_rgb(background, mouseX, mouseY, r, g, b))
        return false;

    return (r==target.r && g==target.g && b==target.b);
}
