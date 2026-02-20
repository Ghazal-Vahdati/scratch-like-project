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
    string varName=myBlock->text1;
    myVariable newVar;
    newVar.numValue=0;
    newVar.strValue="";
    mySprite->spriteVariables[varName]=newVar;
}


void setVariable(Block * myBlock, Sprite * mySprite){
    string varName=myBlock->text1;
    myVariable newVar;
    if(!myBlock->text2.empty()){
        newVar.isString=true;
        newVar.strValue=myBlock->text2;
        newVar.numValue=0;
    } else{
        newVar.isString=false;
        if(myBlock->arg1!=nullptr){
            newVar.numValue=evaluate(myBlock->arg1, mySprite);
        } else{
            newVar.numValue=myBlock->number1;
        }
    }
    mySprite->spriteVariables[varName]=newVar;
}


void changeVariable(Block * myBlock, Sprite * mySprite){
    string varName=myBlock->text1;
    double delta=0;

    if(myBlock->arg1!=nullptr){
        delta=evaluate(myBlock->arg1, mySprite);
    } else {
        delta=myBlock->number1;
    }

    if(mySprite->spriteVariables.count(varName)){
        if(!mySprite->spriteVariables.at(varName).isString){
            mySprite->spriteVariables.at(varName).numValue+=delta;
        }
        else{
            mySprite->spriteVariables.at(varName).isString = false;
            mySprite->spriteVariables.at(varName).numValue = delta;
        }
    }
    else {
        mySprite->spriteVariables[varName].isString=false;
        mySprite->spriteVariables[varName].numValue=delta;
    }
}
