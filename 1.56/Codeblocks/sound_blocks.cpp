#include "blocks_common.h"
#include "engine.h"
#include "sound/SoundManager.h"
#include <iostream>
#include <SDL2/SDL.h>

std::vector<BlockData> getSoundBlocks() {
    return {
            {PLAY_SOUND_UNTIL_DONE, "sound", "Play sound Meow until done", {207, 99, 207, 255},
             false, false, true, false, 0, 0, "Meow", ""},
            {START_SOUND, "sound", "Start sound Meow", {207, 99, 207, 255},
             false, false, true, false, 0, 0, "Meow", ""},
            {CLEAR_SOUND_EFFECT, "sound", "Clear sound effects", {207, 99, 207, 255},
             false, false, false, false, 0, 0, "", ""},
            {CHANGE_VOLUME_BY, "sound", "Change volume by -10", {207, 99, 207, 255},
             true, false, false, false, -10, 0, "", ""},
            {SET_VOLUME, "sound", "Set volume to 100%", {207, 99, 207, 255},
             true, false, false, false, 100, 0, "", ""}
    };
}

void executeSound(Block* myBlock, Sprite* mySprite) {
    switch (myBlock->id) {
        case START_SOUND:           executeStartSound(myBlock, mySprite);          break;
        case PLAY_SOUND_UNTIL_DONE: executePlaySoundUntilDone(myBlock, mySprite);  break;
        case CLEAR_SOUND_EFFECT:    executeClearSoundEffect(myBlock, mySprite);    break;
        case CHANGE_VOLUME_BY:      executeChangeVolume(myBlock, mySprite);        break;
        case SET_VOLUME:            executeSetVolume(myBlock, mySprite);           break;
    }
}

void executeStartSound(Block* myBlock, Sprite* mySprite) {
    std::string soundName = myBlock->text1;
    SoundManager& mgr = mySprite->soundManager;
    for (int i = 0; i < mgr.count; i++) {
        if (std::string(mgr.sounds[i].name) == soundName) {
            sound_manager_select(mgr, i);
            logEvent("SOUND", "START_SOUND", soundName);
            std::cout << "[Sound] Playing: " << soundName << std::endl;
            return;
        }
    }
    logEvent("SOUND", "START_SOUND_NOT_FOUND", soundName);
    std::cout << "[Sound] Sound not found: " << soundName << std::endl;
}

void executePlaySoundUntilDone(Block* myBlock, Sprite* mySprite) {
    std::string soundName = myBlock->text1;
    SoundManager& mgr = mySprite->soundManager;
    for (int i = 0; i < mgr.count; i++) {
        if (std::string(mgr.sounds[i].name) == soundName) {
            sound_manager_select(mgr, i);
            logEvent("SOUND", "PLAY_UNTIL_DONE", soundName);
            std::cout << "[Sound] Playing until done: " << soundName << std::endl;
            SDL_Delay(500); // simulate blocking playback
            return;
        }
    }
    logEvent("SOUND", "PLAY_UNTIL_DONE_NOT_FOUND", soundName);
}

void executeClearSoundEffect(Block* myBlock, Sprite* mySprite) {
    SoundManager& mgr = mySprite->soundManager;
    for (int i = 0; i < mgr.count; i++) {
        sound_entry_set_volume(mgr.sounds[i], 100);
        if (mgr.sounds[i].muted) sound_entry_unmute(mgr.sounds[i]);
    }
    logEvent("SOUND", "CLEAR_EFFECTS", "all sounds reset to 100");
}

void executeChangeVolume(Block* myBlock, Sprite* mySprite) {
    double delta = -10;
    if (myBlock->arg1 != nullptr)
        delta = evaluate(myBlock->arg1, mySprite);
    else if (myBlock->number1 != -0.01)
        delta = myBlock->number1;

    SoundEntry* e = sound_manager_selected(mySprite->soundManager);
    if (e) {
        int newVol = e->volume + (int)delta;
        sound_entry_set_volume(*e, newVol);
        logEvent("SOUND", "CHANGE_VOLUME", "new=" + std::to_string(e->volume));
    }
}

void executeSetVolume(Block* myBlock, Sprite* mySprite) {
    double vol = 100;
    if (myBlock->arg1 != nullptr)
        vol = evaluate(myBlock->arg1, mySprite);
    else if (myBlock->number1 != -0.01)
        vol = myBlock->number1;

    SoundEntry* e = sound_manager_selected(mySprite->soundManager);
    if (e) {
        sound_entry_set_volume(*e, (int)vol);
        logEvent("SOUND", "SET_VOLUME", std::to_string((int)vol));
    }
}
