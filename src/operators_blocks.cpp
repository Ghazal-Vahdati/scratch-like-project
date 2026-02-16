//
// Created by ofogh on 2/16/2026.
//

#include "engine.h"

void executeOperators(Block * myBlock, Sprite * mySprite){
    switch(mySprite->id){
        case PLUS:
            op_plus(myBlock, mySprite);
            break;
        case MINUS:
            op_minus(myBlock, mySprite);
            break;
        case MULTIPLY:
            op_multiply(myBlock, mySprite);
            break;
        case DIVIDE:
            op_divide(myBlock, mySprite);
            break;
        case GREATER_THAN:
            op_greater_than(myBlock, mySprite);
            break;
        case SMALLER_THAN:
            op_smaller_than(myBlock, mySprite);
            break;
        case EQUALS:
            op_equals(myBlock, mySprite);
            break;
        case AND:
            op_and(myBlock, mySprite);
            break;
        case OR:
            op_or(myBlock, mySprite);
            break;
        case NOT:
            op_not(myBlock, mySprite);
            break;
    }
}


double op_plus(Block * myBlock, Sprite * mySprite){
    double result;
    result=(myBlock->number1)+(myBlock->number2);
    return result;
}


double op_minus(Block * myBlock, Sprite * mySprite){
    double result;
    result=(myBlock->number1)-(myBlock->number2);
    return result;
}


double op_multiply(Block * myBlock, Sprite * mySprite) {
    double result;
    result=(myBlock->number1)*(myBlock->number2);
    return result;
}


double op_divide(Block * myBlock, Sprite * mySprite){
    double result;
    result=(myBlock->number1)/(myBlock->number2);
    return result;
}


bool op_greater_than(Block * myBlock, Sprite * mySprite){

}


bool op_smaller_than(Block * myBlock, Sprite * mySprite){

}


bool op_equals(Block * myBlock, Sprite * mySprite){

}


bool op_and(Block * myBlock, Sprite * mySprite){

}


bool op_or(Block * myBlock, Sprite * mySprite){

}


bool op_not(Block * myBlock, Sprite * mySprite){

}