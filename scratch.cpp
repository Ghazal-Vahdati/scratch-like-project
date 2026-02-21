#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <cmath>
#include "ui.h"
#include "engine.h"

const int WINDOW_WIDTH = 1000;
const int WINDOW_HEIGHT = 700;

// Convert UI blocks to linked list for engine
Block* createBlockList(const std::vector<Block>& blocks) {
    if (blocks.empty()) return nullptr;

    Block* head = new Block(blocks[0]);
    Block* current = head;

    for (size_t i = 1; i < blocks.size(); i++) {
        current->next = new Block(blocks[i]);
        current = current->next;
    }

    return head;
}

// Clean up linked list
void deleteBlockList(Block* head) {
    while (head) {
        Block* temp = head;
        head = head->next;
        delete temp;
    }
}

int main(int argc, char* argv[])
{
    SDL_Init(SDL_INIT_VIDEO);

    int imgFlags = IMG_INIT_PNG | IMG_INIT_JPG;
    if (!(IMG_Init(imgFlags) & imgFlags)) {
        SDL_Log("Failed to initialize SDL_image: %s", IMG_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
            "Scratch UI",
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            WINDOW_WIDTH,
            WINDOW_HEIGHT,
            SDL_WINDOW_SHOWN
    );

    SDL_Renderer* renderer =
            SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    UI ui(WINDOW_WIDTH, WINDOW_HEIGHT);
    ui.loadSprite(renderer, "Scratch-Cat-Cool.png");

    // Create a sprite for the engine
    Sprite gameSprite;
    gameSprite.id = 1;
    gameSprite.name = "Cat";
    gameSprite.x = 200;
    gameSprite.y = 200;
    gameSprite.direction = 0;
    gameSprite.size = 100;
    gameSprite.isVisible = true;
    gameSprite.firstBlock = nullptr;

    bool running = true;
    bool startPressed = false;
    SDL_Event event;

    // For execution
    Uint32 lastExecutionTime = SDL_GetTicks();
    const Uint32 executionInterval = 100;
    size_t currentBlockIndex = 0;
    std::vector<Block> blocksToExecute;
    bool isExecuting = false;
    size_t lastSequenceSize = 0;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                running = false;

            if (event.type == SDL_MOUSEBUTTONDOWN) {
                ui.handleClick(event.button.x, event.button.y);

                if (ui.wasResetClicked()) {
                    gameSprite.x = 200;
                    gameSprite.y = 200;
                    gameSprite.direction = 0;
                    gameSprite.size = 100;
                    gameSprite.isVisible = true;
                    ui.resetSpritePosition();
                    ui.setSpriteVisible(true);
                    ui.setSpriteSize(100);
                    ui.resetResetClicked();
                }

                if (ui.wasStartClicked()) {
                    blocksToExecute = ui.getBlocksForExecution();
                    currentBlockIndex = 0;
                    if (!blocksToExecute.empty()) {
                        isExecuting = true;
                    }
                    ui.resetStartClicked();
                }
            }

            if (event.type == SDL_MOUSEMOTION) {
                ui.handleMouseMove(event.motion.x, event.motion.y);
            }

            if (event.type == SDL_MOUSEBUTTONUP) {
                ui.handleMouseUp();
            }

            Uint32 currentTime = SDL_GetTicks();
            if (isExecuting && currentTime - lastExecutionTime > executionInterval) {
                if (currentBlockIndex < blocksToExecute.size()) {
                    std::vector<Block> singleBlock = {blocksToExecute[currentBlockIndex]};
                    Block* blockList = createBlockList(singleBlock);

                    executeBlocks(blockList, &gameSprite);

                    // ── Sync position ──────────────────────────────
                    SDL_Rect stageRect = ui.getStagePanel();
                    SDL_Rect spriteRect = ui.getSpriteRect();

                    int screenX = stageRect.x + (int)gameSprite.x;
                    int screenY = stageRect.y + (int)gameSprite.y;

                    ui.moveSprite(screenX - (spriteRect.x - stageRect.x),
                                  screenY - (spriteRect.y - stageRect.y));

                    // ── Sync visibility ────────────────────────────
                    ui.setSpriteVisible(gameSprite.isVisible);

                    // ── Sync size ──────────────────────────────────
                    ui.setSpriteSize(gameSprite.size);

                    deleteBlockList(blockList);
                    currentBlockIndex++;
                } else {
                    isExecuting = false;
                    currentBlockIndex = 0;
                }
                lastExecutionTime = currentTime;
            }

            int w, h;
            SDL_GetWindowSize(window, &w, &h);
            ui.updateLayout(w, h);
        }

        SDL_SetRenderDrawColor(renderer, 240, 240, 240, 255);
        SDL_RenderClear(renderer);
        ui.render(renderer);
        SDL_RenderPresent(renderer);
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();

    return 0;
}