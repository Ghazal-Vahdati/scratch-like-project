#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <cmath>
#include "ui.h"
#include "engine.h"
#include "model/ProjectState.h"
#include "file/FileMenu.h"
#include "Setting_Panel.h"
#include "sound/SoundManager.h"
#include "VariablesPanel.h"

const int WINDOW_WIDTH  = 1000;
const int WINDOW_HEIGHT = 700;

// Global UI pointer so engine (looks_blocks etc.) can drive bubbles/costumes
UI* g_ui = nullptr;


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
    g_ui = &ui; // allow engine functions to call UI
    // Load all available backdrops into numbered slots (slot 0 = backdrop 1 in Scratch)
    ui_load_backdrop_slot(&ui, renderer, 0, "backdrop1.jpg");
    ui_load_backdrop_slot(&ui, renderer, 1, "backdrop2.jpg");
    ui_load_backdrop_slot(&ui, renderer, 2, "backdrop3.png");
    ui_set_active_backdrop(&ui, 1); // start on backdrop 1
    ui_load_sprite(&ui, renderer, "Scratch-Cat-Cool.png");
    // Load costumes into slots (slot 0 = costume 1, etc.)
    ui_load_costume_slot(&ui, renderer, 0, "Scratch-Cat-Cool.png");
    // Add more costume slots here if you have additional costume images:
    // ui_load_costume_slot(&ui, renderer, 1, "Scratch-Cat-Cool2.png");
    SDL_Texture* spr2tex = IMG_LoadTexture(renderer, "sprite2.png");
    setting_set_sprite_slot(&ui.settingPanel, 1, "Sprite2", "sprite2.png",
                            spr2tex, 80, 0, 0.3, 0.0, true);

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
    gameSprite.backdrop          = 1;  // start on backdrop 1
    gameSprite.numberOfBackdrops = 3;  // we have 3 backdrop files
    gameSprite.costume           = 1;  // start on costume 1
    gameSprite.numberOfCostumes  = 1;  // update if you add more costume images
    sound_manager_init(gameSprite.soundManager);
    ui_set_sprite(&ui, &gameSprite);

    Sprite gameSprite2;
    gameSprite2.x = 80;
    gameSprite2.id        = 2;
    gameSprite2.name      = "Sprite2";
    gameSprite2.x         = 50;
    gameSprite2.y         = 0;
    gameSprite2.size = 100;
    gameSprite2.isVisible = true;
    gameSprite2.firstBlock = nullptr;
    sound_manager_init(gameSprite2.soundManager);

    Sprite* sprites[2] = { &gameSprite, &gameSprite2 };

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
                if (ui.variablesPanelOpen && vp_handle_event(&ui.variablesPanel, &event)) {

                } else {
                    ui_handle_click(&ui, event.button.x, event.button.y);
                }

                // Handle backdrop browse request from settings panel
                if (ui.settingPanel.browseRequested) {
                    ui.settingPanel.browseRequested = false;
                    // Load a new backdrop into whichever slot is active
                    std::string path = "backdrop2.jpg";  // replace with a file dialog later
                    SDL_Texture* full  = IMG_LoadTexture(renderer, path.c_str());
                    SDL_Texture* thumb = IMG_LoadTexture(renderer, path.c_str());
                    int slot = ui.settingPanel.activeBg;
                    setting_set_bg_slot(&ui.settingPanel, slot, "Custom BG", path, thumb, full);
                    // Also apply it to the stage immediately
                    if (ui.backdropTexture) SDL_DestroyTexture(ui.backdropTexture);
                    ui.backdropTexture = IMG_LoadTexture(renderer, path.c_str());
                    ui.backdropLoaded  = (ui.backdropTexture != nullptr);
                }

                // When user clicks a BG slot thumbnail to activate it, apply to stage
                static int lastActiveBg = -1;
                if (ui.settingPanel.activeBg != lastActiveBg) {
                    lastActiveBg = ui.settingPanel.activeBg;
                    SDL_Texture* full = ui.settingPanel.bgs[ui.settingPanel.activeBg].full;
                    if (full) {
                        ui.backdropTexture = full;  // point to the already-loaded texture
                        ui.backdropLoaded  = true;
                    }
                }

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
                    blocksToExecute   = ui_get_blocks_for_exec(&ui);
                    currentBlockIndex = 0;
                    isExecuting       = !blocksToExecute.empty();
                    g_isRunning       = true;  // reset stop flag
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

            if (event.type == SDL_TEXTINPUT) {
                if (!vp_handle_event(&ui.variablesPanel, &event))
                    ui_handle_text_input(&ui, event.text.text);
            }

            if (event.type == SDL_KEYDOWN) {
                if (!vp_handle_event(&ui.variablesPanel, &event))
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
        // Update global keyboard state for sensing blocks
        g_keyboardState = SDL_GetKeyboardState(nullptr);

        // Clear broadcast queue (consumed at end of each frame)
        g_broadcastQueue.clear();

        Uint32 now = SDL_GetTicks();
        if (isExecuting && !g_isPaused && now - lastExecTime > execInterval) {
            if (!g_isRunning) {
                // Stop All was triggered
                isExecuting       = false;
                currentBlockIndex = 0;
            } else if (currentBlockIndex < blocksToExecute.size()) {
                std::vector<Block> single = {blocksToExecute[currentBlockIndex]};
                Block* blockList = createBlockList(single);
                Sprite* active = sprites[ui.activeSprite];
                executeBlocks(blockList, active);
                if (ui.variablesPanelOpen)
                    vp_update_from_sprite(&ui.variablesPanel);
                // Sync sprite position (looks_blocks now directly drive visible/size/backdrop/bubble)
                ui_set_sprite_screen_pos(&ui, active->x, active->y);
                currentBlockIndex++;

            } else {
                isExecuting       = false;
                currentBlockIndex = 0;
            }
            lastExecTime = now;
        }

        // ── Sync sprite info to info bar ──────────────────────────────────────
        int active = ui.activeSprite;
        // If user is currently editing a field in the settings panel, read BACK
        // from the panel into the sprite so edits are applied in real-time.
        bool panelEditing = (ui.settingPanel.open && ui.settingPanel.editField != EDIT_NONE);
        if (panelEditing) {
            Sprite* activeSprite = sprites[active];
            const spriteInfo& si = ui.settingPanel.sprites[active];
            activeSprite->x         = si.x;
            activeSprite->y         = si.y;
            activeSprite->size      = si.size * 100.0;
            activeSprite->direction = si.rotation * M_PI / 180.0;
            activeSprite->isVisible = si.visible;
            // Apply position to screen
            ui_set_sprite_screen_pos(&ui, activeSprite->x, activeSprite->y);
            ui_set_sprite_visible(&ui, activeSprite->isVisible);
            ui_set_sprite_size(&ui, activeSprite->size);
        } else {
            // Normal flow: push sprite state to the panel display
            ui_update_sprite_info(&ui,
                                  sprites[active]->x,
                                  sprites[active]->y,
                                  sprites[active]->size,
                                  sprites[active]->direction);
        }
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