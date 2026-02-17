//
// Created by ofogh on 2/16/2026.
//

#include "engine.h"

double evaluate(Block * myBlock, Sprite * mySprite){
    if(myBlock== nullptr){
        return 0;
    }
    switch(myBlock->id){
        case PLUS:
            return op_plus(myBlock, mySprite);
        case MINUS:
            return op_minus(myBlock, mySprite);
        case MULTIPLY:
            return op_multiply(myBlock, mySprite);
        case DIVIDE:
            return op_divide(myBlock, mySprite);
        case GREATER_THAN:
            return op_greater_than(myBlock, mySprite);
        case SMALLER_THAN:
            return op_smaller_than(myBlock, mySprite);
        case EQUALS:
            return op_equals(myBlock, mySprite);
        case AND:
            return op_and(myBlock, mySprite);
        case OR:
            return op_or(myBlock, mySprite);
        case NOT:
            return op_not(myBlock, mySprite);
        default:
            return myBlock->number1;
    }
}


double op_plus(Block * myBlock, Sprite * mySprite){
    return evaluate(myBlock->arg1, mySprite)+evaluate(myBlock->arg2, mySprite);
}


double op_minus(Block * myBlock, Sprite * mySprite){
    return evaluate(myBlock->arg1, mySprite)-evaluate(myBlock->arg2, mySprite);
}


double op_multiply(Block * myBlock, Sprite * mySprite) {
    return evaluate(myBlock->arg1, mySprite)*evaluate(myBlock->arg2, mySprite);
}


double op_divide(Block * myBlock, Sprite * mySprite){
    //for now:
    return evaluate(myBlock->arg1, mySprite)/evaluate(myBlock->arg2, mySprite);
}


double op_greater_than(Block * myBlock, Sprite * mySprite){
    return evaluate(myBlock->arg1, mySprite)>evaluate(myBlock->arg2, mySprite);
}


double op_smaller_than(Block * myBlock, Sprite * mySprite){
    return evaluate(myBlock->arg1, mySprite)<evaluate(myBlock->arg2, mySprite);
}


double op_equals(Block * myBlock, Sprite * mySprite){
    //for now:
    return evaluate(myBlock->arg1, mySprite)==evaluate(myBlock->arg2, mySprite);
}


double op_and(Block * myBlock, Sprite * mySprite){
    bool left=(evaluate(myBlock->arg1, mySprite)!=0);
    bool right=(evaluate(myBlock->arg2, mySprite)!=0);
    double result=(left && right)?1.0:0.0;
    return result;
}


double op_or(Block * myBlock, Sprite * mySprite){
    bool left=(evaluate(myBlock->arg1, mySprite)!=0);
    bool right=(evaluate(myBlock->arg2, mySprite)!=0);
    double result=(left || right)?1.0:0.0;
    return result;
}


double op_not(Block * myBlock, Sprite * mySprite){
    return (evaluate(myBlock->arg1, mySprite)==0.0)?1.0:0.0;
}