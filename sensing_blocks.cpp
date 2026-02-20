//
// Created by Markazi.co on 2/19/2026.
//
#include "blocks_common.h"

std::vector<BlockData> getSensingBlocks() {
    return {
            {TOUCHING_MOUSE_POINTER, "sensing", "Touching mouse-pointer?", {92, 177, 214, 255},
             false, false, false, false, 0, 0, "", ""},
            {TOUCHING_EDGE, "sensing", "Touching edge?", {92, 177, 214, 255},
             false, false, false, false, 0, 0, "", ""},
            {TOUCHING_SPRITE, "sensing", "Touching sprite?", {92, 177, 214, 255},
             false, false, true, false, 0, 0, "", ""},
            {TOUCHING_COLOR, "sensing", "Touching color █?", {92, 177, 214, 255},
             false, false, false, false, 0, 0, "", ""},
            {COLOR_TOUCHING_COLOR, "sensing", "Color █ is touching █?", {92, 177, 214, 255},
             false, false, false, false, 0, 0, "", ""},
            {DISTANCE_TO_MOUSE_POINTER, "sensing", "Distance to mouse-pointer", {92, 177, 214, 255},
             false, false, false, false, 0, 0, "", ""},
            {DISTANCE_TO_SPRITE, "sensing", "Distance to sprite", {92, 177, 214, 255},
             false, false, true, false, 0, 0, "", ""}
    };
}