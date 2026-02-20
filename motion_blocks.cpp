//
// Created by Markazi.co on 2/19/2026.
//
#include "blocks_common.h"

std::vector<BlockData> getMotionBlocks() {
    return {
            {MOVE_N_STEPS, "motion", "Move 10 steps",{76, 151, 255, 255},
             true, false, false, false, 10, 0, "", ""},
            {MOVE_TURN_RIGHT, "motion", "Turn ↻ 15 degrees", {76, 151, 255, 255},
             true, false, false, false, 15, 0, "", ""},
            {MOVE_TURN_LEFT, "motion", "Turn ↺ 15 degrees", {76, 151, 255, 255},
             true, false, false, false, 15, 0, "", ""},
            {POINT_IN_DIRECTION, "motion", "Point in direction 90", {76, 151, 255, 255},
             true, false, false, false, 90, 0, "", ""},
            {MOVE_GO_TO, "motion", "Go to x:0 y:0", {76, 151, 255, 255},
             true, true, false, false, 0, 0, "", ""},
            {GO_TO_MOUSE_POSITION, "motion", "Go to mouse", {76, 151, 255, 255},
             false, false, false, false, 0, 0, "", ""},
            {GO_TO_RANDOM_POSITION, "motion", "Go to random position", {76, 151, 255, 255},
             false, false, false, false, 0, 0, "", ""},
            {CHANGE_X, "motion", "Change x by 10", {76, 151, 255, 255}, true,
             false, false, false, 10, 0, "", ""},
            {CHANGE_Y, "motion", "Change y by 10", {76, 151, 255, 255}, true,
             false, false, false, 10, 0, "", ""},
            {CLAMP_TO_SCREEN, "motion", "If on edge, bounce", {76, 151, 255, 255},
             false, false, false, false, 0, 0, "", ""}
    };
}