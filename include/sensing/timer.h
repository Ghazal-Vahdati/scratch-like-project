//
// Created by pc on 2/19/2026.
//

#ifndef SCRATCH_LIKE_PROJECT_TIMER_H
#define SCRATCH_LIKE_PROJECT_TIMER_H

#include <bits/stdc++.h>
#include <SDL2/SDL.h>

struct TimerState {
    Uint32 startTicks;
};

void timer_init (TimerState& t);
void timer_reset (TimerState& t);
double timer_seconds (const TimerState& t);

#endif //SCRATCH_LIKE_PROJECT_TIMER_H
