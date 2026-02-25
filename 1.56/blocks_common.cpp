#include "blocks_common.h"
#include <iostream>

std::vector<BlockData> getAllBlocks() {
    std::vector<BlockData> allBlocks;

    auto motion = getMotionBlocks();
    auto looks = getLooksBlocks();
    auto sound = getSoundBlocks();
    auto events = getEventsBlocks();
    auto control = getControlBlocks();
    auto sensing = getSensingBlocks();
    auto operators = getOperatorsBlocks();
    auto variables = getVariablesBlocks();

    allBlocks.insert(allBlocks.end(), motion.begin(), motion.end());
    allBlocks.insert(allBlocks.end(), looks.begin(), looks.end());
    allBlocks.insert(allBlocks.end(), sound.begin(), sound.end());
    allBlocks.insert(allBlocks.end(), events.begin(), events.end());
    allBlocks.insert(allBlocks.end(), control.begin(), control.end());
    allBlocks.insert(allBlocks.end(), sensing.begin(), sensing.end());
    allBlocks.insert(allBlocks.end(), operators.begin(), operators.end());
    allBlocks.insert(allBlocks.end(), variables.begin(), variables.end());

    return allBlocks;
}