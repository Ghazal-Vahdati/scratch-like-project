//
// Created by Markazi.co on 2/19/2026.
//
// blocks/sound_blocks.cpp
#include "blocks_common.h"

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