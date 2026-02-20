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
void changeX(Block * myBlock, Sprite * mySprite);
void setX(Block * myBlock, Sprite * mySprite);
void changeY(Block * myBlock, Sprite * mySprite);
void setY(Block * myBlock, Sprite * mySprite);
void pointInDirection(Block * myBlock, Sprite * mySprite);
void goToRandomPosition(Block * myBlock, Sprite * mySprite);
void goToMousePosition(Block * myBlock, Sprite * mySprite);


void executeLooks(Block * myBlock, Sprite * mySprite);
void say(Block * myBlock, Sprite * mySprite);
void sayForTime(Block * myBlock, Sprite * mySprite);
void think(Block * myBlock, Sprite * mySprite);
void thinkForTime(Block * myBlock, Sprite * mySprite);
void switchCostume(Block * myBlock, Sprite * mySprite);
void nextCostume(Block * myBlock, Sprite * mySprite);
void switchBackdrop(Block * myBlock, Sprite * mySprite);
void nextBackdrop(Block * myBlock, Sprite * mySprite);
void changeSize(Block * myBlock, Sprite * mySprite);
void setSize(Block * myBlock, Sprite * mySprite);
void changeColorEffect(Block * myBlock, Sprite * mySprite);
void setColorEffect(Block * myBlock, Sprite * mySprite);
void clearGraphicEffects(Block * myBlock, Sprite * mySprite);
void show(Block * myBlock, Sprite * mySprite);
void hide(Block * myBlock, Sprite * mySprite);


void executeSound(Block * myBlock, Sprite * mySprite);


void executeEvents(Block * myBlock, Sprite * mySprite);
void whenFlagClicked(Block * myBlock, Sprite * mySprite);
void whenKeyClicked(Block * myBlock, Sprite * mySprite);
void whenSpriteClicked(Block * myBlock, Sprite * mySprite);


void executeControl(Block * myBlock, Sprite * mySprite);
void wait(Block * myBlock, Sprite * mySprite);
void repeat(Block * myBlock, Sprite * mySprite);
void forever(Block * myBlock, Sprite * mySprite);
void if_then(Block * myBlock, Sprite * mySprite);
void if_then_else(Block * myBlock, Sprite * mySprite);
void wait_until(Block * myBlock, Sprite * mySprite);
void repeat_until(Block * myBlock, Sprite * mySprite);
void stop_all(Block * myBlock, Sprite * mySprite);


void executeSensing(Block * myBlock, Sprite * mySprite);


double evaluate(Block * myBlock, Sprite * mySprite);
double op_plus(Block * myBlock, Sprite * mySprite);
double op_minus(Block * myBlock, Sprite * mySprite);
double op_multiply(Block * myBlock, Sprite * mySprite);
double op_divide(Block * myBlock, Sprite * mySprite);
double op_greaterThan(Block * myBlock, Sprite * mySprite);
double op_smallerThan(Block * myBlock, Sprite * mySprite);
double op_equals(Block * myBlock, Sprite * mySprite);
double op_and(Block * myBlock, Sprite * mySprite);
double op_or(Block * myBlock, Sprite * mySprite);
double op_not(Block * myBlock, Sprite * mySprite);
double op_absolute(Block * myBlock, Sprite * mySprite);
double op_squareRoot(Block * myBlock, Sprite * mySprite);
double op_floorValue(Block * myBlock, Sprite * mySprite);
double op_ceilValue(Block * myBlock, Sprite * mySprite);
double op_sine(Block * myBlock, Sprite * mySprite);
double op_cosine(Block * myBlock, Sprite * mySprite);
double op_remainder(Block * myBlock, Sprite * mySprite);


void executeVariables(Block * myBlock, Sprite * mySprite);
void makeVariable(Block * myBlock, Sprite * mySprite);
void setVariable(Block * myBlock, Sprite * mySprite);
void changeVariable(Block * myBlock, Sprite * mySprite);


void executeMyBlocks(Block * myBlock, Sprite * mySprite);


#endif //SCRATCH_LIKE_PROJECT_ENGINE_H
