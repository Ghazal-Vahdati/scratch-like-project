//
// Created by ofogh on 2/18/2026.
//


#include <iostream>
#include "engine.h"


void executeEvents(Block * myBlock, Sprite * mySprite){
    switch(myBlock->id){
        case WHEN_FLAG_CLICKED:
            whenFlagClicked(myBlock, mySprite);
            break;
        case WHEN_KEY_CLICKED:
            whenKeyClicked(myBlock, mySprite);
            break;
        case WHEN_SPRITE_CLICKED:
            whenSpriteClicked(myBlock, mySprite);
            break;
    }
}


void whenFlagClicked(Block * myBlock, Sprite * mySprite){
    //for now:
    cout << "green flag was clicked!" << endl;
}


void whenKeyClicked(Block * myBlock, Sprite * mySprite){
    string key=myBlock->text1;
    //for now:
    cout << key << "key was pressed!" << endl;
}


void whenSpriteClicked(Block * myBlock, Sprite * mySprite){
    //for now:
    cout << "the sprite was clicked!" << endl;
}