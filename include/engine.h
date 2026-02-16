//
// Created by ofogh on 2/16/2026.
//

#ifndef SCRATCH_LIKE_PROJECT_ENGINE_H
#define SCRATCH_LIKE_PROJECT_ENGINE_H


#include <iostream>
#include "structures.h"


void executeBlocks(Block * firstBlock, Sprite * mySprite);


void executeMotion(Block * myBlock, Sprite * mySprite);
void moveSteps(Block * myBlock, Sprite * mySprite);
void turnRight(Block * myBlock, Sprite * mySprite);
void turnLeft(Block * myBlock, Sprite * mySprite);
void goTo(Block * myBlock, Sprite * mySprite);


void executeLooks(Block * myBlock, Sprite * mySprite);
void executeSound(Block * myBlock, Sprite * mySprite);
void executeEvents(Block * myBlock, Sprite * mySprite);
void executeControl(Block * myBlock, Sprite * mySprite);
void executeSensing(Block * myBlock, Sprite * mySprite);
void executeOperators(Block * myBlock, Sprite * mySprite);
void executeVariables(Block * myBlock, Sprite * mySprite);
void executeMyBlocks(Block * myBlock, Sprite * mySprite);

#endif //SCRATCH_LIKE_PROJECT_ENGINE_H
