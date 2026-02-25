#ifndef SCRATCH_LIKE_PROJECT_ENGINE_H
#define SCRATCH_LIKE_PROJECT_ENGINE_H

#include <iostream>
#include <vector>
#include <string>
#include <SDL2/SDL.h>
#include "structures.h"

// Forward declare UI so engine functions can drive speech bubbles / costume changes
struct UI;
extern UI* g_ui;

// Global execution control flags
extern bool g_isRunning;       // set false by Stop All block
extern bool g_isPaused;        // set true/false by Pause/Resume button

// Global broadcast queue (populated by Broadcast block, consumed by main loop)
extern std::vector<std::string> g_broadcastQueue;

// Global key state (set by main loop so sensing blocks can query it)
extern const Uint8* g_keyboardState;

// ── Core execution ───────────────────────────────────────────────────────────
void executeBlocks(Block* firstBlock, Sprite* mySprite);
void executeMotion(Block* myBlock, Sprite* mySprite);
void executeLooks(Block* myBlock, Sprite* mySprite);
void executeSound(Block* myBlock, Sprite* mySprite);
void executeEvents(Block* myBlock, Sprite* mySprite);
void executeControl(Block* myBlock, Sprite* mySprite);
void executeSensing(Block* myBlock, Sprite* mySprite);
void executeOperators(Block* myBlock, Sprite* mySprite);
void executeVariables(Block* myBlock, Sprite* mySprite);
void executeMyBlocks(Block* myBlock, Sprite* mySprite);

double evaluate(Block* myBlock, Sprite* mySprite);
std::string evaluateString(Block* myBlock, Sprite* mySprite);

// ── Motion ───────────────────────────────────────────────────────────────────
void moveSteps(Block* myBlock, Sprite* mySprite);
void turnRight(Block* myBlock, Sprite* mySprite);
void turnLeft(Block* myBlock, Sprite* mySprite);
void goTo(Block* myBlock, Sprite* mySprite);
void changeX(Block* myBlock, Sprite* mySprite);
void setX(Block* myBlock, Sprite* mySprite);
void changeY(Block* myBlock, Sprite* mySprite);
void setY(Block* myBlock, Sprite* mySprite);
void pointInDirection(Block* myBlock, Sprite* mySprite);
void goToRandomPosition(Block* myBlock, Sprite* mySprite);
void goToMousePosition(Block* myBlock, Sprite* mySprite);
void clampToScreen(Block* myBlock, Sprite* mySprite);

// ── Looks ────────────────────────────────────────────────────────────────────
void say(Block* myBlock, Sprite* mySprite);
void sayForTime(Block* myBlock, Sprite* mySprite);
void think(Block* myBlock, Sprite* mySprite);
void thinkForTime(Block* myBlock, Sprite* mySprite);
void switchCostume(Block* myBlock, Sprite* mySprite);
void nextCostume(Block* myBlock, Sprite* mySprite);
void switchBackdrop(Block* myBlock, Sprite* mySprite);
void nextBackdrop(Block* myBlock, Sprite* mySprite);
void changeSize(Block* myBlock, Sprite* mySprite);
void setSize(Block* myBlock, Sprite* mySprite);
void changeColorEffect(Block* myBlock, Sprite* mySprite);
void setColorEffect(Block* myBlock, Sprite* mySprite);
void clearGraphicEffects(Block* myBlock, Sprite* mySprite);
void show(Block* myBlock, Sprite* mySprite);
void hide(Block* myBlock, Sprite* mySprite);

// ── Sound ────────────────────────────────────────────────────────────────────
void executeStartSound(Block* myBlock, Sprite* mySprite);
void executePlaySoundUntilDone(Block* myBlock, Sprite* mySprite);
void executeClearSoundEffect(Block* myBlock, Sprite* mySprite);
void executeChangeVolume(Block* myBlock, Sprite* mySprite);
void executeSetVolume(Block* myBlock, Sprite* mySprite);

// ── Control ──────────────────────────────────────────────────────────────────
void wait(Block* myBlock, Sprite* mySprite);
void repeat(Block* myBlock, Sprite* mySprite);
void forever(Block* myBlock, Sprite* mySprite);
void if_then(Block* myBlock, Sprite* mySprite);
void if_then_else(Block* myBlock, Sprite* mySprite);
void wait_until(Block* myBlock, Sprite* mySprite);
void repeat_until(Block* myBlock, Sprite* mySprite);
void stop_all(Block* myBlock, Sprite* mySprite);

// ── Events ───────────────────────────────────────────────────────────────────
void whenFlagClicked(Block* myBlock, Sprite* mySprite);
void whenKeyClicked(Block* myBlock, Sprite* mySprite);
void whenSpriteClicked(Block* myBlock, Sprite* mySprite);
void executeBroadcast(Block* myBlock, Sprite* mySprite);

// ── Sensing (reporters, called from evaluate) ────────────────────────────────
double sensing_touchingMousePointer(Sprite* mySprite);
double sensing_touchingEdge(Sprite* mySprite);
double sensing_distanceToMouse(Sprite* mySprite);

// ── Operators ────────────────────────────────────────────────────────────────
double op_plus(Block* myBlock, Sprite* mySprite);
double op_minus(Block* myBlock, Sprite* mySprite);
double op_multiply(Block* myBlock, Sprite* mySprite);
double op_divide(Block* myBlock, Sprite* mySprite);
double op_greaterThan(Block* myBlock, Sprite* mySprite);
double op_smallerThan(Block* myBlock, Sprite* mySprite);
double op_equals(Block* myBlock, Sprite* mySprite);
double op_and(Block* myBlock, Sprite* mySprite);
double op_or(Block* myBlock, Sprite* mySprite);
double op_not(Block* myBlock, Sprite* mySprite);
double op_absolute(Block* myBlock, Sprite* mySprite);
double op_squareRoot(Block* myBlock, Sprite* mySprite);
double op_floorValue(Block* myBlock, Sprite* mySprite);
double op_ceilValue(Block* myBlock, Sprite* mySprite);
double op_sine(Block* myBlock, Sprite* mySprite);
double op_cosine(Block* myBlock, Sprite* mySprite);
double op_remainder(Block* myBlock, Sprite* mySprite);

// ── Variables ────────────────────────────────────────────────────────────────
void makeVariable(Block* myBlock, Sprite* mySprite);
void setVariable(Block* myBlock, Sprite* mySprite);
void changeVariable(Block* myBlock, Sprite* mySprite);

// ── Logging ──────────────────────────────────────────────────────────────────
void logEvent(const std::string& category, const std::string& action, const std::string& data);

#endif
