//
// Created by ofogh on 2/16/2026.
//


#include<cmath>
#include "engine.h"


double evaluate(Block * myBlock, Sprite * mySprite){
    if(myBlock==nullptr){
        return 0;
    }
    switch(myBlock->id){
        case MY_VARIABLE:
            if(!mySprite->spriteVariables[myBlock->text1].isString){
                return mySprite->spriteVariables[myBlock->text1].numValue;
            } else{
                return 0;
            }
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
    double left, right;
    if(myBlock->arg1!=nullptr){
        left=evaluate(myBlock->arg1, mySprite);
    } else{
        left=myBlock->number1;
    }
    if(myBlock->arg2!=nullptr){
        right=evaluate(myBlock->arg2, mySprite);
    } else{
        right=myBlock->number2;
    }
    return left+right;
}


double op_minus(Block * myBlock, Sprite * mySprite){
    double left, right;
    if(myBlock->arg1!=nullptr){
        left=evaluate(myBlock->arg1, mySprite);
    } else{
        left=myBlock->number1;
    }
    if(myBlock->arg2!=nullptr){
        right=evaluate(myBlock->arg2, mySprite);
    } else{
        right=myBlock->number2;
    }
    return left-right;
}


double op_multiply(Block * myBlock, Sprite * mySprite) {
    double left, right;
    if(myBlock->arg1!=nullptr){
        left=evaluate(myBlock->arg1, mySprite);
    } else{
        left=myBlock->number1;
    }
    if(myBlock->arg2!=nullptr){
        right=evaluate(myBlock->arg2, mySprite);
    } else{
        right=myBlock->number2;
    }
    return left*right;
}


double op_divide(Block * myBlock, Sprite * mySprite){
    //for now:
    double left, right;
    if(myBlock->arg1!=nullptr){
        left=evaluate(myBlock->arg1, mySprite);
    } else{
        left=myBlock->number1;
    }
    if(myBlock->arg2!=nullptr){
        right=evaluate(myBlock->arg2, mySprite);
    } else{
        right=myBlock->number2;
    }
    return left/right;
}


double op_greater_than(Block * myBlock, Sprite * mySprite){
    double left, right;
    if(myBlock->arg1!=nullptr){
        left=evaluate(myBlock->arg1, mySprite);
    } else{
        left=myBlock->number1;
    }
    if(myBlock->arg2!=nullptr){
        right=evaluate(myBlock->arg2, mySprite);
    } else{
        right=myBlock->number2;
    }
    return left>right;
}


double op_smaller_than(Block * myBlock, Sprite * mySprite){
    double left, right;
    if(myBlock->arg1!=nullptr){
        left=evaluate(myBlock->arg1, mySprite);
    } else{
        left=myBlock->number1;
    }
    if(myBlock->arg2!=nullptr){
        right=evaluate(myBlock->arg2, mySprite);
    } else{
        right=myBlock->number2;
    }
    return left<right;
}


double op_equals(Block * myBlock, Sprite * mySprite){
    //for now:
    double left, right;
    if(myBlock->arg1!=nullptr){
        left=evaluate(myBlock->arg1, mySprite);
    } else{
        left=myBlock->number1;
    }
    if(myBlock->arg2!=nullptr){
        right=evaluate(myBlock->arg2, mySprite);
    } else{
        right=myBlock->number2;
    }
    return (abs(left-right)<0.00001?1:0);
}


double op_and(Block * myBlock, Sprite * mySprite){
    double left, right;
    if(myBlock->arg1!=nullptr){
        left=evaluate(myBlock->arg1, mySprite);
    } else{
        left=myBlock->number1;
    }
    if(myBlock->arg2!=nullptr){
        right=evaluate(myBlock->arg2, mySprite);
    } else{
        right=myBlock->number2;
    }
    return left&&right;
}


double op_or(Block * myBlock, Sprite * mySprite){
    double left, right;
    if(myBlock->arg1!=nullptr){
        left=evaluate(myBlock->arg1, mySprite);
    } else{
        left=myBlock->number1;
    }
    if(myBlock->arg2!=nullptr){
        right=evaluate(myBlock->arg2, mySprite);
    } else{
        right=myBlock->number2;
    }
    return left||right;
}


double op_not(Block * myBlock, Sprite * mySprite){
    double left;
    if(myBlock->arg1!=nullptr){
        left=evaluate(myBlock->arg1, mySprite);
    } else{
        left=myBlock->number1;
    }
    return !left;
}