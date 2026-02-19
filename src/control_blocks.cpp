//
// Created by ofogh on 2/19/2026.
//


#include <iostream>
#include <SDL2/SDL.h>
#include "engine.h"


void executeControl(Block * myBlock, Sprite * mySprite){
    switch(myBlock->id){
        case WAIT:
            wait(myBlock, mySprite);
            break;
        case REPEAT:
            repeat(myBlock, mySprite);
            break;
        case FOREVER:
            forever(myBlock, mySprite);
            break;
        case IF_THEN:
            if_then(myBlock, mySprite);
            break;
        case IF_THEN_ELSE:
            if_then_else(myBlock, mySprite);
            break;
        case WAIT_UNTIL:
            wait_until(myBlock, mySprite);
            break;
        case REPEAT_UNTIL:
            repeat_until(myBlock, mySprite);
            break;
        case STOP_ALL:
            stop_all(myBlock, mySprite);
            break;
    }

}


void wait(Block * myBlock, Sprite * mySprite){
    double time;
    if(myBlock->arg1!= nullptr){
        time=evaluate(myBlock->arg1, mySprite);
    } else{
        time=myBlock->number1;
    }
    SDL_Delay((Uint32)(time*1000));
}


void repeat(Block * myBlock, Sprite * mySprite){
    int count=10;
    if(myBlock->arg1!= nullptr){
        count=(int)(evaluate(myBlock->arg1, mySprite));
    } else if(myBlock->number1!=-0.01){
        count=(int)(myBlock->number1);
    }

    for(int i=0; i<count; i++){
        executeBlocks(myBlock->substack, mySprite);
    }
}


void forever(Block * myBlock, Sprite * mySprite){

}


void if_then(Block * myBlock, Sprite * mySprite){
    bool condition;
    if(myBlock->arg1!=nullptr){
        condition=(bool)(evaluate(myBlock->arg1, mySprite));
    } else{
        condition=false;
    }

    if(condition){
        if(myBlock->substack!=nullptr){
            executeBlocks(myBlock->substack, mySprite);
        }
    }
}


void if_then_else(Block * myBlock, Sprite * mySprite){
    bool condition;
    if(myBlock->arg1!=nullptr){
        condition=(bool)(evaluate(myBlock->arg1, mySprite));
    } else{
        condition=false;
    }

    if(condition){
        if(myBlock->substack!=nullptr){
            executeBlocks(myBlock->substack, mySprite);
        }
    } else{
        if(myBlock->substack2!=nullptr){
            executeBlocks(myBlock->substack2, mySprite);
        }
    }
}


void wait_until(Block * myBlock, Sprite * mySprite){
    bool condition;
    if(myBlock->arg1!=nullptr){
        condition=(bool)(evaluate(myBlock->arg1, mySprite));
    } else{
        condition=false;
    }

    while(!condition){
        SDL_Delay(10);
        if(myBlock->arg1!=nullptr){
            condition=(bool)(evaluate(myBlock->arg1, mySprite));
        } else{
            condition=false;
        }
    }
}


void repeat_until(Block * myBlock, Sprite * mySprite){
    bool condition;
    condition=(bool)(evaluate(myBlock->arg1, mySprite));
    while(!condition){
        executeBlocks(myBlock->substack, mySprite);
        if(myBlock->arg1!=nullptr){
            condition=(bool)(evaluate(myBlock->arg1, mySprite));
        } else{
            condition=false;
        }
    }
}


void stop_all(Block * myBlock, Sprite * mySprite){

}