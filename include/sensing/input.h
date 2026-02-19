//
// Created by pc on 2/19/2026.
//

#ifndef SCRATCH_LIKE_PROJECT_INPUT_H
#define SCRATCH_LIKE_PROJECT_INPUT_H

#include <bits/stdc++.h>
#include <SDL2/SDL.h>
using namespace std;

struct InputState {
    bool keys [SDL_NUM_SCANCODES];
    int mouseX;
    int mouseY;
    bool mouseLeftDown;
};

void input_init (InputState& st);
void input_update (InputState& st, const SDL_Event& e);
bool key_pressed (const InputState& st, SDL_Scancode sc);
int mouse_x (const InputState& st);
int mouse_y (const InputState& st);
bool mouse_left_down (const InputState& st);

#endif //SCRATCH_LIKE_PROJECT_INPUT_H
