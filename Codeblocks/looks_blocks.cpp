#include "blocks_common.h"
#include "engine.h"
#include <iostream>
#include <SDL2/SDL.h>

//UI blocks
std::vector<BlockData> getLooksBlocks() {
    return {
            {SAY_TEXT_FOR_N_SECONDS, "looks", "Say Hello! for 2 secs", {153,102,255,255},
                    true, false, true, false, 2, 0, "Hello!", ""},
            {SAY_TEXT, "looks", "Say Hello!", {153,102,255,255},
                    false, false, true, false, 0, 0, "Hello!", ""},
            {THINK_TEXT_FOR_N_SECONDS, "looks", "Think Hmm... for 2 secs", {153,102,255,255},
                    true, false, true, false, 2, 0, "Hmm...", ""},
            {THINK_TEXT, "looks", "Think Hmm...", {153,102,255,255},
                    false, false, true, false, 0, 0, "Hmm...", ""},
            {SWITCH_COSTUME, "looks", "Switch costume to 1", {153,102,255,255},
                    true, false, false, false, 1, 0, "", ""},
            {NEXT_COSTUME, "looks", "Next costume", {153,102,255,255},
                    false, false, false, false, 0, 0, "", ""},
            {SWITCH_BACKDROP, "looks", "Switch backdrop to 1", {153,102,255,255},
                    true, false, false, false, 1, 0, "", ""},
            {NEXT_BACKDROP, "looks", "Next backdrop", {153,102,255,255},
                    false, false, false, false, 0, 0, "", ""},
            {CHANGE_SIZE, "looks", "Change size by 10", {153,102,255,255},
                    true, false, false, false, 10, 0, "", ""},
            {SET_SIZE, "looks", "Set size to 100%", {153,102,255,255},
                    true, false, false, false, 100, 0, "", ""},
            {SHOW, "looks", "Show", {153,102,255,255},
                    false, false, false, false, 0, 0, "", ""},
            {HIDE, "looks", "Hide", {153,102,255,255},
                    false, false, false, false, 0, 0, "", ""}
    };
}
void nextCostume(Block* myBlock, Sprite* mySprite);
void switchBackdrop(Block* myBlock, Sprite* mySprite);
void nextBackdrop(Block* myBlock, Sprite* mySprite);
void changeSize(Block* myBlock, Sprite* mySprite);
void setSize(Block* myBlock, Sprite* mySprite);

//Engine functions

void executeLooks(Block * myBlock, Sprite * mySprite){
    switch(myBlock->id){
        case SAY_TEXT:
            say(myBlock, mySprite);
            break;
        case SAY_TEXT_FOR_N_SECONDS:
            sayForTime(myBlock, mySprite);
            break;
        case THINK_TEXT:
            think(myBlock, mySprite);
            break;
        case THINK_TEXT_FOR_N_SECONDS:
            thinkForTime(myBlock, mySprite);
            break;
        case SWITCH_COSTUME:
            switchCostume(myBlock, mySprite);
            break;
        case NEXT_COSTUME:
            nextCostume(myBlock, mySprite);
            break;
        case SWITCH_BACKDROP:
            switchBackdrop(myBlock, mySprite);
            break;
        case NEXT_BACKDROP:
            nextBackdrop(myBlock, mySprite);
            break;
        case CHANGE_SIZE:
            changeSize(myBlock, mySprite);
            break;
        case SET_SIZE:
            setSize(myBlock, mySprite);
            break;
        case CHANGE_COLOR_EFFECT:
            changeColorEffect(myBlock, mySprite);
            break;
        case SET_COLOR_EFFECT:
            setColorEffect(myBlock, mySprite);
            break;
        case CLEAR_GRAPHIC_EFFECTS:
            clearGraphicEffects(myBlock, mySprite);
            break;
        case SHOW:
            show(myBlock, mySprite);
            break;
        case HIDE:
            hide(myBlock, mySprite);
            break;
    }
}


