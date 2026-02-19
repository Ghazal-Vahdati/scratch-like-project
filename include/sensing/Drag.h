//
// Created by pc on 2/20/2026.
//

#ifndef SCRATCH_LIKE_PROJECT_DRAG_H
#define SCRATCH_LIKE_PROJECT_DRAG_H

#include "model/SpriteState.h"
#include "sensing/Input.h"

struct DragState {
    bool dragging;
    int offsetX;
    int offsetY;
};

void drag_init (DragState& drag);
void drag_on_mouse_press (DragState& drag, SpriteState& sprite, const InputState& input);
void drag_on_mouse_release (DragState& drag);
void drag_update (DragState& drag, SpriteState& sprite, const InputState& input);

#endif //SCRATCH_LIKE_PROJECT_DRAG_H
