#include "blocks_common.h"
#include "engine.h"

//UI blocks
std::vector<BlockData> getVariablesBlocks() {
    return {
            {MAKE_VARIABLE_INT, "variables", "Make variable int", {255,140,26,255},
                    false, false, true, false, 0, 0, "variable", ""},
            {MAKE_VARIABLE_STRING, "variables", "Make variable string", {255,140,26,255},
                    false, false, true, false, 0, 0, "variable", ""},
            {SET_VARIABLE, "variables", "Set variable to 0", {255,140,26,255},
                    true, false, true, false, 0, 0, "variable", ""},
            {CHANGE_VARIABLE, "variables", "Change variable by 1", {255,140,26,255},
                    true, false, true, false, 1, 0, "variable", ""}
    };
}

//Engine functions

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
        case MAKE_VARIABLE_INT:
        case MAKE_VARIABLE_STRING:
            makeVariable(myBlock, mySprite);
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
    } else{
        delta=myBlock->number1;
    }

    if(mySprite->spriteVariables.count(varName)){
        myVariable& var=mySprite->spriteVariables.at(varName);

        if(!var.isString){
            var.numValue += delta;
        } else{
            var.isString=false;
            var.numValue=delta;
        }
    } else{
        mySprite->spriteVariables[varName].numValue=delta;
    }
}