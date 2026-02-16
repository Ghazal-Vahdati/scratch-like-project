//
// Created by ofogh on 2/16/2026.
//

#ifndef SCRATCH_LIKE_PROJECT_ENGINE_H
#define SCRATCH_LIKE_PROJECT_ENGINE_H


#include <iostream>
#include "structures.h"


void executeBlocks(Block * firstBlock, Sprite * mySprite);
void executeMotion(Block * firstBlock, Sprite * mySprite);
void executeLooks(Block * firstBlock, Sprite * mySprite);
void executeSound(Block * firstBlock, Sprite * mySprite);
void executeEvents(Block * firstBlock, Sprite * mySprite);
void executeControl(Block * firstBlock, Sprite * mySprite);
void executeSensing(Block * firstBlock, Sprite * mySprite);
void executeOperators(Block * firstBlock, Sprite * mySprite);
void executeVariables(Block * firstBlock, Sprite * mySprite);
void executeMyBlocks(Block * firstBlock, Sprite * mySprite);

#endif //SCRATCH_LIKE_PROJECT_ENGINE_H
