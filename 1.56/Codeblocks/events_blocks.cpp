#include "blocks_common.h"
#include "engine.h"
#include "ui.h"
#include <iostream>
#include <vector>
#include <string>

extern UI* g_ui;

// g_broadcastQueue is defined in engine.cpp, declared extern via engine.h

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

void executeEvents(Block* myBlock, Sprite* mySprite) {
    switch (myBlock->id) {
        case WHEN_FLAG_CLICKED:   whenFlagClicked(myBlock, mySprite);   break;
        case WHEN_KEY_CLICKED:    whenKeyClicked(myBlock, mySprite);    break;
        case WHEN_SPRITE_CLICKED: whenSpriteClicked(myBlock, mySprite); break;
        case BROADCAST:           executeBroadcast(myBlock, mySprite);  break;
    }
}

void whenFlagClicked(Block* myBlock, Sprite* mySprite) {
    // This is a hat block - it just marks the start of a script.
    // When the sequence is started (Start button), scripts starting with
    // this block are what get executed. Nothing to do at runtime.
    logEvent("EVENTS", "WHEN_FLAG_CLICKED", "script started");
}

void whenKeyClicked(Block* myBlock, Sprite* mySprite) {
    // Hat block - marks a script to run when a key is pressed.
    // Key detection is handled in the main event loop via SDL_KEYDOWN.
    std::string key = myBlock->text1;
    logEvent("EVENTS", "WHEN_KEY_CLICKED", "key=" + key);
}

void whenSpriteClicked(Block* myBlock, Sprite* mySprite) {
    // Hat block - marks a script to run when the sprite is clicked.
    logEvent("EVENTS", "WHEN_SPRITE_CLICKED", "sprite=" + mySprite->name);
}

void executeBroadcast(Block* myBlock, Sprite* mySprite) {
    std::string message = myBlock->text1;
    g_broadcastQueue.push_back(message);
    logEvent("EVENTS", "BROADCAST", "message=" + message);
    std::cout << "[Event] Broadcast: " << message << std::endl;
}
