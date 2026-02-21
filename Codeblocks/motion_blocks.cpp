#include "blocks_common.h"
#include "engine.h"
#include <cmath>
#include <cstdlib>

//UI blocks
std::vector<BlockData> getMotionBlocks() {
    return {
            {MOVE_N_STEPS, "motion", "Move 10 steps", {76,151,255,255},
                    true, false, false, false, 10, 0, "", ""},
            {MOVE_TURN_RIGHT, "motion", "Turn right 15 degrees", {76,151,255,255},
                    true, false, false, false, 15, 0, "", ""},
            {MOVE_TURN_LEFT, "motion", "Turn left 15 degrees", {76,151,255,255},
                    true, false, false, false, 15, 0, "", ""},
            {POINT_IN_DIRECTION, "motion", "Point in direction 90", {76,151,255,255},
                    true, false, false, false, 90, 0, "", ""},
            {MOVE_GO_TO, "motion", "Go to x:0 y:0", {76,151,255,255},
                    true, true, false, false, 0, 0, "", ""},
            {GO_TO_MOUSE_POSITION, "motion", "Go to mouse", {76,151,255,255},
                    false, false, false, false, 0, 0, "", ""},
            {GO_TO_RANDOM_POSITION, "motion", "Go to random position", {76,151,255,255},
                    false, false, false, false, 0, 0, "", ""},
            {CHANGE_X, "motion", "Change x by 10", {76,151,255,255},
                    true, false, false, false, 10, 0, "", ""},
            {CHANGE_Y, "motion", "Change y by 10", {76,151,255,255},
                    true, false, false, false, 10, 0, "", ""},
            {CLAMP_TO_SCREEN, "motion", "If on edge, bounce", {76,151,255,255},
                    false, false, false, false, 0, 0, "", ""},
            {SET_X, "motion", "Set x to 0", {76,151,255,255},
             true, false, false, false, 0, 0, "", ""},
            {SET_Y, "motion", "Set y to 0", {76,151,255,255},
             true, false, false, false, 0, 0, "", ""}
    };


}

// ── Engine functions ─────────────────────────────────────────────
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
        case CHANGE_X:
            changeX(myBlock, mySprite);
            break;
        case SET_X:
            setX(myBlock, mySprite);
            break;
        case CHANGE_Y:
            changeY(myBlock, mySprite);
            break;
        case SET_Y:
            setY(myBlock, mySprite);
            break;
        case POINT_IN_DIRECTION:
            pointInDirection(myBlock, mySprite);
            break;
        case GO_TO_RANDOM_POSITION:
            goToRandomPosition(myBlock, mySprite);
            break;
        case GO_TO_MOUSE_POSITION:
            goToMousePosition(myBlock, mySprite);
            break;
    }
}


void moveSteps(Block * myBlock, Sprite * mySprite){
    double step=10.0;
    if(myBlock->arg1!=nullptr){
        step=evaluate(myBlock->arg1, mySprite);
    } else if(myBlock->number1!=-0.01){
        step=myBlock->number1;
    }

    mySprite->x+=step*cos(mySprite->direction);
    mySprite->y-=step*sin(mySprite->direction);
    logEvent("MOTION", "MOVE_STEPS",
             "x=" + std::to_string(mySprite->x) +
             " y=" + std::to_string(mySprite->y));
}


void turnRight(Block * myBlock, Sprite * mySprite){
    double delta=15.0;
    if(myBlock->arg1!=nullptr){
        delta=evaluate(myBlock->arg1, mySprite);
    } else if(myBlock->number1!=-0.01){
        delta=myBlock->number1;
    }

    mySprite->direction-=delta*M_PI/180.0;
    //clockwise->minus
}


void turnLeft(Block * myBlock, Sprite * mySprite){
    double delta=15.0;
    if(myBlock->arg1!=nullptr){
        delta=evaluate(myBlock->arg1, mySprite);;
    } else if(myBlock->number1!=-0.01){
        delta=myBlock->number1;
    }

    mySprite->direction+=delta*M_PI/180.0;
    //counterclockwise->plus
}


void goTo(Block * myBlock, Sprite * mySprite){
    double position_x=20, position_y=20;
    if(myBlock->arg1!=nullptr){
        position_x=evaluate(myBlock->arg1, mySprite);
    } else if(myBlock->number1!=-0.01){
        position_x=myBlock->number1;
    }
    mySprite->x=position_x;

    if(myBlock->arg2!=nullptr){
        position_y=evaluate(myBlock->arg2, mySprite);
    } else if(myBlock->number2!=-0.01){
        position_y=myBlock->number2;
    }
    mySprite->y=position_y;
}


void changeX(Block * myBlock, Sprite * mySprite){
    double delta=10.0;
    if(myBlock->arg1!=nullptr){
        delta=evaluate(myBlock->arg1, mySprite);
    } else if(myBlock->number1!=-0.01){
        delta=myBlock->number1;
    }

    mySprite->x+=delta;
}


void setX(Block * myBlock, Sprite * mySprite){
    double position_x=20.0;
    if(myBlock->arg1!=nullptr){
        position_x=evaluate(myBlock->arg1, mySprite);
    } else if(myBlock->number1!=-0.01){
        position_x=myBlock->number1;
    }

    mySprite->x=position_x;
}


void changeY(Block * myBlock, Sprite * mySprite){
    double delta=10.0;
    if(myBlock->arg1!=nullptr){
        delta=evaluate(myBlock->arg1, mySprite);
    } else if(myBlock->number1!=-0.01){
        delta=myBlock->number1;
    }

    mySprite->y-=delta;
}


void setY(Block * myBlock, Sprite * mySprite){
    double position_y=20.0;
    if(myBlock->arg1!=nullptr){
        position_y=evaluate(myBlock->arg1, mySprite);;
    } else if(myBlock->number1!=-0.01){
        position_y=myBlock->number1;
    }

    mySprite->y=position_y;
}


void pointInDirection(Block * myBlock, Sprite * mySprite){
    double angle=90.0;
    if(myBlock->arg1!=nullptr){
        angle=evaluate(myBlock->arg1, mySprite);;
    } else if(myBlock->number1!=-0.01){
        angle=myBlock->number1;
    }

    mySprite->direction=angle*M_PI/180.0;
}


void goToRandomPosition(Block * myBlock, Sprite * mySprite){

}


void goToMousePosition(Block * myBlock, Sprite * mySprite){

}