void say(Block * myBlock, Sprite * mySprite){
    string text="Hello!";

    if(!myBlock->text1.empty()){
        text=myBlock->text1;
    }

    //for now:
    cout << text << endl;
}


void sayForTime(Block * myBlock, Sprite * mySprite){
    string text="Hello!";
    double time=2;

    if(!myBlock->text1.empty()){
        text=myBlock->text1;
    }

    if(myBlock->arg1!=nullptr){
        time=evaluate(myBlock->arg1, mySprite);
    } else if(myBlock->number1!=-0.01){
        time=myBlock->number1;
    }

    //for now:
    cout << text << endl;
    SDL_Delay((Uint32)(time*1000));
}


void think(Block * myBlock, Sprite * mySprite){
    string text="Hmm...";

    if(!myBlock->text1.empty()){
        text=myBlock->text1;
    }

    //for now:
    cout << text << endl;
}


void thinkForTime(Block * myBlock, Sprite * mySprite){
    string text="Hmm...";
    double time=2;

    if(!myBlock->text1.empty()){
        text=myBlock->text1;
    }

    if(myBlock->arg1!=nullptr){
        time=evaluate(myBlock->arg1, mySprite);
    } else if(myBlock->number1!=-0.01){
        time=myBlock->number1;
    }

    //for now:
    cout << text << endl;
    SDL_Delay((Uint32)(time*1000));
}


void switchCostume(Block * myBlock, Sprite * mySprite){
    int nextCostume=1;
    if(myBlock->arg1!=nullptr){
        nextCostume=(int)(evaluate(myBlock->arg1, mySprite));
    } else if(myBlock->number1!=-0.01){
        nextCostume=(int)(myBlock->number1);
    }
    if(nextCostume<=mySprite->numberOfCostumes){
        mySprite->costume=nextCostume;
    }
}


void nextCostume(Block * myBlock, Sprite * mySprite){
    int nextCostume=mySprite->costume+1;
    if(nextCostume>mySprite->numberOfCostumes){
        nextCostume=1;
    }
    mySprite->costume=nextCostume;
}


void switchBackdrop(Block * myBlock, Sprite * mySprite){
    int nextBackdrop=1;
    if(myBlock->arg1!=nullptr){
        nextBackdrop=(int)(evaluate(myBlock->arg1, mySprite));
    } else if(myBlock->number1!=-0.01){
        nextBackdrop=(int)(myBlock->number1);
    }
    if(nextBackdrop<=mySprite->numberOfBackdrops){
        mySprite->backdrop=nextBackdrop;
    }
}


void nextBackdrop(Block * myBlock, Sprite * mySprite){
    int nextBackdrop=mySprite->backdrop+1;
    if(nextBackdrop>mySprite->numberOfBackdrops){
        nextBackdrop=1;
    }
    mySprite->backdrop=nextBackdrop;
}


void changeSize(Block * myBlock, Sprite * mySprite){
    double delta=10;
    if(myBlock->arg1!=nullptr){
        delta=evaluate(myBlock->arg1, mySprite);
    } else if(myBlock->number1!=-0.01){
        delta=myBlock->number1;
    }
    mySprite->size+=delta;
}


void setSize(Block * myBlock, Sprite * mySprite){
    double nextSize=100;
    if(myBlock->arg1!=nullptr){
        nextSize=evaluate(myBlock->arg1, mySprite);
    } else if(myBlock->number1!=-0.01){
        nextSize=myBlock->number1;
    }
    mySprite->size=nextSize;
}


void changeColorEffect(Block * myBlock, Sprite * mySprite){

}


void setColorEffect(Block * myBlock, Sprite * mySprite){

}


void clearGraphicEffects(Block * myBlock, Sprite * mySprite){

}


void show(Block * myBlock, Sprite * mySprite){
    mySprite->isVisible=true;
}


void hide(Block * myBlock, Sprite * mySprite){
    mySprite->isVisible=false;
}
