#include "blocks_common.h"
#include "engine.h"
#include <SDL2/SDL.h>

std::vector<BlockData> getControlBlocks() {
    return {
            {WAIT, "control", "Wait 1 seconds", {255,171,25,255},
                    true, false, false, false, 1, 0, "", ""},
            {REPEAT, "control", "Repeat 10", {255,171,25,255},
                    true, false, false, false, 10, 0, "", ""},
            {FOREVER, "control", "Forever", {255,171,25,255},
                    false, false, false, false, 0, 0, "", ""},
            {IF_THEN, "control", "If then", {255,171,25,255},
                    false, false, false, false, 0, 0, "", ""},
            {IF_THEN_ELSE, "control", "If then else", {255,171,25,255},
                    false, false, false, false, 0, 0, "", ""},
            {WAIT_UNTIL, "control", "Wait until", {255,171,25,255},
                    false, false, false, false, 0, 0, "", ""},
            {REPEAT_UNTIL, "control", "Repeat until", {255,171,25,255},
                    false, false, false, false, 0, 0, "", ""},
            {STOP_ALL, "control", "Stop all", {255,171,25,255},
                    false, false, false, false, 0, 0, "", ""}
    };
}

void executeControl(Block* myBlock, Sprite* mySprite) {
    switch (myBlock->id) {
        case WAIT:         wait(myBlock, mySprite);         break;
        case REPEAT:       repeat(myBlock, mySprite);       break;
        case FOREVER:      forever(myBlock, mySprite);      break;
        case IF_THEN:      if_then(myBlock, mySprite);      break;
        case IF_THEN_ELSE: if_then_else(myBlock, mySprite); break;
        case WAIT_UNTIL:   wait_until(myBlock, mySprite);   break;
        case REPEAT_UNTIL: repeat_until(myBlock, mySprite); break;
        case STOP_ALL:     stop_all(myBlock, mySprite);     break;
    }
}

void wait(Block* myBlock, Sprite* mySprite) {
    double time = 1.0;
    if (myBlock->arg1 != nullptr)
        time = evaluate(myBlock->arg1, mySprite);
    else if (myBlock->number1 != -0.01)
        time = myBlock->number1;

    // Process events during wait so the window stays responsive
    Uint32 endTime = SDL_GetTicks() + (Uint32)(time * 1000);
    while (SDL_GetTicks() < endTime && g_isRunning) {
        SDL_PumpEvents();
        SDL_Delay(10);
    }
    logEvent("CONTROL", "WAIT", "seconds=" + std::to_string(time));
}

void repeat(Block* myBlock, Sprite* mySprite) {
    int count = 10;
    if (myBlock->arg1 != nullptr)
        count = (int)evaluate(myBlock->arg1, mySprite);
    else if (myBlock->number1 != -0.01)
        count = (int)myBlock->number1;

    logEvent("CONTROL", "REPEAT", "count=" + std::to_string(count));
    for (int i = 0; i < count && g_isRunning; i++) {
        if (myBlock->substack != nullptr)
            executeBlocks(myBlock->substack, mySprite);
    }
}

void forever(Block* myBlock, Sprite* mySprite) {
    // Forever loop - runs until Stop All is triggered or window closes
    logEvent("CONTROL", "FOREVER", "start");
    int watchdog = 0;
    const int FOREVER_PUMP_INTERVAL = 50; // pump events every N iterations

    while (g_isRunning) {
        if (myBlock->substack != nullptr)
            executeBlocks(myBlock->substack, mySprite);

        watchdog++;
        if (watchdog % FOREVER_PUMP_INTERVAL == 0) {
            SDL_PumpEvents();
            g_keyboardState = SDL_GetKeyboardState(nullptr);
        }
    }
    logEvent("CONTROL", "FOREVER", "ended");
}

void if_then(Block* myBlock, Sprite* mySprite) {
    bool condition = false;
    if (myBlock->arg1 != nullptr)
        condition = (bool)evaluate(myBlock->arg1, mySprite);

    logEvent("CONTROL", "IF_THEN", condition ? "true" : "false");
    if (condition && myBlock->substack != nullptr)
        executeBlocks(myBlock->substack, mySprite);
}

void if_then_else(Block* myBlock, Sprite* mySprite) {
    bool condition = false;
    if (myBlock->arg1 != nullptr)
        condition = (bool)evaluate(myBlock->arg1, mySprite);

    logEvent("CONTROL", "IF_THEN_ELSE", condition ? "true-branch" : "false-branch");
    if (condition) {
        if (myBlock->substack != nullptr)
            executeBlocks(myBlock->substack, mySprite);
    } else {
        if (myBlock->substack2 != nullptr)
            executeBlocks(myBlock->substack2, mySprite);
    }
}

void wait_until(Block* myBlock, Sprite* mySprite) {
    logEvent("CONTROL", "WAIT_UNTIL", "waiting");
    int watchdog = 0;
    while (g_isRunning) {
        bool condition = false;
        if (myBlock->arg1 != nullptr)
            condition = (bool)evaluate(myBlock->arg1, mySprite);
        if (condition) break;

        SDL_Delay(10);
        SDL_PumpEvents();
        watchdog++;
        if (watchdog > 5000) {
            logEvent("WARNING", "WAIT_UNTIL", "timeout after 50s");
            break;
        }
    }
    logEvent("CONTROL", "WAIT_UNTIL", "condition met");
}

void repeat_until(Block* myBlock, Sprite* mySprite) {
    logEvent("CONTROL", "REPEAT_UNTIL", "start");
    int watchdog = 0;
    while (g_isRunning) {
        bool condition = false;
        if (myBlock->arg1 != nullptr)
            condition = (bool)evaluate(myBlock->arg1, mySprite);
        if (condition) break;

        if (myBlock->substack != nullptr)
            executeBlocks(myBlock->substack, mySprite);

        watchdog++;
        if (watchdog % 50 == 0) {
            SDL_PumpEvents();
            g_keyboardState = SDL_GetKeyboardState(nullptr);
        }
        if (watchdog > 10000) {
            logEvent("WARNING", "REPEAT_UNTIL", "watchdog triggered");
            break;
        }
    }
    logEvent("CONTROL", "REPEAT_UNTIL", "ended");
}

void stop_all(Block* myBlock, Sprite* mySprite) {
    logEvent("CONTROL", "STOP_ALL", "execution stopped");
    g_isRunning = false;
}
