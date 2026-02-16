//
// Created by ofogh on 2/16/2026.
//


#include "engine.h"
void executeBlocks(Block * firstBlock, Sprite * mySprite)
{
    Block * current=firstBlock;
    while(current!=nullptr){
        switch(current->category){
            case MOTION:
                executeMotion(current, mySprite);
                break;
            case LOOKS:
                executeLooks(current, mySprite);
                break;
            case SOUND:
                executeSound(current, mySprite);
                break;
            case EVENTS:
                executeEvents(current, mySprite);
                break;
            case CONTROL:
                executeControl(current, mySprite);
                break;
            case SENSING:
                executeSensing(current, mySprite);
                break;
            case OPERATORS:
                executeOperators(current, mySprite);
                break;
            case VARIABLES:
                executeVariables(current, mySprite);
                break;
            case 900:
                executeMyBlocks(current, mySprite);
                break;
        }
        current=current->next;
    }
}

void executeMotion(Block * firstBlock, Sprite * mySprite){

}
void executeLooks(Block * firstBlock, Sprite * mySprite){

}
void executeSound(Block * firstBlock, Sprite * mySprite){

}
void executeEvents(Block * firstBlock, Sprite * mySprite){

}
void executeControl(Block * firstBlock, Sprite * mySprite){

}
void executeSensing(Block * firstBlock, Sprite * mySprite){

}
void executeOperators(Block * firstBlock, Sprite * mySprite){

}
void executeVariables(Block * firstBlock, Sprite * mySprite){

}
void executeMyBlocks(Block * firstBlock, Sprite * mySprite){
    
}