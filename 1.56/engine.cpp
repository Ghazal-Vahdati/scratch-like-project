#include "engine.h"
#include <fstream>
#include <ctime>
#include <iostream>
#include <SDL2/SDL.h>

// ── Global execution state ───────────────────────────────────────────────────
bool g_isRunning = true;
bool g_isPaused  = false;
std::vector<std::string> g_broadcastQueue;
const Uint8* g_keyboardState = nullptr;

// ── Logging ──────────────────────────────────────────────────────────────────
void logEvent(const std::string& category, const std::string& action, const std::string& data) {
    std::ofstream log("execution_log.txt", std::ios::app);
    if (log.is_open()) {
        log << "[" << category << "] " << action << " -> " << data << "\n";
        log.close();
    }
}

// ── Main execution loop ──────────────────────────────────────────────────────
void executeBlocks(Block* firstBlock, Sprite* mySprite) {
    Block* current = firstBlock;
    int watchdog = 0;
    const int WATCHDOG_LIMIT = 10000; // prevent infinite freeze

    while (current != nullptr && g_isRunning) {
        // Watchdog: detect runaway loops
        watchdog++;
        if (watchdog > WATCHDOG_LIMIT) {
            logEvent("ERROR", "WATCHDOG", "Infinite loop detected - stopping execution");
            std::cout << "[ERROR] Watchdog: execution stopped after "
                      << WATCHDOG_LIMIT << " steps" << std::endl;
            g_isRunning = false;
            break;
        }

        // Process SDL events during long executions so window stays responsive
        if (watchdog % 100 == 0) {
            SDL_PumpEvents();
            // Update keyboard state
            g_keyboardState = SDL_GetKeyboardState(nullptr);
        }

        switch (current->category) {
            case MOTION:
                logEvent("MOTION", "execute", "id=" + std::to_string(current->id));
                executeMotion(current, mySprite);
                break;
            case LOOKS:
                logEvent("LOOKS", "execute", "id=" + std::to_string(current->id));
                executeLooks(current, mySprite);
                break;
            case SOUND:
                logEvent("SOUND", "execute", "id=" + std::to_string(current->id));
                executeSound(current, mySprite);
                break;
            case EVENTS:
                logEvent("EVENTS", "execute", "id=" + std::to_string(current->id));
                executeEvents(current, mySprite);
                break;
            case CONTROL:
                logEvent("CONTROL", "execute", "id=" + std::to_string(current->id));
                executeControl(current, mySprite);
                break;
            case SENSING:
                logEvent("SENSING", "execute", "id=" + std::to_string(current->id));
                executeSensing(current, mySprite);
                break;
            case OPERATORS:
                logEvent("OPERATORS", "execute", "id=" + std::to_string(current->id));
                executeOperators(current, mySprite);
                break;
            case VARIABLES:
                logEvent("VARIABLES", "execute", "id=" + std::to_string(current->id));
                executeVariables(current, mySprite);
                break;
            case 900:
                logEvent("MYBLOCKS", "execute", "id=" + std::to_string(current->id));
                executeMyBlocks(current, mySprite);
                break;
            default:
                logEvent("WARNING", "unknown_category", std::to_string(current->category));
                break;
        }
        current = current->next;
    }
}

// ── Stubs for unimplemented categories ──────────────────────────────────────
void executeOperators(Block* myBlock, Sprite* mySprite) {
    // Operators are used as sub-expressions via evaluate(), not executed directly
}

void executeMyBlocks(Block* myBlock, Sprite* mySprite) {
    // Custom function blocks - not yet implemented
    logEvent("MYBLOCKS", "stub", "id=" + std::to_string(myBlock->id));
}
