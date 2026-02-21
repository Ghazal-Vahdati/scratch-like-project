#include "blocks_common.h"
#include "engine.h"
#include <SDL2/SDL.h>

// ── UI blocks ────────────────────────────────────────────────────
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

// ── Engine functions ─────────────────────────────────────────────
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
    double time;
    if (myBlock->arg1 != nullptr)
        time = evaluate(myBlock->arg1, mySprite);
    else
        time = myBlock->number1;
    SDL_Delay((Uint32)(time * 1000));
}

void repeat(Block* myBlock, Sprite* mySprite) {
    int count = 10;
    if (myBlock->arg1 != nullptr)
        count = (int)evaluate(myBlock->arg1, mySprite);
    else if (myBlock->number1 != -0.01)
        count = (int)myBlock->number1;
    for (int i = 0; i < count; i++)
        executeBlocks(myBlock->substack, mySprite);
}

void forever(Block* myBlock, Sprite* mySprite) {
    // left empty intentionally to avoid infinite freeze
    // proper implementation needs threading
}

void if_then(Block* myBlock, Sprite* mySprite) {
    bool condition = false;
    if (myBlock->arg1 != nullptr)
        condition = (bool)evaluate(myBlock->arg1, mySprite);
    if (condition && myBlock->substack != nullptr)
        executeBlocks(myBlock->substack, mySprite);
}

void if_then_else(Block* myBlock, Sprite* mySprite) {
    bool condition = false;
    if (myBlock->arg1 != nullptr)
        condition = (bool)evaluate(myBlock->arg1, mySprite);
    if (condition) {
        if (myBlock->substack != nullptr)
            executeBlocks(myBlock->substack, mySprite);
    } else {
        if (myBlock->substack2 != nullptr)
            executeBlocks(myBlock->substack2, mySprite);
    }
}

void wait_until(Block* myBlock, Sprite* mySprite) {
    bool condition = false;
    if (myBlock->arg1 != nullptr)
        condition = (bool)evaluate(myBlock->arg1, mySprite);
    while (!condition) {
        SDL_Delay(10);
        if (myBlock->arg1 != nullptr)
            condition = (bool)evaluate(myBlock->arg1, mySprite);
    }
}

void repeat_until(Block* myBlock, Sprite* mySprite) {
    bool condition = (bool)evaluate(myBlock->arg1, mySprite);
    while (!condition) {
        executeBlocks(myBlock->substack, mySprite);
        if (myBlock->arg1 != nullptr)
            condition = (bool)evaluate(myBlock->arg1, mySprite);
    }
}

void stop_all(Block* myBlock, Sprite* mySprite) {}