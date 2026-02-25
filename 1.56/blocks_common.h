//
// Created by Markazi.co on 2/19/2026.
//

// blocks/blocks_common.h
#ifndef BLOCKS_COMMON_H
#define BLOCKS_COMMON_H

#include <string>
#include <vector>
#include <SDL2/SDL.h>
#include "structures.h"  // Zahra Hamedani's structures header

struct BlockData {
    int id;                 // Use the IDs from structures.h
    std::string category;
    std::string displayName; // What to show in UI
    SDL_Color color;

    // For blocks that need parameters
    bool hasNumber1;
    bool hasNumber2;
    bool hasText1;
    bool hasText2;
    double defaultNumber1;
    double defaultNumber2;
    std::string defaultText1;
    std::string defaultText2;
};

// Function declarations for each category
std::vector<BlockData> getMotionBlocks();
std::vector<BlockData> getLooksBlocks();
std::vector<BlockData> getSoundBlocks();
std::vector<BlockData> getEventsBlocks();
std::vector<BlockData> getControlBlocks();
std::vector<BlockData> getSensingBlocks();
std::vector<BlockData> getOperatorsBlocks();
std::vector<BlockData> getVariablesBlocks();

// Helper function to get all blocks
std::vector<BlockData> getAllBlocks();

#endif