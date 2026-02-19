#include "sensing/Drag.h"

static bool point_in_rect (int px, int py, const Rect2D& r)
{
    return (px>=r.x && px<r.x+r.w && py>=r.y && py<r.y+r.h);
}

void drag_init (DragState& drag)
{
    drag.dragging = false;
    drag.offsetX = 0;
    drag.offsetY = 0;
}

void drag_on_mouse_press (DragState& drag, SpriteState& sprite, const InputState& input)
{
    if (!sprite.visible)
        return;
    if (!mouse_left_down(input))
        return;

    int mx = mouse_x(input);
    int my = mouse_y(input);

    if (point_in_rect(mx, my, sprite.rect))
    {
        drag.dragging = true;
        drag.offsetX = mx - sprite.rect.x;
        drag.offsetY = my - sprite.rect.y;
    }
}

void drag_on_mouse_release (DragState& drag)
{
    drag.dragging = false;
}

void drag_update (DragState& drag, SpriteState& sprite, const InputState& input)
{
    if (!drag.dragging)
        return;
    int mx = mouse_x(input);
    int my = mouse_y(input);

    sprite.rect.x = mx - drag.offsetX;
    sprite.rect.y = my - drag.offsetY;
}