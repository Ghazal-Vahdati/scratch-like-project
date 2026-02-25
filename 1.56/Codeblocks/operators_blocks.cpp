#include "blocks_common.h"
#include "engine.h"
#include <cmath>

//UI blocks
std::vector<BlockData> getOperatorsBlocks() {
    return {
            {PLUS, "operators", "() + ()", {89,192,89,255},
                    true, true, false, false, 0, 0, "", ""},
            {MINUS, "operators", "() - ()", {89,192,89,255},
                    true, true, false, false, 0, 0, "", ""},
            {MULTIPLY, "operators", "() * ()", {89,192,89,255},
                    true, true, false, false, 0, 0, "", ""},
            {DIVIDE, "operators", "() / ()", {89,192,89,255},
                    true, true, false, false, 0, 0, "", ""},
            {GREATER_THAN, "operators", "() > ()", {89,192,89,255},
                    true, true, false, false, 0, 0, "", ""},
            {SMALLER_THAN, "operators", "() < ()", {89,192,89,255},
                    true, true, false, false, 0, 0, "", ""},
            {EQUALS, "operators", "() = ()", {89,192,89,255},
                    true, true, false, false, 0, 0, "", ""},
            {AND, "operators", "() and ()", {89,192,89,255},
                    false, false, false, false, 0, 0, "", ""},
            {OR, "operators", "() or ()", {89,192,89,255},
                    false, false, false, false, 0, 0, "", ""},
            {NOT, "operators", "not ()", {89,192,89,255},
                    false, false, false, false, 0, 0, "", ""},
            {JOIN, "operators", "Join hello world", {89,192,89,255},
                    false, false, true, true, 0, 0, "hello", "world"},
            {LETTER_N_OF, "operators", "Letter 1 of world", {89,192,89,255},
                    true, false, true, false, 1, 0, "world", ""},
            {LENGTH_OF, "operators", "Length of world", {89,192,89,255},
                    false, false, true, false, 0, 0, "world", ""},
            {ABSOLUTE, "operators", "Abs of ()", {89,192,89,255},
                    true, false, false, false, 0, 0, "", ""},
            {SQUARE_ROOT, "operators", "Sqrt of ()", {89,192,89,255},
                    true, false, false, false, 0, 0, "", ""},
            {FLOOR_VALUE, "operators", "Floor of ()", {89,192,89,255},
                    true, false, false, false, 0, 0, "", ""},
            {CEIL_VALUE, "operators", "Ceil of ()", {89,192,89,255},
                    true, false, false, false, 0, 0, "", ""},
            {SINE, "operators", "Sin of ()", {89,192,89,255},
                    true, false, false, false, 0, 0, "", ""},
            {COSINE, "operators", "Cos of ()", {89,192,89,255},
                    true, false, false, false, 0, 0, "", ""},
            {REMAINDER, "operators", "() mod ()", {89,192,89,255},
                    true, true, false, false, 0, 0, "", ""}
    };
}

