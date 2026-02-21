#ifndef SCRATCH_LIKE_PROJECT_STRUCTURES_H
#define SCRATCH_LIKE_PROJECT_STRUCTURES_H

#include <iostream>
#include <map>
#include <string>
#include <vector>
#include "sound/SoundManager.h"
using namespace std;

//Block ID constants
const int MOTION=100;
const int MOVE_N_STEPS=101;
const int MOVE_TURN_RIGHT=102;
const int MOVE_TURN_LEFT=103;
const int MOVE_GO_TO=104;
const int CHANGE_X=105;
const int CHANGE_Y=106;
const int POINT_IN_DIRECTION=107;
const int GO_TO_RANDOM_POSITION=108;
const int GO_TO_MOUSE_POSITION=109;
const int CLAMP_TO_SCREEN=110;
const int SET_X=111;
const int SET_Y=112;

const int LOOKS=200;
const int SAY_TEXT=201;
const int SAY_TEXT_FOR_N_SECONDS=202;
const int THINK_TEXT=203;
const int THINK_TEXT_FOR_N_SECONDS=204;
const int SWITCH_COSTUME=205;
const int NEXT_COSTUME=206;
const int SWITCH_BACKDROP=207;
const int NEXT_BACKDROP=208;
const int CHANGE_SIZE=209;
const int SET_SIZE=210;
const int CHANGE_COLOR_EFFECT=211;
const int SET_COLOR_EFFECT=212;
const int CLEAR_GRAPHIC_EFFECTS=213;
const int SHOW=214;
const int HIDE=215;

const int SOUND=300;
const int START_SOUND=301;
const int PLAY_SOUND_UNTIL_DONE=302;
const int CLEAR_SOUND_EFFECT=303;
const int CHANGE_VOLUME_BY=304;
const int SET_VOLUME=305;

const int EVENTS=400;
const int WHEN_FLAG_CLICKED=401;
const int WHEN_KEY_CLICKED=402;
const int WHEN_SPRITE_CLICKED=403;
const int BROADCAST=404;

const int CONTROL=500;
const int WAIT=501;
const int REPEAT=502;
const int FOREVER=503;
const int IF_THEN=504;
const int IF_THEN_ELSE=505;
const int WAIT_UNTIL=506;
const int REPEAT_UNTIL=507;
const int STOP_ALL=508;

const int SENSING=600;
const int TOUCHING_MOUSE_POINTER=601;
const int TOUCHING_EDGE=602;
const int TOUCHING_SPRITE=603;
const int TOUCHING_COLOR=604;
const int COLOR_TOUCHING_COLOR=605;
const int DISTANCE_TO_MOUSE_POINTER=606;
const int DISTANCE_TO_SPRITE=607;

const int OPERATORS=700;
const int PLUS=701;
const int MINUS=702;
const int MULTIPLY=703;
const int DIVIDE=704;
const int GREATER_THAN=705;
const int SMALLER_THAN=706;
const int EQUALS=707;
const int AND=708;
const int OR=709;
const int NOT=710;
const int LENGTH_OF=711;
const int LETTER_N_OF=712;
const int JOIN=713;
const int ABSOLUTE=714;
const int SQUARE_ROOT=715;
const int FLOOR_VALUE=716;
const int CEIL_VALUE=717;
const int SINE=718;
const int COSINE=719;
const int REMAINDER=720;

const int VARIABLES=800;
const int MAKE_VARIABLE=800;
const int MAKE_VARIABLE_INT=801;
const int MAKE_VARIABLE_STRING=802;
const int SET_VARIABLE=803;
const int CHANGE_VARIABLE=804;
const int MY_VARIABLE=805;

// Variable struct
struct myVariable {
    double numValue = 0;
    string strValue = "";
    bool isString = false;
};

// Block struct
struct Block {
    int id;
    int category;

    double number1 = -0.01;
    double number2 = -0.01;
    string text1 = "";
    string text2 = "";

    struct Block* arg1 = nullptr;
    struct Block* arg2 = nullptr;

    struct Block* next = nullptr;
    struct Block* substack = nullptr;
    struct Block* substack2 = nullptr;

    int beginIndex = 0;
    int EndIndex = 0;
};

// Sprite struct
struct Sprite {
    int id;
    string name;
    double x = 0, y = 0;
    double direction = 0;
    double size = 100;
    bool isVisible = true;
    SoundManager soundManager;

    int costume = 1;
    int numberOfCostumes = 1;
    int backdrop = 1;
    int numberOfBackdrops = 1;

    map<string, myVariable> spriteVariables;

    struct Block* firstBlock = nullptr;
};

#endif