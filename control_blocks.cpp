
//
// Created by Markazi.co on 2/19/2026.
//
#include "blocks_common.h"

std::vector<BlockData> getControlBlocks() {
    return {
            {WAIT, "control", "Wait 1 seconds", {255, 171, 25, 255},
             true, false, false, false, 1, 0, "", ""},
            {REPEAT, "control", "Repeat 10", {255, 171, 25, 255},
             true, false, false, false, 10, 0, "", ""},
            {FOREVER, "control", "Forever", {255, 171, 25, 255},
             false, false, false, false, 0, 0, "", ""},
            {IF_THEN, "control", "If then", {255, 171, 25, 255},
             false, false, false, false, 0, 0, "", ""},
            {IF_THEN_ELSE, "control", "If then else", {255, 171, 25, 255},
             false, false, false, false, 0, 0, "", ""},
            {WAIT_UNTIL, "control", "Wait until", {255, 171, 25, 255},
             false, false, false, false, 0, 0, "", ""},
            {REPEAT_UNTIL, "control", "Repeat until", {255, 171, 25, 255},
             false, false, false, false, 0, 0, "", ""},
            {STOP_ALL, "control", "Stop all", {255, 171, 25, 255},
             false, false, false, false, 0, 0, "", ""}
    };
}