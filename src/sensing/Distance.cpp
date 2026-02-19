#include "sensing/Distance.h"

static void rect_center (const Rect2D& r, double& cx, double& cy)
{
    cx = r.x+r.w/2.0;
    cy = r.y+r.h/2.0;
}

double distance_points (double x1, double y1, double x2, double y2)
{
    double dx = x2 - x1;
    double dy = y2 - y1;
    return sqrt(dx*dx + dy*dy);
}
double distance_to_mouse (const SpriteState& sprite, int mouseX, int mouseY)
{
    double cx, cy;
    rect_center(sprite.rect, cx, cy);
    return distance_points(cx, cy, mouseX, mouseY);
}
double distance_to_sprite (const SpriteState& a, const SpriteState& b)
{
    double ax, ay, bx, by;
    rect_center(a.rect, ax, ay);
    rect_center(b.rect, bx, by);
    return distance_points(ax, ay, bx, by);
}
