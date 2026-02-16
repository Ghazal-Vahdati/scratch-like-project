//
// Created by ofogh on 2/16/2026.
//
#include <iostream>
#include <cmath>
#include <cstdlib>
#include "engine.h"

void executeMotion(Block * myBlock, Sprite * mySprite){
    switch(myBlock->id){
        case MOVE_N_STEPS:
            moveSteps(myBlock, mySprite);
            break;
        case MOVE_TURN_RIGHT:
            turnRight(myBlock, mySprite);
            break;
        case MOVE_TURN_LEFT:
            turnLeft(myBlock, mySprite);
            break;
        case MOVE_GO_TO:
            goTo(myBlock, mySprite);
            break;
    }
}


void moveSteps(Block * myBlock, Sprite * mySprite){
    double step=10.0;
    if(myBlock->arg1!=nullptr){
        //for now:
        step=myBlock->arg1->number1;
    } else if(myBlock->number1!=-0.01){
        step=myBlock->number1;
    }
    mySprite->x+=step*cos(mySprite->direction);
    mySprite->y-=step*sin(mySprite->direction);
}


void turnRight(Block * myBlock, Sprite * mySprite){
    double angle=15.0;
    if(myBlock->arg1!=nullptr){
        //for now:
        angle=myBlock->arg1->number1;
    } else if(myBlock->number1!=-0.01){
        angle=myBlock->number1;
    }
    mySprite->direction-=angle*M_PI/180.0;
    //clockwise->minus
}


void turnLeft(Block * myBlock, Sprite * mySprite){
    double angle=15.0;
    if(myBlock->arg1!=nullptr){
        //for now:
        angle=myBlock->arg1->number1;
    } else if(myBlock->number1!=-0.01){
        angle=myBlock->number1;
    }
    mySprite->direction+=angle*M_PI/180.0;
    //counterclockwise->plus
}


void goTo(Block * myBlock, Sprite * mySprite){
    double position_x=20, position_y=20;
    if(myBlock->arg1!=nullptr){
        //for now:
        position_x=myBlock->arg1->number1;
    } else if(myBlock->number1!=-0.01){
        position_x=myBlock->number1;
    }
    mySprite->x=position_x;

    if(myBlock->arg2!=nullptr){
        //for now:
        position_y=myBlock->arg2->number1;
    } else if(myBlock->number2!=-0.01){
        position_y=myBlock->number2;
    }
    mySprite->y=position_y;
}