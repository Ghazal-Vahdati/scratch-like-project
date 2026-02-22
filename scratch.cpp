#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <cmath>
#include "ui.h"
#include "engine.h"
#include "model/ProjectState.h"
#include "file/FileMenu.h"
#include "Setting_Panel.h"
#include "sound/SoundManager.h"

const int WINDOW_WIDTH  = 1000;
const int WINDOW_HEIGHT = 700;


// Convert a flat vector of CodeItems into a linked-list of Blocks for the engine
static Block* createBlockList(const std::vector<Block>& blocks) {
    if (blocks.empty()) return nullptr;
    Block* head    = new Block(blocks[0]);
    Block* current = head;
    for (size_t i = 1; i < blocks.size(); i++) {
        current->next = new Block(blocks[i]);
        current = current->next;
    }
    return head;
}

static void deleteBlockList(Block* head) {
    while (head) {
        Block* tmp = head;
        head = head->next;
        delete tmp;
    }
}

int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO);

    int imgFlags = IMG_INIT_PNG | IMG_INIT_JPG;
    if (!(IMG_Init(imgFlags) & imgFlags)) {
        SDL_Log("Failed to initialize SDL_image: %s", IMG_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
            "Scratch UI",
            SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
            WINDOW_WIDTH, WINDOW_HEIGHT,
            SDL_WINDOW_SHOWN
    );
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // ── UI ────────────────────────────────────────────────────────────────────
    UI ui;
    ui_init(&ui, WINDOW_WIDTH, WINDOW_HEIGHT);
    ui_load_backdrop(&ui, renderer, "backdrop.png");
    ui_load_sprite(&ui, renderer, "Scratch-Cat-Cool.png");

    // ── Game sprite ───────────────────────────────────────────────────────────
    Sprite gameSprite;
    gameSprite.id        = 1;
    gameSprite.name      = "Cat";
    gameSprite.x         = 0;
    gameSprite.y         = 0;
    gameSprite.direction = 0;
    gameSprite.size      = 100;
    gameSprite.isVisible = true;
    gameSprite.firstBlock = nullptr;
    sound_manager_init(gameSprite.soundManager);
    ui_set_sprite(&ui, &gameSprite);

    // ── Project / save state ──────────────────────────────────────────────────
    ProjectState projectState;
    projectState.projectName = "MyProject";
    std::string savePath = "project.scratch";

    // ── Execution state ───────────────────────────────────────────────────────
    bool   running          = true;
    Uint32 lastExecTime     = SDL_GetTicks();
    const Uint32 execInterval = 100;
    size_t currentBlockIndex  = 0;
    std::vector<Block> blocksToExecute;
    bool   isExecuting       = false;

    SDL_Event event;
    while (running) {
        // ── Event loop ────────────────────────────────────────────────────────
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                running = false;

            if (event.type == SDL_MOUSEBUTTONDOWN) {
                ui_handle_click(&ui, event.button.x, event.button.y);

                if (ui.saveClicked) {
                    projectState.blocks.clear();
                    for (const auto& item : ui_get_sequence(&ui)) {
                        BlockState bs;
                        bs.blockId     = item.blockId;
                        bs.category    = item.category;
                        bs.displayName = item.displayName;
                        bs.number1     = item.number1;
                        bs.number2     = item.number2;
                        bs.text1       = item.text1;
                        bs.text2       = item.text2;
                        projectState.blocks.push_back(bs);
                    }

                    projectState.spriteX         = gameSprite.x;
                    projectState.spriteY         = gameSprite.y;
                    projectState.spriteDirection = gameSprite.direction;
                    projectState.spriteSize      = gameSprite.size;
                    projectState.spriteVisible   = gameSprite.isVisible;

                    file_menu_save(projectState, savePath);
                    ui.saveClicked = false;   // reset flag
                }

                if (ui.loadClicked) {
                    if (file_menu_load(projectState, savePath)) {
                        ui_clear_sequence(&ui);

                        for (const auto& bs : projectState.blocks) {
                            CodeItem item;
                            item.blockId     = bs.blockId;
                            item.category    = bs.category;
                            item.displayName = bs.displayName;
                            item.number1     = bs.number1;
                            item.number2     = bs.number2;
                            item.text1       = bs.text1;
                            item.text2       = bs.text2;
                            ui_add_to_sequence(&ui, item);
                        }

                        gameSprite.x         = projectState.spriteX;
                        gameSprite.y         = projectState.spriteY;
                        gameSprite.direction = projectState.spriteDirection;
                        gameSprite.size      = projectState.spriteSize;
                        gameSprite.isVisible = projectState.spriteVisible;

                        ui_set_sprite_visible(&ui, gameSprite.isVisible);
                        ui_set_sprite_size(&ui, gameSprite.size);
                    }

                    ui.loadClicked = false;
                }

//                if (ui.soundButtonClicked) {
//                    sound_play(&gameSprite.soundManager, "meow.wav");
//                    ui.soundButtonClicked = false;
//                }

                if (ui_was_reset_clicked(&ui)) {
                    gameSprite.x         = 0;
                    gameSprite.y         = 0;
                    gameSprite.direction = 0;
                    gameSprite.size      = 100;
                    gameSprite.isVisible = true;
                    ui_reset_sprite_pos(&ui);
                    ui_set_sprite_visible(&ui, true);
                    ui_set_sprite_size(&ui, 100);
                    ui_reset_reset_clicked(&ui);
                }

                if (ui_was_start_clicked(&ui)) {
                    blocksToExecute  = ui_get_blocks_for_exec(&ui);
                    currentBlockIndex = 0;
                    isExecuting       = !blocksToExecute.empty();
                    ui_reset_start_clicked(&ui);
                }
            }

            if (event.type == SDL_MOUSEMOTION)
                ui_handle_mouse_move(&ui, event.motion.x, event.motion.y);

            if (event.type == SDL_MOUSEBUTTONUP) {
                ui_handle_mouse_up(&ui);
                // Sync sprite position after drag
                SDL_Rect  sr       = ui_get_sprite_rect(&ui);
                SDL_Point stagePos = ui_screen_to_stage(&ui,
                                                        sr.x + sr.w/2,
                                                        sr.y + sr.h/2);
                gameSprite.x = stagePos.x;
                gameSprite.y = stagePos.y;
            }

            if (event.type == SDL_TEXTINPUT)
                ui_handle_text_input(&ui, event.text.text);

            if (event.type == SDL_KEYDOWN) {
                ui_handle_key_down(&ui, event.key.keysym.sym);

                // Ctrl+S → Save
                if (event.key.keysym.sym == SDLK_s &&
                    SDL_GetModState() & KMOD_CTRL)
                {
                    projectState.blocks.clear();
                    for (const auto& item : ui_get_sequence(&ui)) {
                        BlockState bs;
                        bs.blockId      = item.blockId;
                        bs.category     = item.category;
                        bs.displayName  = item.displayName;
                        bs.number1      = item.number1;
                        bs.number2      = item.number2;
                        bs.text1        = item.text1;
                        bs.text2        = item.text2;
                        projectState.blocks.push_back(bs);
                    }
                    projectState.spriteX         = gameSprite.x;
                    projectState.spriteY         = gameSprite.y;
                    projectState.spriteDirection = gameSprite.direction;
                    projectState.spriteSize      = gameSprite.size;
                    projectState.spriteVisible   = gameSprite.isVisible;
                    projectState.hasUnsavedChanges = true;
                    file_menu_save(projectState, savePath);
                    std::cout << "Project saved!" << std::endl;
                }

                // Ctrl+L → Load
                if (event.key.keysym.sym == SDLK_l &&
                    SDL_GetModState() & KMOD_CTRL)
                {
                    if (file_menu_load(projectState, savePath)) {
                        ui_clear_sequence(&ui);
                        for (const auto& bs : projectState.blocks) {
                            CodeItem item;
                            item.blockId     = bs.blockId;
                            item.category    = bs.category;
                            item.displayName = bs.displayName;
                            item.number1     = bs.number1;
                            item.number2     = bs.number2;
                            item.text1       = bs.text1;
                            item.text2       = bs.text2;
                            ui_add_to_sequence(&ui, item);
                        }
                        gameSprite.x         = projectState.spriteX;
                        gameSprite.y         = projectState.spriteY;
                        gameSprite.direction = projectState.spriteDirection;
                        gameSprite.size      = projectState.spriteSize;
                        gameSprite.isVisible = projectState.spriteVisible;
                        ui_set_sprite_visible(&ui, gameSprite.isVisible);
                        ui_set_sprite_size(&ui, gameSprite.size);
                        std::cout << "Project loaded!" << std::endl;
                    }
                }
            }
        }

        // ── Block execution ───────────────────────────────────────────────────
        Uint32 now = SDL_GetTicks();
        if (isExecuting && now - lastExecTime > execInterval) {
            if (currentBlockIndex < blocksToExecute.size()) {
                std::vector<Block> single = {blocksToExecute[currentBlockIndex]};
                Block* blockList = createBlockList(single);
                executeBlocks(blockList, &gameSprite);
                ui.executionLog.push_back("Executed block: " + std::to_string(currentBlockIndex));                deleteBlockList(blockList);

                ui_set_sprite_screen_pos(&ui, gameSprite.x, gameSprite.y);
                ui_set_sprite_visible(&ui, gameSprite.isVisible);
                ui_set_sprite_size(&ui, gameSprite.size);

                currentBlockIndex++;
            } else {
                isExecuting       = false;
                currentBlockIndex = 0;
            }
            lastExecTime = now;
        }

        // ── Sync sprite info to info bar ──────────────────────────────────────
        ui_update_sprite_info(&ui,
                              gameSprite.x, gameSprite.y,
                              gameSprite.size, gameSprite.direction);

        // ── Render ────────────────────────────────────────────────────────────
        int w, h;
        SDL_GetWindowSize(window, &w, &h);
        ui_update_layout(&ui, w, h);

        SDL_RenderClear(renderer);

        ui_render(&ui, renderer);
        SDL_RenderPresent(renderer);
    }

    ui_destroy(&ui);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
    return 0;
}