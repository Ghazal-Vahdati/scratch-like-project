#include "blocks_common.h"
#include "engine.h"
#include "ui.h"
#include <cmath>
#include <iostream>
#include <SDL2/SDL.h>

extern UI* g_ui;

std::vector<BlockData> getSensingBlocks() {
    return {
            {TOUCHING_MOUSE_POINTER, "sensing", "Touching mouse-pointer?", {92, 177, 214, 255},
             false, false, false, false, 0, 0, "", ""},
            {TOUCHING_EDGE, "sensing", "Touching edge?", {92, 177, 214, 255},
             false, false, false, false, 0, 0, "", ""},
            {TOUCHING_SPRITE, "sensing", "Touching sprite?", {92, 177, 214, 255},
             false, false, true, false, 0, 0, "", ""},
            {DISTANCE_TO_MOUSE_POINTER, "sensing", "Distance to mouse-pointer", {92, 177, 214, 255},
             false, false, false, false, 0, 0, "", ""},
            {DISTANCE_TO_SPRITE, "sensing", "Distance to sprite", {92, 177, 214, 255},
             false, false, true, false, 0, 0, "", ""}
    };
}

void executeSensing(Block* myBlock, Sprite* mySprite) {
    // Sensing blocks are mostly used as reporter values inside evaluate()
    // Direct execution just logs the check
    switch (myBlock->id) {
        case TOUCHING_MOUSE_POINTER:
        case TOUCHING_EDGE:
        case TOUCHING_SPRITE:
        case DISTANCE_TO_MOUSE_POINTER:
        case DISTANCE_TO_SPRITE:
            logEvent("SENSING", "check", "block=" + std::to_string(myBlock->id));
            break;
    }
}

// These are called from evaluate() in operators_blocks.cpp
double sensing_touchingMousePointer(Sprite* mySprite) {
    if (!g_ui) return 0;
    int mx, my;
    SDL_GetMouseState(&mx, &my);
    SDL_Rect sr = ui_get_sprite_rect(g_ui);
    bool touching = (mx >= sr.x && mx <= sr.x + sr.w &&
                     my >= sr.y && my <= sr.y + sr.h);
    return touching ? 1.0 : 0.0;
}

double sensing_touchingEdge(Sprite* mySprite) {
    if (!g_ui) return 0;
    int halfW = g_ui->stagePanel.w / 2;
    int halfH = g_ui->stagePanel.h / 2;
    bool onEdge = (mySprite->x <= -halfW || mySprite->x >= halfW ||
                   mySprite->y <= -halfH || mySprite->y >= halfH);
    return onEdge ? 1.0 : 0.0;
}

double sensing_distanceToMouse(Sprite* mySprite) {
    if (!g_ui) return 0;
    int mx, my;
    SDL_GetMouseState(&mx, &my);
    SDL_Point stagePos = ui_screen_to_stage(g_ui, mx, my);
    double dx = mySprite->x - stagePos.x;
    double dy = mySprite->y - stagePos.y;
    return sqrt(dx * dx + dy * dy);
}
