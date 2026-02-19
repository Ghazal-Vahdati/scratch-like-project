#include "sensing/Input.h"

void input_init (InputState& st)
{
    st.mouseX = 0;
    st.mouseY = 0;
    st.mouseLeftDown = false;

    for (int i=0; i<SDL_NUM_SCANCODES; i++)
        st.keys[i]= false;
}

void input_update (InputState& st, const SDL_Event& e)
{
    if (e.type == SDL_KEYDOWN)
    {
        if (!e.key.repeat)
            st.keys [e.key.keysym.scancode] = true;
    }
    else if (e.type == SDL_KEYUP)
    {
        st.keys [e.key.keysym.scancode] = false;
    }
    else if (e.type == SDL_MOUSEMOTION)
    {
        st.mouseX = e.motion.x;
        st.mouseY = e.motion.y;
    }
    else if (e.type == SDL_MOUSEBUTTONDOWN)
    {
        if (e.button.button == SDL_BUTTON_LEFT)
            st.mouseLeftDown = true;
    }
    else if (e.type == SDL_MOUSEBUTTONUP)
    {
        if (e.button.button == SDL_BUTTON_LEFT)
            st.mouseLeftDown = false;
    }
}

bool key_pressed (const InputState& st, SDL_Scancode sc)
{
    return st.keys[sc];
}

int mouse_x (const InputState& st)
{
    return st.mouseX;
}

int mouse_y (const InputState& st)
{
    return st.mouseY;
}

bool mouse_left_down (const InputState& st)
{
    return st.mouseLeftDown;
}