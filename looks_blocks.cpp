//
// Created by Markazi.co on 2/19/2026.
//
#include "blocks_common.h"

std::vector<BlockData> getLooksBlocks() {
    return {
            {SAY_TEXT_FOR_N_SECONDS, "looks", "Say Hello! for 2 secs", {153, 102, 255, 255},
             true, false, true, false, 2, 0, "Hello!", ""},
            {SAY_TEXT, "looks", "Say Hello!", {153, 102, 255, 255},
             false, false, true, false, 0, 0, "Hello!", ""},
            {THINK_TEXT_FOR_N_SECONDS, "looks", "Think Hmm... for 2 secs", {153, 102, 255, 255},
             true, false, true, false, 2, 0, "Hmm...", ""},
            {THINK_TEXT, "looks", "Think Hmm...", {153, 102, 255, 255},
             false, false, true, false, 0, 0, "Hmm...", ""},
            {1000, "looks", "Show", {153, 102, 255, 255},
             false, false, false, false, 0, 0, "", ""},  // Add proper ID
            {1001, "looks", "Hide", {153, 102, 255, 255},
             false, false, false, false, 0, 0, "", ""}   // Add proper ID
            // Add more looks blocks as needed
    };
}