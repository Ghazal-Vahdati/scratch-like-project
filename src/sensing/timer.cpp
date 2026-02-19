#include "sensing/timer.h"

void timer_init(TimerState& t)
{
    t.startTicks = SDL_GetTicks();
}

void timer_reset(TimerState& t)
{
    t.startTicks = SDL_GetTicks();
}

double timer_seconds(const TimerState& t)
{
    Uint32 now = SDL_GetTicks();
    return (now - t.startTicks)/1000.0;
}