//Engine functions
double evaluate(Block * myBlock, Sprite * mySprite){
    if(myBlock==nullptr){
        return 0;
    }
    switch(myBlock->id){
        case MY_VARIABLE:{
            string varName=myBlock->text1;
            if(mySprite->spriteVariables.count(varName)){
                if(!mySprite->spriteVariables.at(varName).isString){
                    return mySprite->spriteVariables.at(varName).numValue;
                } else{
                    return 0;
                }
            } else{
                return 0;
            }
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
            return op_greaterThan(myBlock, mySprite);
        case SMALLER_THAN:
            return op_smallerThan(myBlock, mySprite);
        case EQUALS:
            return op_equals(myBlock, mySprite);
        case AND:
            return op_and(myBlock, mySprite);
        case OR:
            return op_or(myBlock, mySprite);
        case NOT:
            return op_not(myBlock, mySprite);
        case ABSOLUTE:
            return op_absolute(myBlock, mySprite);
        case SQUARE_ROOT:
            return op_squareRoot(myBlock, mySprite);
        case FLOOR_VALUE:
            return op_floorValue(myBlock, mySprite);
        case CEIL_VALUE:
            return op_ceilValue(myBlock, mySprite);
        case SINE:
            return op_sine(myBlock, mySprite);
        case COSINE:
            return op_cosine(myBlock, mySprite);
        case REMAINDER:
            return op_remainder(myBlock, mySprite);
        case TOUCHING_MOUSE_POINTER:
            return sensing_touchingMousePointer(mySprite);
        case TOUCHING_EDGE:
            return sensing_touchingEdge(mySprite);
        case DISTANCE_TO_MOUSE_POINTER:
            return sensing_distanceToMouse(mySprite);
        // String operators return numeric results where applicable
        case LENGTH_OF: {
            std::string s = myBlock->text1;
            if (myBlock->arg1) s = evaluateString(myBlock->arg1, mySprite);
            return (double)s.size();
        }
        case LETTER_N_OF: {
            // index is 1-based (Scratch convention)
            int idx = (int)myBlock->number1 - 1;
            if (myBlock->arg1) idx = (int)evaluate(myBlock->arg1, mySprite) - 1;
            std::string s = myBlock->text1;
            if (myBlock->arg2) s = evaluateString(myBlock->arg2, mySprite);
            if (idx >= 0 && idx < (int)s.size())
                return (double)s[idx]; // returns char code; used mainly via evaluateString
            return 0;
        }
        case JOIN: {
            // JOIN as a number doesn't make sense; returns 0 (use evaluateString for strings)
            return 0;
        }
        default:
            return myBlock->number1;
    }
}

// Evaluate a block as a string (for string operators)
std::string evaluateString(Block* myBlock, Sprite* mySprite) {
    if (!myBlock) return "";
    switch (myBlock->id) {
        case MY_VARIABLE: {
            std::string varName = myBlock->text1;
            if (mySprite->spriteVariables.count(varName)) {
                const auto& v = mySprite->spriteVariables.at(varName);
                if (v.isString) return v.strValue;
                return std::to_string((int)v.numValue);
            }
            return "";
        }
        case JOIN: {
            std::string left  = myBlock->text1;
            std::string right = myBlock->text2;
            if (myBlock->arg1) left  = evaluateString(myBlock->arg1, mySprite);
            if (myBlock->arg2) right = evaluateString(myBlock->arg2, mySprite);
            return left + right;
        }
        case LETTER_N_OF: {
            int idx = (int)myBlock->number1 - 1;
            if (myBlock->arg1) idx = (int)evaluate(myBlock->arg1, mySprite) - 1;
            std::string s = myBlock->text1;
            if (myBlock->arg2) s = evaluateString(myBlock->arg2, mySprite);
            if (idx >= 0 && idx < (int)s.size())
                return std::string(1, s[idx]);
            return "";
        }
        default:
            // For numeric blocks, convert to string
            return std::to_string(evaluate(myBlock, mySprite));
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
    if(right == 0){
        logEvent("ERROR", "DIVIDE_BY_ZERO", "denominator is 0, returning 0");
        return 0;
    }
    return left/right;
}


double op_greaterThan(Block * myBlock, Sprite * mySprite){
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
    return ((left>right)?1:0);
}


double op_smallerThan(Block * myBlock, Sprite * mySprite){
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
    return ((left<right)?1:0);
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
    return (bool(left)&&bool(right)?1:0);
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
    return (bool(left)||bool(right)?1:0);
}


double op_not(Block * myBlock, Sprite * mySprite){
    double value;
    if(myBlock->arg1!=nullptr){
        value=evaluate(myBlock->arg1, mySprite);
    } else{
        value=myBlock->number1;
    }
    return !(bool(value));
}


double op_absolute(Block * myBlock, Sprite * mySprite){
    double value;
    if(myBlock->arg1!=nullptr){
        value=evaluate(myBlock->arg1, mySprite);
    } else{
        value=myBlock->number1;
    }
    return abs(value);
}


double op_squareRoot(Block * myBlock, Sprite * mySprite){
    double value;
    if(myBlock->arg1!=nullptr){
        value=evaluate(myBlock->arg1, mySprite);
    } else{
        value=myBlock->number1;
    }
    if(value < 0){
        logEvent("ERROR", "SQRT_NEGATIVE", "value=" + std::to_string(value) + ", returning 0");
        return 0;
    }
    return sqrt(value);
}


double op_floorValue(Block * myBlock, Sprite * mySprite){
    double value;
    if(myBlock->arg1!=nullptr){
        value=evaluate(myBlock->arg1, mySprite);
    } else{
        value=myBlock->number1;
    }
    return floor(value);
}


double op_ceilValue(Block * myBlock, Sprite * mySprite){
    double value;
    if(myBlock->arg1!=nullptr){
        value=evaluate(myBlock->arg1, mySprite);
    } else{
        value=myBlock->number1;
    }
    return ceil(value);
}


double op_sine(Block * myBlock, Sprite * mySprite){
    double value;
    if(myBlock->arg1!=nullptr){
        value=evaluate(myBlock->arg1, mySprite);
    } else{
        value=myBlock->number1;
    }
    return sin(value*M_PI/180);
}


double op_cosine(Block * myBlock, Sprite * mySprite){
    double value;
    if(myBlock->arg1!=nullptr){
        value=evaluate(myBlock->arg1, mySprite);
    } else{
        value=myBlock->number1;
    }
    return cos(value*M_PI/180);
}


double op_remainder(Block * myBlock, Sprite * mySprite){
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
    if(right==0){
        return 0;
    } else{
        return int(left)%int(right);
    }
}