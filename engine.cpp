#include "engine.h"
#include <fstream>
#include <ctime>

void logEvent(const std::string& category, const std::string& action, const std::string& data) {
    std::ofstream log("execution_log.txt", std::ios::app);
    if (log.is_open()) {
        log << "[" << category << "] " << action << " -> " << data << "\n";
        log.close();
    }
}
void executeBlocks(Block* firstBlock, Sprite* mySprite) {
    Block* current = firstBlock;
    while (current != nullptr) {
        switch (current->category) {
            case MOTION:
                logEvent("MOTION", "execute", "block_id=" + std::to_string(current->id));
                executeMotion(current, mySprite);
                break;
            case LOOKS:
                logEvent("LOOKS", "execute", "block_id=" + std::to_string(current->id));
                executeLooks(current, mySprite);
                break;
            case SOUND:
                logEvent("SOUND", "execute", "block_id=" + std::to_string(current->id));
                executeSound(current, mySprite);
                break;
            case EVENTS:
                logEvent("EVENTS", "execute", "block_id=" + std::to_string(current->id));
                executeEvents(current, mySprite);
                break;
            case CONTROL:
                logEvent("CONTROL", "execute", "block_id=" + std::to_string(current->id));
                executeControl(current, mySprite);
                break;
            case SENSING:
                logEvent("SENSING", "execute", "block_id=" + std::to_string(current->id));
                executeSensing(current, mySprite);
                break;
            case OPERATORS:
                logEvent("OPERATORS", "execute", "block_id=" + std::to_string(current->id));
                executeOperators(current, mySprite);
                break;
            case VARIABLES:
                logEvent("VARIABLES", "execute", "block_id=" + std::to_string(current->id));
                executeVariables(current, mySprite);
                break;
            case 900:
                logEvent("MYBLOCKS", "execute", "block_id=" + std::to_string(current->id));
                executeMyBlocks(current, mySprite);
                break;
        }
        current = current->next;
    }
}

// Still-empty stubs (not implemented yet)
void executeSound(Block* myBlock, Sprite* mySprite) {}
void executeSensing(Block* myBlock, Sprite* mySprite) {}
void executeOperators(Block* myBlock, Sprite* mySprite) {}
void executeMyBlocks(Block* myBlock, Sprite* mySprite) {}