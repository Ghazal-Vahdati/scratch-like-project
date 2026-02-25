#include "blocks_common.h"
#include "engine.h"
#include "ui.h"
#include <iostream>
#include <SDL2/SDL.h>

//UI blocks
std::vector<BlockData> getLooksBlocks() {
    return {
            {SAY_TEXT_FOR_N_SECONDS, "looks", "Say Hello! for 2 secs", {153,102,255,255},
                    true, false, true, false, 2, 0, "Hello!", ""},
            {SAY_TEXT, "looks", "Say Hello!", {153,102,255,255},
                    false, false, true, false, 0, 0, "Hello!", ""},
            {THINK_TEXT_FOR_N_SECONDS, "looks", "Think Hmm... for 2 secs", {153,102,255,255},
                    true, false, true, false, 2, 0, "Hmm...", ""},
            {THINK_TEXT, "looks", "Think Hmm...", {153,102,255,255},
                    false, false, true, false, 0, 0, "Hmm...", ""},
            {SWITCH_COSTUME, "looks", "Switch costume to 1", {153,102,255,255},
                    true, false, false, false, 1, 0, "", ""},
            {NEXT_COSTUME, "looks", "Next costume", {153,102,255,255},
                    false, false, false, false, 0, 0, "", ""},
            {SWITCH_BACKDROP, "looks", "Switch backdrop to 1", {153,102,255,255},
                    true, false, false, false, 1, 0, "", ""},
            {NEXT_BACKDROP, "looks", "Next backdrop", {153,102,255,255},
                    false, false, false, false, 0, 0, "", ""},
            {CHANGE_SIZE, "looks", "Change size by 10", {153,102,255,255},
                    true, false, false, false, 10, 0, "", ""},
            {SET_SIZE, "looks", "Set size to 100%", {153,102,255,255},
                    true, false, false, false, 100, 0, "", ""},
            {CHANGE_COLOR_EFFECT, "looks", "Change color effect by 25", {153,102,255,255},
                    true, false, false, false, 25, 0, "", ""},
            {SET_COLOR_EFFECT, "looks", "Set color effect to 0", {153,102,255,255},
                    true, false, false, false, 0, 0, "", ""},
            {CLEAR_GRAPHIC_EFFECTS, "looks", "Clear graphic effects", {153,102,255,255},
                    false, false, false, false, 0, 0, "", ""},
            {SHOW, "looks", "Show", {153,102,255,255},
                    false, false, false, false, 0, 0, "", ""},
            {HIDE, "looks", "Hide", {153,102,255,255},
                    false, false, false, false, 0, 0, "", ""}
    };
}

//Engine functions

void executeLooks(Block * myBlock, Sprite * mySprite){
    switch(myBlock->id){
        case SAY_TEXT:
            say(myBlock, mySprite);
            break;
        case SAY_TEXT_FOR_N_SECONDS:
            sayForTime(myBlock, mySprite);
            break;
        case THINK_TEXT:
            think(myBlock, mySprite);
            break;
        case THINK_TEXT_FOR_N_SECONDS:
            thinkForTime(myBlock, mySprite);
            break;
        case SWITCH_COSTUME:
            switchCostume(myBlock, mySprite);
            break;
        case NEXT_COSTUME:
            nextCostume(myBlock, mySprite);
            break;
        case SWITCH_BACKDROP:
            switchBackdrop(myBlock, mySprite);
            break;
        case NEXT_BACKDROP:
            nextBackdrop(myBlock, mySprite);
            break;
        case CHANGE_SIZE:
            changeSize(myBlock, mySprite);
            break;
        case SET_SIZE:
            setSize(myBlock, mySprite);
            break;
        case CHANGE_COLOR_EFFECT:
            changeColorEffect(myBlock, mySprite);
            break;
        case SET_COLOR_EFFECT:
            setColorEffect(myBlock, mySprite);
            break;
        case CLEAR_GRAPHIC_EFFECTS:
            clearGraphicEffects(myBlock, mySprite);
            break;
        case SHOW:
            show(myBlock, mySprite);
            break;
        case HIDE:
            hide(myBlock, mySprite);
            break;
    }
}


void say(Block * myBlock, Sprite * mySprite){
    string text = "Hello!";
    if(!myBlock->text1.empty()) text = myBlock->text1;

    // Show speech bubble; 0 seconds = stays until next say/clear
    if(g_ui) ui_say(g_ui, text, false, 0);
    cout << "[Say] " << text << endl;
}


