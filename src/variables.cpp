//
// Created by ofogh on 2/17/2026.
//


#include "engine.h"
void executeVariables(Block * myBlock, Sprite * mySprite){
    switch(myBlock->id){
        case MAKE_VARIABLE:
            makeVariable(myBlock, mySprite);
            break;
        case SET_VARIABLE:
            setVariable(myBlock, mySprite);
            break;
        case CHANGE_VARIABLE:
            changeVariable(myBlock, mySprite);
            break;
    }
}
void makeVariable(Block * myBlock, Sprite * mySprite){

}
void setVariable(Block * myBlock, Sprite * mySprite){

}
void changeVariable(Block * myBlock, Sprite * mySprite){
    
}