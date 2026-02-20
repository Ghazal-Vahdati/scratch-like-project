//
// Created by Markazi.co on 2/19/2026.
//
#include "blocks_common.h"

std::vector<BlockData> getEventsBlocks() {
    return {
            {WHEN_FLAG_CLICKED, "events", "When █ clicked", {255, 191, 0, 255},
             false, false, false, false, 0, 0, "", ""},
            {WHEN_KEY_CLICKED, "events", "When space key pressed", {255, 191, 0, 255},
             false, false, true, false, 0, 0, "space", ""},
            {WHEN_SPRITE_CLICKED, "events", "When this sprite clicked", {255, 191, 0, 255},
             false, false, false, false, 0, 0, "", ""},
            {BROADCAST, "events", "Broadcast message1", {255, 191, 0, 255},
             false, false, true, false, 0, 0, "message1", ""}
    };
}