void sayForTime(Block * myBlock, Sprite * mySprite){
    string text = "Hello!";
    double time = 2;

    if(!myBlock->text1.empty()) text = myBlock->text1;

    if(myBlock->arg1 != nullptr)
        time = evaluate(myBlock->arg1, mySprite);
    else if(myBlock->number1 != -0.01)
        time = myBlock->number1;

    // Show timed speech bubble — does NOT block the render loop
    if(g_ui) ui_say(g_ui, text, false, time);
    cout << "[Say for " << time << "s] " << text << endl;
}


void think(Block * myBlock, Sprite * mySprite){
    string text = "Hmm...";
    if(!myBlock->text1.empty()) text = myBlock->text1;

    if(g_ui) ui_say(g_ui, text, true, 0);
    cout << "[Think] " << text << endl;
}


void thinkForTime(Block * myBlock, Sprite * mySprite){
    string text = "Hmm...";
    double time = 2;

    if(!myBlock->text1.empty()) text = myBlock->text1;

    if(myBlock->arg1 != nullptr)
        time = evaluate(myBlock->arg1, mySprite);
    else if(myBlock->number1 != -0.01)
        time = myBlock->number1;

    if(g_ui) ui_say(g_ui, text, true, time);
    cout << "[Think for " << time << "s] " << text << endl;
}


void switchCostume(Block * myBlock, Sprite * mySprite){
    int next = 1;
    if(myBlock->arg1 != nullptr)
        next = (int)(evaluate(myBlock->arg1, mySprite));
    else if(myBlock->number1 != -0.01)
        next = (int)(myBlock->number1);

    if(next >= 1 && next <= mySprite->numberOfCostumes){
        mySprite->costume = next;
        // Switch the displayed sprite texture
        if(g_ui) ui_set_active_costume(g_ui, next);
    }
}


void nextCostume(Block * myBlock, Sprite * mySprite){
    int next = mySprite->costume + 1;
    if(next > mySprite->numberOfCostumes) next = 1;
    mySprite->costume = next;
    if(g_ui) ui_set_active_costume(g_ui, next);
}


void switchBackdrop(Block * myBlock, Sprite * mySprite){
    int next = 1;
    if(myBlock->arg1 != nullptr)
        next = (int)(evaluate(myBlock->arg1, mySprite));
    else if(myBlock->number1 != -0.01)
        next = (int)(myBlock->number1);

    if(next >= 1 && next <= mySprite->numberOfBackdrops){
        mySprite->backdrop = next;
        if(g_ui) ui_set_active_backdrop(g_ui, next);
    }
}


void nextBackdrop(Block * myBlock, Sprite * mySprite){
    int next = mySprite->backdrop + 1;
    if(next > mySprite->numberOfBackdrops) next = 1;
    mySprite->backdrop = next;
    if(g_ui) ui_set_active_backdrop(g_ui, next);
}


void changeSize(Block * myBlock, Sprite * mySprite){
    double delta = 10;
    if(myBlock->arg1 != nullptr)
        delta = evaluate(myBlock->arg1, mySprite);
    else if(myBlock->number1 != -0.01)
        delta = myBlock->number1;

    mySprite->size += delta;
    if(g_ui) ui_set_sprite_size(g_ui, mySprite->size);
}


void setSize(Block * myBlock, Sprite * mySprite){
    double next = 100;
    if(myBlock->arg1 != nullptr)
        next = evaluate(myBlock->arg1, mySprite);
    else if(myBlock->number1 != -0.01)
        next = myBlock->number1;

    mySprite->size = next;
    if(g_ui) ui_set_sprite_size(g_ui, next);
}


void changeColorEffect(Block * myBlock, Sprite * mySprite){
    double delta = 25;
    if(myBlock->arg1 != nullptr)
        delta = evaluate(myBlock->arg1, mySprite);
    else if(myBlock->number1 != -0.01)
        delta = myBlock->number1;

    if(g_ui) ui_change_color_effect(g_ui, delta);
}


void setColorEffect(Block * myBlock, Sprite * mySprite){
    double val = 0;
    if(myBlock->arg1 != nullptr)
        val = evaluate(myBlock->arg1, mySprite);
    else if(myBlock->number1 != -0.01)
        val = myBlock->number1;

    if(g_ui) ui_set_color_effect(g_ui, val);
}


void clearGraphicEffects(Block * myBlock, Sprite * mySprite){
    if(g_ui) ui_clear_color_effect(g_ui);
}


void show(Block * myBlock, Sprite * mySprite){
    mySprite->isVisible = true;
    if(g_ui) ui_set_sprite_visible(g_ui, true);
}


void hide(Block * myBlock, Sprite * mySprite){
    mySprite->isVisible = false;
    if(g_ui) ui_set_sprite_visible(g_ui, false);
}
