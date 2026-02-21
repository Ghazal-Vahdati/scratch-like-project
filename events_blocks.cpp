#include "blocks_common.h"
#include "engine.h"
#include <iostream>

// ── UI blocks ────────────────────────────────────────────────────
std::vector<BlockData> getEventsBlocks() {
    return {
            {WHEN_FLAG_CLICKED, "events", "When flag clicked", {255,191,0,255},
                    false, false, false, false, 0, 0, "", ""},
            {WHEN_KEY_CLICKED, "events", "When space key pressed", {255,191,0,255},
                    false, false, true, false, 0, 0, "space", ""},
            {WHEN_SPRITE_CLICKED, "events", "When sprite clicked", {255,191,0,255},
                    false, false, false, false, 0, 0, "", ""},
            {BROADCAST, "events", "Broadcast message1", {255,191,0,255},
                    false, false, true, false, 0, 0, "message1", ""}
    };
}

// ── Engine functions ─────────────────────────────────────────────
void executeEvents(Block* myBlock, Sprite* mySprite) {
    switch (myBlock->id) {
        case WHEN_FLAG_CLICKED:   whenFlagClicked(myBlock, mySprite);   break;
        case WHEN_KEY_CLICKED:    whenKeyClicked(myBlock, mySprite);     break;
        case WHEN_SPRITE_CLICKED: whenSpriteClicked(myBlock, mySprite);  break;
    }
}

void whenFlagClicked(Block* myBlock, Sprite* mySprite) {
    std::cout << "Green flag was clicked" << std::endl;
}

void whenKeyClicked(Block* myBlock, Sprite* mySprite) {
    std::string key = myBlock->text1;
    std::cout << key << " key was pressed" << std::endl;
}

void whenSpriteClicked(Block* myBlock, Sprite* mySprite) {
    std::cout << "The sprite was clicked" << std::endl;
}