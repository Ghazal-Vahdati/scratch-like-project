//
// Created by Markazi.co on 2/19/2026.
//
#include "blocks_common.h"

std::vector<BlockData> getVariablesBlocks() {
    return {
            {MAKE_VARIABLE_INT, "variables", "Make variable int", {255, 140, 26, 255},
             false, false, true, false, 0, 0, "variable", ""},
            {MAKE_VARIABLE_STRING, "variables", "Make variable string", {255, 140, 26, 255},
             false, false, true, false, 0, 0, "variable", ""},
            {SET_VARIABLE, "variables", "Set variable to 0", {255, 140, 26, 255},
             true, false, true, false, 0, 0, "variable", ""},
            {CHANGE_VARIABLE, "variables", "Change variable by 1", {255, 140, 26, 255},
             true, false, true, false, 1, 0, "variable", ""}
    };
}