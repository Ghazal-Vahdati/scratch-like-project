#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <cmath>
#include "ui.h"
#include "engine.h"
#include "model/ProjectState.h"
#include "file/FileMenu.h"
#include "Setting_Panel.h"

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
    gameSprite.x = 0;
    gameSprite.y = 0;
    gameSprite.direction = 0;
    gameSprite.size = 100;
    gameSprite.isVisible = true;
    gameSprite.firstBlock = nullptr;
    sound_manager_init(gameSprite.soundManager);
    ProjectState projectState;
    projectState.projectName = "MyProject";
    string savePath = "project.scratch";
    ui.setSprite(&gameSprite);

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
                    isExecuting = !blocksToExecute.empty();
                    ui.resetStartClicked();
                    if (!blocksToExecute.empty()) {
                        isExecuting = true;
                    }
                    if (ui.wasResetClicked()) {
                        gameSprite.x = 0;
                        gameSprite.y = 0;
                        gameSprite.direction = 0;
                        gameSprite.size = 100;
                        gameSprite.isVisible = true;
                        ui.resetSpritePosition();
                        ui.setSpriteVisible(true);
                        ui.setSpriteSize(100);
                        ui.resetResetClicked();
                    }
                }
            }

            if (event.type == SDL_MOUSEMOTION) {
                ui.handleMouseMove(event.motion.x, event.motion.y);
            }

            if (event.type == SDL_MOUSEBUTTONUP) {
                ui.handleMouseUp();

                SDL_Rect spriteRect = ui.getSpriteRect();
                SDL_Point stagePos = ui.screenToStage(spriteRect.x + spriteRect.w/2,
                                                      spriteRect.y + spriteRect.h/2);
                gameSprite.x = stagePos.x;
                gameSprite.y = stagePos.y;
            }
            // Forward text input to UI (for Setting Panel fields & sequence editing)
            if (event.type == SDL_TEXTINPUT) {
                ui.handleTextInput(event.text.text);
            }

            if (event.type == SDL_KEYDOWN) {
                // Let the UI consume the key first (editing fields, ESC, Enter)
                ui.handleKeyDown(event.key.keysym.sym);

                cout << "Key pressed: " << event.key.keysym.sym << endl;
                // Ctrl+S = Save
                if (event.key.keysym.sym == SDLK_s &&
                    SDL_GetModState() & KMOD_CTRL) {
                    cout << "Saving to: " << savePath << endl;
                    cout << "Sequence size: " << ui.getSequence().size() << endl;
                    projectState.blocks.clear();
                    for (const auto &item: ui.getSequence()) {
                        BlockState bs;
                        bs.blockId = item.blockId;
                        bs.category = item.category;
                        bs.displayName = item.displayName;
                        bs.number1 = item.number1;
                        bs.number2 = item.number2;
                        bs.text1 = item.text1;
                        bs.text2 = item.text2;
                        projectState.blocks.push_back(bs);
                    }
                    projectState.spriteX = gameSprite.x;
                    projectState.spriteY = gameSprite.y;
                    projectState.spriteDirection = gameSprite.direction;
                    projectState.spriteSize = gameSprite.size;
                    projectState.spriteVisible = gameSprite.isVisible;
                    projectState.hasUnsavedChanges = true;
                    file_menu_save(projectState, savePath);
                    cout << "Project saved!" << endl;
                }
                // Ctrl+L = Load
                if (event.key.keysym.sym == SDLK_l &&
                    SDL_GetModState() & KMOD_CTRL) {
                    if (file_menu_load(projectState, savePath)) {
                        ui.clearSequence();
                        for (const auto &bs: projectState.blocks) {
                            CodeItem item;
                            item.blockId = bs.blockId;
                            item.category = bs.category;
                            item.displayName = bs.displayName;
                            item.number1 = bs.number1;
                            item.number2 = bs.number2;
                            item.text1 = bs.text1;
                            item.text2 = bs.text2;
                            ui.addToSequence(item);
                        }
                        gameSprite.x = projectState.spriteX;
                        gameSprite.y = projectState.spriteY;
                        gameSprite.direction = projectState.spriteDirection;
                        gameSprite.size = projectState.spriteSize;
                        gameSprite.isVisible = projectState.spriteVisible;
                        ui.setSpriteVisible(gameSprite.isVisible);
                        ui.setSpriteSize(gameSprite.size);
                        cout << "Project loaded!" << endl;
                    }
                }
            }
        }
            Uint32 currentTime = SDL_GetTicks();

            if (isExecuting && currentTime - lastExecutionTime > executionInterval) {
                if (currentBlockIndex < blocksToExecute.size()) {
                    std::vector<Block> singleBlock = {blocksToExecute[currentBlockIndex]};
                    Block *blockList = createBlockList(singleBlock);

                    executeBlocks(blockList, &gameSprite);

                    //Sync position
                    SDL_Rect stageRect = ui.getStagePanel();
                    SDL_Rect spriteRect = ui.getSpriteRect();

                    SDL_Point screenPos = ui.stageToScreen(gameSprite.x, gameSprite.y);
                    SDL_Rect spriteRect2 = ui.getSpriteRect();
                    spriteRect2 = ui.getSpriteRect();

                    ui.setSpriteScreenPos(gameSprite.x, gameSprite.y);
                    ui.setSpriteVisible(gameSprite.isVisible);
                    ui.setSpriteSize(gameSprite.size);
                    //Sync visibility
                    ui.setSpriteVisible(gameSprite.isVisible);

                    //Sync size
                    ui.setSpriteSize(gameSprite.size);

                    deleteBlockList(blockList);
                    currentBlockIndex++;
                } else {
                    isExecuting = false;
                    currentBlockIndex = 0;
                }
                lastExecutionTime = currentTime;
        }
            // Sync sprite info every frame so info bar and settings panel stay current
            ui.updateSpriteInfo(gameSprite.x, gameSprite.y, gameSprite.size, gameSprite.direction);

            int w, h;
            SDL_GetWindowSize(window, &w, &h);
            ui.updateLayout(w, h);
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