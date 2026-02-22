#include "ui.h"
#include <iostream>
#include <algorithm>
#include <map>
#include <cmath>
#include "structures.h"
#include "blocks_common.h"
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <fstream>
#include <cstring>

// ── Internal helpers ─────────────────────────────────────────────────────────

static bool ui_point_in_rect(int x, int y, const SDL_Rect& r) {
    return (x >= r.x && x <= r.x + r.w &&
            y >= r.y && y <= r.y + r.h);
}

static bool ui_is_long_text(const std::string& text) {
    return text.length() > 12;
}

static void ui_draw_text(UI* ui, SDL_Renderer* renderer,
                         const std::string& text,
                         int x, int y,
                         SDL_Color color = {255,255,255,255},
                         int fontSize = 16)
{
    TTF_Font* selectedFont = ui->fontNormal;
    if (fontSize == 12 || (fontSize == 16 && ui_is_long_text(text)))
        selectedFont = ui->fontSmall;
    else if (fontSize == 20)
        selectedFont = ui->fontLarge;

    if (!selectedFont || text.empty()) return;

    SDL_Surface* surface = TTF_RenderText_Blended(selectedFont, text.c_str(), color);
    if (!surface) return;

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture) {
        SDL_Rect dest = {x, y, surface->w, surface->h};
        SDL_RenderCopy(renderer, texture, nullptr, &dest);
        SDL_DestroyTexture(texture);
    }
    SDL_FreeSurface(surface);
}

static void ui_init_categories(UI* ui) {
    ui->categories.clear();

    struct CatData { std::string name; SDL_Color color; };
    std::vector<CatData> data = {
            {"motion",    {76,151,255,255}},
            {"looks",     {153,102,255,255}},
            {"sound",     {207,99,207,255}},
            {"events",    {255,191,0,255}},
            {"control",   {255,171,25,255}},
            {"sensing",   {92,177,214,255}},
            {"operators", {89,192,89,255}},
            {"variables", {255,140,26,255}}
    };

    int size    = 70;
    int spacing = 15;
    int startY  = 20;

    for (int i = 0; i < (int)data.size(); i++) {
        SDL_Rect r = {
                ui->categoryPanel.x + 20,
                startY + i * (size + spacing),
                size, size
        };
        ui->categories.push_back({r, data[i].name, data[i].color});
    }
}

static void ui_init_code_buttons(UI* ui) {
    ui->codeButtons.clear();

    std::vector<BlockData> allBlocks = getAllBlocks();
    std::map<std::string, std::vector<BlockData>> byCategory;
    for (const auto& b : allBlocks)
        byCategory[b.category].push_back(b);

    int startX      = ui->codeBlocksArea.x + 10;
    int buttonWidth = 200;
    int buttonHeight= 35;
    int spacing     = 5;

    for (const auto& pair : byCategory) {
        int currentY = 20;
        for (const auto& block : pair.second) {
            SDL_Rect r = {startX, currentY, buttonWidth, buttonHeight};
            ui->codeButtons.push_back({
                                              r,
                                              block.id,
                                              block.category,
                                              block.displayName,
                                              block.color,
                                              block.defaultNumber1,
                                              block.defaultNumber2,
                                              block.defaultText1,
                                              block.defaultText2
                                      });
            currentY += buttonHeight + spacing;
        }
    }
}

// ── Lifecycle ─────────────────────────────────────────────────────────────────

void ui_init(UI* ui, int width, int height) {

    ui->activeCategory       = "none";
    ui->currentSprite        = nullptr;
    ui->spriteTexture        = nullptr;
    ui->spriteLoaded         = false;
    ui->spriteRect           = {0,0,0,0};
    ui->spriteSrcRect        = {0,0,0,0};
    ui->spriteWidth          = 0;
    ui->spriteHeight         = 0;
    ui->spriteScale          = 0.25f;
    ui->spriteYOffset        = -80;
    ui->isVisible            = true;
    ui->isDragging           = false;
    ui->dragOffsetX          = 0;
    ui->dragOffsetY          = 0;
    ui->isDraggingBlock      = false;
    ui->draggingBlockIndex   = -1;
    ui->blockDragOffsetY     = 0;
    ui->ghostY               = 0;
    ui->displayX             = 0;
    ui->displayY             = 0;
    ui->displaySize          = 100;
    ui->displayDirection     = 0;
    ui->settingPanelOpen     = false;
    ui->settingPanelInitialized = false;
    ui->variablesPanelOpen   = false;
    ui->editingBlockIndex    = -1;
    ui->editingField         = -1;
    ui->editActive           = false;
    ui->startClicked         = false;
    ui->resetClicked         = false;
    ui->saveClicked  = false;
    ui->loadClicked  = false;
    ui->logPanelOpen = false;

    ui->backdropTexture = nullptr;
    ui->backdropLoaded  = false;

    ui->soundEnabled = true;
    ui->soundButtonClicked = false;

    if (TTF_Init() == -1) {
        std::cerr << "SDL_ttf init failed: " << TTF_GetError() << std::endl;
        ui->fontNormal = ui->fontSmall = ui->fontLarge = nullptr;
    } else {
        ui->fontNormal = TTF_OpenFont("C:/Windows/Fonts/arial.ttf", 16);
        ui->fontSmall  = TTF_OpenFont("C:/Windows/Fonts/arial.ttf", 12);
        ui->fontLarge  = TTF_OpenFont("C:/Windows/Fonts/arialbd.ttf", 20);
    }

    ui_update_layout(ui, width, height);

}

void ui_destroy(UI* ui) {
    if (ui->spriteTexture) SDL_DestroyTexture(ui->spriteTexture);
    if (ui->fontNormal)    TTF_CloseFont(ui->fontNormal);
    if (ui->fontSmall)     TTF_CloseFont(ui->fontSmall);
    if (ui->fontLarge)     TTF_CloseFont(ui->fontLarge);
    TTF_Quit();
    if (ui->backdropTexture) SDL_DestroyTexture(ui->backdropTexture);
}

void ui_update_layout(UI* ui, int w, int h) {
    ui->categoryPanel = {0, 0, w * 15 / 100, h};
    ui->codePanel     = {w * 15 / 100, 0, w * 45 / 100, h};
    ui->stagePanel    = {w * 60 / 100, 0, w * 40 / 100, h};

    ui->codeBlocksArea = {
            ui->codePanel.x,
            ui->codePanel.y,
            ui->codePanel.w / 2,
            ui->codePanel.h
    };
    ui->sequenceArea = {
            ui->codePanel.x + ui->codePanel.w / 2,
            ui->codePanel.y,
            ui->codePanel.w / 2,
            ui->codePanel.h
    };

    ui->clearButton = {
            ui->sequenceArea.x + 10,
            ui->sequenceArea.y + 10,
            60, 30
    };
    ui->startButton = {
            ui->clearButton.x + ui->clearButton.w + 10,
            ui->clearButton.y,
            60, 30
    };
    ui->resetButton = {
            ui->startButton.x + ui->startButton.w + 10,
            ui->startButton.y,
            60, 30
    };
    ui->settingsButton = {
            ui->stagePanel.x + ui->stagePanel.w - 110,
            ui->stagePanel.y + ui->stagePanel.h - 35,
            100, 28
    };
    ui->variablesButton = {
            ui->stagePanel.x + ui->stagePanel.w - 220,
            ui->stagePanel.y + ui->stagePanel.h - 35,
            100, 28
    };
    ui->saveButton = {
            ui->stagePanel.x + 20,
            ui->stagePanel.y + ui->stagePanel.h - 35,
            80, 28
    };

    ui->loadButton = {
            ui->saveButton.x + 90,
            ui->saveButton.y,
            80, 28
    };

    ui->logButton = {
            ui->loadButton.x + 90,
            ui->loadButton.y,
            80, 28
    };

    if (!ui->settingPanelInitialized) {
        setting_init(&ui->settingPanel, nullptr, ui->fontSmall);
        ui->settingPanel.open = false;
        ui->settingPanelInitialized = true;
    }
    ui->settingPanel.font = ui->fontSmall;

    const int panelW = 300;
    ui->settingPanel.bounds.w = panelW;
    ui->settingPanel.bounds.x = ui->stagePanel.x + ui->stagePanel.w - panelW - 5;
    ui->settingPanel.bounds.h = 350;
    ui->settingPanel.bounds.y = ui->stagePanel.y + ui->stagePanel.h
                                - ui->settingPanel.bounds.h - 40;

    ui_init_categories(ui);
    ui_init_code_buttons(ui);
}

// ── Rendering ─────────────────────────────────────────────────────────────────

void ui_render(UI* ui, SDL_Renderer* renderer) {
    // Panel backgrounds
    SDL_SetRenderDrawColor(renderer, 220,220,220,255);
    SDL_RenderFillRect(renderer, &ui->categoryPanel);
    SDL_SetRenderDrawColor(renderer, 200,220,255,255);
    SDL_RenderFillRect(renderer, &ui->codePanel);
    SDL_SetRenderDrawColor(renderer, 255,255,255,255);
    SDL_RenderFillRect(renderer, &ui->stagePanel);

    if (ui->backdropLoaded && ui->backdropTexture) {
        SDL_RenderCopy(renderer,
                       ui->backdropTexture,
                       nullptr,
                       &ui->stagePanel);
    }

    // Sprite
    if (ui->spriteLoaded && ui->spriteTexture && ui->isVisible)
        SDL_RenderCopy(renderer, ui->spriteTexture, &ui->spriteSrcRect, &ui->spriteRect);

    SDL_SetRenderDrawColor(renderer, 180,220,255,255);
    SDL_RenderFillRect(renderer, &ui->codeBlocksArea);
    SDL_SetRenderDrawColor(renderer, 210,210,210,255);
    SDL_RenderFillRect(renderer, &ui->sequenceArea);

    // Category buttons
    for (auto& cat : ui->categories) {
        if (cat.name == ui->activeCategory) {
            SDL_SetRenderDrawColor(renderer, 255,255,255,255);
            SDL_Rect hi = {cat.rect.x-2, cat.rect.y-2, cat.rect.w+4, cat.rect.h+4};
            SDL_RenderDrawRect(renderer, &hi);
        }
        SDL_SetRenderDrawColor(renderer, cat.color.r, cat.color.g, cat.color.b, 255);
        SDL_RenderFillRect(renderer, &cat.rect);
        ui_draw_text(ui, renderer, cat.name,
                     cat.rect.x + 5, cat.rect.y + cat.rect.h/2 - 8,
                     {255,255,255,255}, 14);
    }

    // Code-block palette (active category only)
    for (auto& btn : ui->codeButtons) {
        if (btn.category != ui->activeCategory) continue;
        SDL_SetRenderDrawColor(renderer, btn.color.r, btn.color.g, btn.color.b, 255);
        SDL_RenderFillRect(renderer, &btn.rect);
        int fs = ui_is_long_text(btn.name) ? 10 : 14;
        ui_draw_text(ui, renderer, btn.name,
                     btn.rect.x + 5, btn.rect.y + 8,
                     {255,255,255,255}, fs);
    }

    // Sequence blocks
    int y = ui->sequenceArea.y + 55;
    for (int i = 0; i < (int)ui->sequence.size(); i++) {
        auto& item = ui->sequence[i];

        // Ghost while dragging
        if (ui->isDraggingBlock && i == ui->draggingBlockIndex) {
            SDL_Rect ghost = {ui->sequenceArea.x + 10, ui->ghostY, 200, 30};
            SDL_SetRenderDrawColor(renderer, 150,150,150,150);
            SDL_RenderFillRect(renderer, &ghost);
            ui_draw_text(ui, renderer, item.displayName,
                         ghost.x + 5, ghost.y + 7, {255,255,255,255}, 12);
            y += 35;
            continue;
        }

        SDL_Color color = {180,180,180,255};
        for (auto& btn : ui->codeButtons)
            if (btn.category == item.category) { color = btn.color; break; }

        bool isEditing = (ui->editActive && ui->editingBlockIndex == i);
        SDL_Rect blockRect = {ui->sequenceArea.x + 10, y, 200, 30};

        if (isEditing) {
            SDL_SetRenderDrawColor(renderer, 255,255,200,255);
            SDL_RenderFillRect(renderer, &blockRect);
            SDL_SetRenderDrawColor(renderer, 30,120,255,255);
            SDL_RenderDrawRect(renderer, &blockRect);
            std::string prompt = (item.hasText1 && !item.hasNumber1) ? "Text: " : "Value: ";
            ui_draw_text(ui, renderer, prompt + ui->editBuf + "|",
                         blockRect.x + 6, blockRect.y + 7, {0,0,0,255}, 11);
        } else {
            SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255);
            SDL_RenderFillRect(renderer, &blockRect);

            // Draw block name
            int nameX = blockRect.x + 5;
            int nameWidth = 120; // Reserve space for values

            // Handle two number inputs (like "go to x: y:")
            if (item.hasNumber1 && item.hasNumber2) {
                // Draw block name
                ui_draw_text(ui, renderer, item.displayName,
                             nameX, blockRect.y + 7, {255,255,255,255}, 12);

                // Draw separator line
                SDL_SetRenderDrawColor(renderer, 0,0,0,50);
                SDL_RenderDrawLine(renderer,
                                   blockRect.x+125, blockRect.y+5,
                                   blockRect.x+125, blockRect.y+blockRect.h-5);

                // Format numbers
                auto fmt = [](double v) {
                    std::string s = std::to_string(v);
                    if (s.find('.') != std::string::npos) {
                        s.erase(s.find_last_not_of('0') + 1);
                        if (s.back() == '.') s.pop_back();
                    }
                    return s;
                };

                std::string num1Str = fmt(item.number1);
                std::string num2Str = fmt(item.number2);

                // Draw first number field background - smaller
                SDL_Rect num1Bg = {blockRect.x + 140, blockRect.y + 5, 25, 20};
                SDL_SetRenderDrawColor(renderer, 255,255,255,100);
                SDL_RenderFillRect(renderer, &num1Bg);
                SDL_SetRenderDrawColor(renderer, 0,0,0,100);
                SDL_RenderDrawRect(renderer, &num1Bg);

                // Draw second number field background - smaller
                SDL_Rect num2Bg = {blockRect.x + 170, blockRect.y + 5, 25, 20};
                SDL_SetRenderDrawColor(renderer, 255,255,255,100);
                SDL_RenderFillRect(renderer, &num2Bg);
                SDL_SetRenderDrawColor(renderer, 0,0,0,100);
                SDL_RenderDrawRect(renderer, &num2Bg);

                // Draw numbers - adjusted position for smaller boxes
                ui_draw_text(ui, renderer, num1Str,
                             num1Bg.x + 3, num1Bg.y + 3, {0,0,0,255}, 8);
                ui_draw_text(ui, renderer, num2Str,
                             num2Bg.x + 3, num2Bg.y + 3, {0,0,0,255}, 8);
            }
            //Handle single value
            else {
                std::string valueDisplay;
                if (item.hasNumber1 || item.hasNumber2) {
                    auto fmt = [](double v) {
                        std::string s = std::to_string(v);
                        if (s.find('.') != std::string::npos) {
                            s.erase(s.find_last_not_of('0') + 1);
                            if (s.back() == '.') s.pop_back();
                        }
                        return s;
                    };
                    if (item.hasNumber1 && item.hasNumber2)
                        valueDisplay = fmt(item.number1) + ", " + fmt(item.number2);
                    else if (item.hasNumber1)
                        valueDisplay = fmt(item.number1);
                    else
                        valueDisplay = fmt(item.number2);
                } else if (item.hasText1 && !item.text1.empty()) {
                    valueDisplay = item.text1;
                }

                if (!valueDisplay.empty()) {
                    ui_draw_text(ui, renderer, item.displayName,
                                 blockRect.x + 5, blockRect.y + 7, {255,255,255,255}, 12);
                    SDL_SetRenderDrawColor(renderer, 0,0,0,50);
                    SDL_RenderDrawLine(renderer,
                                       blockRect.x+130, blockRect.y+5,
                                       blockRect.x+130, blockRect.y+blockRect.h-5);

                    // Draw value field background
                    SDL_Rect valueBg = {blockRect.x + 135, blockRect.y + 3, 60, 24};
                    SDL_SetRenderDrawColor(renderer, 255,255,255,100);
                    SDL_RenderFillRect(renderer, &valueBg);
                    SDL_SetRenderDrawColor(renderer, 0,0,0,100);
                    SDL_RenderDrawRect(renderer, &valueBg);

                    int vfs = (int)valueDisplay.length() > 8 ? 8 : 9;
                    ui_draw_text(ui, renderer, valueDisplay,
                                 valueBg.x + 2, valueBg.y + 4, {0,0,0,255}, vfs);
                } else {
                    int fs = (item.displayName.length() > 18) ? 10 : 12;
                    ui_draw_text(ui, renderer, item.displayName,
                                 blockRect.x + 5, blockRect.y + 7, {255,255,255,255}, fs);
                }
            }
        }

        // Delete button
        SDL_Rect deleteBtn = {ui->sequenceArea.x + 214, y + 7, 16, 16};
        SDL_SetRenderDrawColor(renderer, 200,50,50,255);
        SDL_RenderFillRect(renderer, &deleteBtn);
        ui_draw_text(ui, renderer, "X", deleteBtn.x+4, deleteBtn.y+2, {255,255,255,255}, 9);

        y += 35;
    }

    // Control buttons
    SDL_SetRenderDrawColor(renderer, 180,32,65,255);
    SDL_RenderFillRect(renderer, &ui->clearButton);
    ui_draw_text(ui, renderer, "Clear", ui->clearButton.x+12, ui->clearButton.y+7, {255,255,255,255}, 12);

    SDL_SetRenderDrawColor(renderer, 62,180,137,255);
    SDL_RenderFillRect(renderer, &ui->startButton);
    ui_draw_text(ui, renderer, "Start", ui->startButton.x+12, ui->startButton.y+7, {255,255,255,255}, 12);

    SDL_SetRenderDrawColor(renderer, 200,173,127,255);
    SDL_RenderFillRect(renderer, &ui->resetButton);
    ui_draw_text(ui, renderer, "Reset", ui->resetButton.x+12, ui->resetButton.y+7, {255,255,255,255}, 12);

    // Vertical welcome text
    const std::string welcome = "WELCOME TO SHARIF EE DEPARTMENT";
    int startX = 115, startY = 35;
    for (size_t i = 0; i < welcome.size(); i++) {
        if (welcome[i] == ' ') { startY += 15; continue; }
        ui_draw_text(ui, renderer, std::string(1, welcome[i]),
                     startX, startY + (int)i * 18, {0,0,0,255}, 10);
    }

    // Stage label
    ui_draw_text(ui, renderer, "Stage",
                 ui->stagePanel.x + ui->stagePanel.w - 60,
                 ui->stagePanel.y + 5, {80,80,80,255}, 12);

    // Bottom info bar
    SDL_Rect bottomBar = {
            ui->stagePanel.x,
            ui->stagePanel.y + ui->stagePanel.h - 80,
            ui->stagePanel.w, 44
    };
    SDL_SetRenderDrawColor(renderer, 230,230,230,255);
    SDL_RenderFillRect(renderer, &bottomBar);
    SDL_SetRenderDrawColor(renderer, 180,180,180,255);
    SDL_RenderDrawRect(renderer, &bottomBar);

    ui_draw_text(ui, renderer, "x: "    + std::to_string((int)ui->displayX),
                 bottomBar.x+8,   bottomBar.y+6,  {0,0,0,255}, 12);
    ui_draw_text(ui, renderer, "y: "    + std::to_string((int)ui->displayY),
                 bottomBar.x+90,  bottomBar.y+6,  {0,0,0,255}, 12);
    ui_draw_text(ui, renderer, "Size: " + std::to_string((int)ui->displaySize),
                 bottomBar.x+175, bottomBar.y+6,  {0,0,0,255}, 12);
    int dirDeg = (int)(ui->displayDirection * 180.0 / M_PI);
    dirDeg = (dirDeg % 360 + 360) % 360;
    ui_draw_text(ui, renderer, "Dir: " + std::to_string(dirDeg) + "d",
                 bottomBar.x+8,   bottomBar.y+24, {0,0,0,255}, 12);
    ui_draw_text(ui, renderer, ui->isVisible ? "Visible" : "Hidden",
                 bottomBar.x+175, bottomBar.y+24, {0,0,0,255}, 12);

    // Settings button + panel
    SDL_SetRenderDrawColor(renderer,
                           ui->settingPanel.open ? 40 : 70,
                           ui->settingPanel.open ? 80 : 100,
                           160, 255);
    SDL_RenderFillRect(renderer, &ui->settingsButton);
    ui_draw_text(ui, renderer,
                 ui->settingPanel.open ? "Settings [ON]" : "Settings",
                 ui->settingsButton.x+6, ui->settingsButton.y+6, {255,255,255,255}, 12);

    ui->settingPanel.renderer = renderer;
    if (ui->settingPanel.open)
        setting_render(&ui->settingPanel);

    // Variables button + panel
    SDL_SetRenderDrawColor(renderer,
                           ui->variablesPanelOpen ? 40 : 70,
                           ui->variablesPanelOpen ? 80 : 100,
                           160, 255);
    SDL_RenderFillRect(renderer, &ui->variablesButton);
    ui_draw_text(ui, renderer,
                 ui->variablesPanelOpen ? "Variables [ON]" : "Variables",
                 ui->variablesButton.x+6, ui->variablesButton.y+6, {255,255,255,255}, 12);

    if (ui->variablesPanelOpen)
        vp_render(&ui->variablesPanel);

    // Save Button
    SDL_SetRenderDrawColor(renderer, 70, 130, 180, 255);
    SDL_RenderFillRect(renderer, &ui->saveButton);
    ui_draw_text(ui, renderer, "Save",
                 ui->saveButton.x+10, ui->saveButton.y+6,
                 {255,255,255,255}, 12);

    // Load Button
    SDL_RenderFillRect(renderer, &ui->loadButton);
    ui_draw_text(ui, renderer, "Load",
                 ui->loadButton.x+10, ui->loadButton.y+6,
                 {255,255,255,255}, 12);

    // Log Button
    SDL_RenderFillRect(renderer, &ui->logButton);
    ui_draw_text(ui, renderer,
                 ui->logPanelOpen ? "Log [ON]" : "Log",
                 ui->logButton.x+10, ui->logButton.y+6,
                 {255,255,255,255}, 12);

    if (ui->logPanelOpen) {
        SDL_Rect logPanel = {
                ui->stagePanel.x + 10,
                ui->stagePanel.y + 10,
                ui->stagePanel.w - 20,
                120
        };

        SDL_SetRenderDrawColor(renderer, 30,30,30,220);
        SDL_RenderFillRect(renderer, &logPanel);

        int y = logPanel.y + 5;
        for (size_t i = 0; i < ui->executionLog.size(); i++) {
            ui_draw_text(ui, renderer,
                         ui->executionLog[i],
                         logPanel.x + 5, y,
                         {255,255,255,255}, 10);
            y += 14;
            if (y > logPanel.y + logPanel.h - 15) break;
        }
    }
}

// ── Input handling ────────────────────────────────────────────────────────────

void ui_handle_click(UI* ui, int mx, int my) {
    // Settings button
    if (ui_point_in_rect(mx, my, ui->settingsButton)) {
        if (ui->editActive) {
            ui->editActive = false; ui->editingBlockIndex = -1;
            ui->editingField = -1;  ui->editBuf.clear();
            SDL_StopTextInput();
        }
        ui->settingPanel.open = !ui->settingPanel.open;
        return;
    }

    if (ui_point_in_rect(mx, my, ui->soundButton)) {
        ui->soundButtonClicked = true;
        return;
    }

    // Forward to settings panel
    if (ui->settingPanel.open) {
        SDL_Event mock;
        mock.type = SDL_MOUSEBUTTONDOWN;
        mock.button.button = SDL_BUTTON_LEFT;
        mock.button.x = mx; mock.button.y = my;
        bool handled = setting_handle_event(&ui->settingPanel, &mock, ui->stagePanel);
        ui->isVisible = ui->settingPanel.sprites[0].visible;
        if (handled) return;
    }

    // Category switch
    for (auto& cat : ui->categories)
        if (ui_point_in_rect(mx, my, cat.rect))
            ui->activeCategory = cat.name;

    // Save
    if (ui_point_in_rect(mx, my, ui->saveButton)) {
        ui->saveClicked = true;
        return;
    }

    // Load
    if (ui_point_in_rect(mx, my, ui->loadButton)) {
        ui->loadClicked = true;
        return;
    }

    // Log toggle
    if (ui_point_in_rect(mx, my, ui->logButton)) {
        ui->logPanelOpen = !ui->logPanelOpen;
        return;
    }

    // Add block to sequence
    for (auto& btn : ui->codeButtons) {
        if (btn.category != ui->activeCategory) continue;
        if (!ui_point_in_rect(mx, my, btn.rect)) continue;

        CodeItem ci;
        ci.blockId     = btn.blockId;
        ci.category    = btn.category;
        ci.displayName = btn.name;
        ci.number1     = btn.defaultNumber1;
        ci.number2     = btn.defaultNumber2;
        ci.text1       = btn.defaultText1;
        ci.text2       = btn.defaultText2;
        for (const auto& bd : getAllBlocks()) {
            if (bd.id == btn.blockId) {
                ci.hasNumber1 = bd.hasNumber1;
                ci.hasNumber2 = bd.hasNumber2;
                ci.hasText1   = bd.hasText1;
                ci.hasText2   = bd.hasText2;
                break;
            }
        }
        ui->sequence.push_back(ci);
    }

    // Clear button
    if (ui_point_in_rect(mx, my, ui->clearButton))
        ui->sequence.clear();

    // Start / Reset buttons
    if (ui_point_in_rect(mx, my, ui->startButton)) {
        ui->startClicked = true;
        std::cout << "Start button clicked!" << std::endl;
    }
    if (ui_point_in_rect(mx, my, ui->resetButton)) {
        ui->resetClicked = true;
        std::cout << "Reset button clicked!" << std::endl;
    }

    // Variables button
    if (ui_point_in_rect(mx, my, ui->variablesButton)) {
        ui->variablesPanelOpen = !ui->variablesPanelOpen;
        if (ui->variablesPanelOpen && ui->currentSprite) {
            vp_set_sprite(&ui->variablesPanel, ui->currentSprite);
            vp_update_from_sprite(&ui->variablesPanel);
        }
        return;
    }

    // Sequence block interactions
    int y = ui->sequenceArea.y + 55;
    for (int i = 0; i < (int)ui->sequence.size(); i++) {
        CodeItem& item = ui->sequence[i];

        // Delete button
        SDL_Rect deleteBtn = {ui->sequenceArea.x + 214, y + 7, 16, 16};
        if (ui_point_in_rect(mx, my, deleteBtn)) {
            if (ui->editActive) {
                ui->editActive = false; ui->editingBlockIndex = -1;
                ui->editingField = -1;  ui->editBuf.clear();
                SDL_StopTextInput();
            }
            ui->sequence.erase(ui->sequence.begin() + i);
            return;
        }

        // Block rect
        SDL_Rect blockRect = {ui->sequenceArea.x + 10, y, 200, 30};

        // Handle two number inputs (like "go to x: y:")
        if (item.hasNumber1 && item.hasNumber2) {
            // First number field (left side) - smaller
            SDL_Rect num1Rect = {ui->sequenceArea.x + 140, y + 5, 25, 20};
            // Second number field (right side) - smaller
            SDL_Rect num2Rect = {ui->sequenceArea.x + 170, y + 5, 25, 20};

            if (ui_point_in_rect(mx, my, num1Rect)) {
                ui->editActive = true;
                ui->editingBlockIndex = i;
                ui->editingField = 0; // Number1
                ui->editBuf = std::to_string(item.number1);
                // Strip trailing zeros
                if (ui->editBuf.find('.') != std::string::npos) {
                    ui->editBuf.erase(ui->editBuf.find_last_not_of('0') + 1);
                    if (ui->editBuf.back() == '.') ui->editBuf.pop_back();
                }
                SDL_StartTextInput();
                return;
            }

            if (ui_point_in_rect(mx, my, num2Rect)) {
                ui->editActive = true;
                ui->editingBlockIndex = i;
                ui->editingField = 1; // Number2
                ui->editBuf = std::to_string(item.number2);
                // Strip trailing zeros
                if (ui->editBuf.find('.') != std::string::npos) {
                    ui->editBuf.erase(ui->editBuf.find_last_not_of('0') + 1);
                    if (ui->editBuf.back() == '.') ui->editBuf.pop_back();
                }
                SDL_StartTextInput();
                return;
            }
        }
            // Handle single number or text input
        else if (item.hasNumber1 || item.hasNumber2 || item.hasText1) {
            SDL_Rect valueRect = {ui->sequenceArea.x + 130, y + 3, 70, 24};

            if (ui_point_in_rect(mx, my, valueRect)) {
                ui->editActive = true;
                ui->editingBlockIndex = i;
                if (item.hasNumber1) {
                    ui->editingField = 0;
                    ui->editBuf = std::to_string(item.number1);
                } else if (item.hasNumber2) {
                    ui->editingField = 1;
                    ui->editBuf = std::to_string(item.number2);
                } else {
                    ui->editingField = 2;
                    ui->editBuf = item.text1;
                }
                // Strip trailing zeros from number display
                if (ui->editingField < 2 && ui->editBuf.find('.') != std::string::npos) {
                    ui->editBuf.erase(ui->editBuf.find_last_not_of('0') + 1);
                    if (ui->editBuf.back() == '.') ui->editBuf.pop_back();
                }
                SDL_StartTextInput();
                return;
            }
        }

        // Block drag (click on block but not on value area)
        if (ui_point_in_rect(mx, my, blockRect)) {
            if (ui->editActive) {
                ui->editActive = false; ui->editingBlockIndex = -1;
                ui->editingField = -1;  ui->editBuf.clear();
                SDL_StopTextInput();
            }
            ui->isDraggingBlock    = true;
            ui->draggingBlockIndex = i;
            ui->blockDragOffsetY   = my - y;
            ui->ghostY             = y;
            return;
        }

        y += 35;
    }

    // Sprite drag start
    if (ui->spriteLoaded && ui_point_in_rect(mx, my, ui->spriteRect)) {
        ui->isDragging  = true;
        ui->dragOffsetX = mx - ui->spriteRect.x;
        ui->dragOffsetY = my - ui->spriteRect.y;
    }
}

void ui_handle_mouse_move(UI* ui, int mx, int my) {
    SDL_Event mock;
    mock.type = SDL_MOUSEMOTION;
    mock.motion.x = mx; mock.motion.y = my;
    setting_handle_event(&ui->settingPanel, &mock, ui->stagePanel);

    if (ui->isDragging && ui->spriteLoaded) {
        ui->spriteRect.x = mx - ui->dragOffsetX;
        ui->spriteRect.y = my - ui->dragOffsetY;
        // Clamp within stage
        if (ui->spriteRect.x < ui->stagePanel.x)
            ui->spriteRect.x = ui->stagePanel.x;
        if (ui->spriteRect.y < ui->stagePanel.y)
            ui->spriteRect.y = ui->stagePanel.y;
        if (ui->spriteRect.x + ui->spriteRect.w > ui->stagePanel.x + ui->stagePanel.w)
            ui->spriteRect.x = ui->stagePanel.x + ui->stagePanel.w - ui->spriteRect.w;
        if (ui->spriteRect.y + ui->spriteRect.h > ui->stagePanel.y + ui->stagePanel.h)
            ui->spriteRect.y = ui->stagePanel.y + ui->stagePanel.h - ui->spriteRect.h;

        SDL_Point stagePos = ui_screen_to_stage(ui,
                                                ui->spriteRect.x + ui->spriteRect.w/2,
                                                ui->spriteRect.y + ui->spriteRect.h/2);
        ui->displayX = stagePos.x;
        ui->displayY = stagePos.y;
    }

    if (ui->isDraggingBlock)
        ui->ghostY = my - ui->blockDragOffsetY;
}

void ui_handle_mouse_up(UI* ui) {
    SDL_Event mock;
    mock.type = SDL_MOUSEBUTTONUP;
    mock.button.button = SDL_BUTTON_LEFT;
    mock.button.x = mock.button.y = 0;
    setting_handle_event(&ui->settingPanel, &mock, ui->stagePanel);

    if (ui->isDraggingBlock && ui->draggingBlockIndex >= 0) {
        int y        = ui->sequenceArea.y + 50;
        int newIndex = (int)ui->sequence.size() - 1;
        for (int i = 0; i < (int)ui->sequence.size(); i++) {
            if (ui->ghostY < y + 17) { newIndex = i; break; }
            y += 35;
        }
        if (newIndex != ui->draggingBlockIndex) {
            CodeItem item = ui->sequence[ui->draggingBlockIndex];
            ui->sequence.erase(ui->sequence.begin() + ui->draggingBlockIndex);
            if (newIndex > (int)ui->sequence.size())
                newIndex = (int)ui->sequence.size();
            ui->sequence.insert(ui->sequence.begin() + newIndex, item);
        }
        ui->isDraggingBlock    = false;
        ui->draggingBlockIndex = -1;
    }
    ui->isDragging = false;
}

void ui_handle_text_input(UI* ui, const char* text) {
    // 1. Settings panel has priority
    if (ui->settingPanel.open && ui->settingPanel.editField != EDIT_NONE) {
        SDL_Event e;
        e.type = SDL_TEXTINPUT;
        strncpy(e.text.text, text, SDL_TEXTINPUTEVENT_TEXT_SIZE - 1);
        e.text.text[SDL_TEXTINPUTEVENT_TEXT_SIZE - 1] = '\0';
        setting_handle_event(&ui->settingPanel, &e, ui->stagePanel);
        return;
    }
    // 2. Inline block editing
    if (ui->editActive && ui->editingBlockIndex >= 0 &&
        ui->editingBlockIndex < (int)ui->sequence.size())
    {
        for (const char* p = text; *p; ++p) {
            char c = *p;
            bool isDigit = (c >= '0' && c <= '9');
            bool isMinus = (c == '-' && ui->editBuf.empty());
            bool isDot   = (c == '.' && ui->editBuf.find('.') == std::string::npos
                            && (ui->editingField == 0 || ui->editingField == 1));
            bool isText  = (ui->editingField == 2 || ui->editingField == 3);
            if (isText) {
                if (ui->editBuf.size() < 64) ui->editBuf += c;
            } else if (isDigit || isMinus || isDot) {
                if (ui->editBuf.size() < 12) ui->editBuf += c;
            }
        }
    }
}

void ui_handle_key_down(UI* ui, SDL_Keycode key) {
    // 1. Settings panel has priority
    if (ui->settingPanel.open && ui->settingPanel.editField != EDIT_NONE) {
        SDL_Event e;
        e.type = SDL_KEYDOWN;
        e.key.keysym.sym = key;
        e.key.keysym.mod = 0;
        setting_handle_event(&ui->settingPanel, &e, ui->stagePanel);
        return;
    }
    // 2. Inline block editing
    if (ui->editActive && ui->editingBlockIndex >= 0 &&
        ui->editingBlockIndex < (int)ui->sequence.size())
    {
        if (key == SDLK_BACKSPACE) {
            if (!ui->editBuf.empty()) ui->editBuf.pop_back();
            return;
        }
        if (key == SDLK_RETURN || key == SDLK_KP_ENTER) {
            CodeItem& item = ui->sequence[ui->editingBlockIndex];
            try {
                if      (ui->editingField == 0 && !ui->editBuf.empty()) item.number1 = std::stod(ui->editBuf);
                else if (ui->editingField == 1 && !ui->editBuf.empty()) item.number2 = std::stod(ui->editBuf);
                else if (ui->editingField == 2) item.text1 = ui->editBuf;
                else if (ui->editingField == 3) item.text2 = ui->editBuf;
            } catch (...) {}
            ui->editActive = false; ui->editingBlockIndex = -1;
            ui->editingField = -1;  ui->editBuf.clear();
            SDL_StopTextInput();
            return;
        }
        if (key == SDLK_ESCAPE) {
            ui->editActive = false; ui->editingBlockIndex = -1;
            ui->editingField = -1;  ui->editBuf.clear();
            SDL_StopTextInput();
        }
    }
}

// ── Sprite control ────────────────────────────────────────────────────────────

void ui_load_sprite(UI* ui, SDL_Renderer* renderer, const std::string& imagePath) {
    if (ui->spriteTexture) {
        SDL_DestroyTexture(ui->spriteTexture);
        ui->spriteTexture = nullptr;
    }
    ui->spriteTexture = IMG_LoadTexture(renderer, imagePath.c_str());
    if (ui->spriteTexture) {
        SDL_QueryTexture(ui->spriteTexture, nullptr, nullptr, &ui->spriteWidth, &ui->spriteHeight);
        ui->spriteSrcRect = {0, 0, ui->spriteWidth, ui->spriteHeight};
        ui->spriteRect.w  = (int)(ui->spriteWidth  * ui->spriteScale);
        ui->spriteRect.h  = (int)(ui->spriteHeight * ui->spriteScale);
        ui->spriteRect.x  = ui->stagePanel.x + (ui->stagePanel.w - ui->spriteRect.w) / 2;
        ui->spriteRect.y  = ui->stagePanel.y + (ui->stagePanel.h - ui->spriteRect.h) / 2 + ui->spriteYOffset;
        ui->spriteLoaded  = true;
        ui->displayX = ui->displayY = 0;
        std::cout << "Sprite loaded: " << imagePath << std::endl;

        // Register in settings panel slot 0
        if (ui->settingPanel.sprites[0].name.empty())
            ui->settingPanel.sprites[0].name = "Cat";
        ui->settingPanel.sprites[0].texture   = ui->spriteTexture;
        ui->settingPanel.sprites[0].imagePath = imagePath;
        ui->settingPanel.sprites[0].visible   = true;
    } else {
        ui->spriteLoaded = false;
        std::cerr << "Failed to load sprite: " << imagePath << " - " << IMG_GetError() << std::endl;
    }
}

void ui_load_backdrop(UI* ui, SDL_Renderer* renderer, const std::string& path) {
    ui->backdropTexture = IMG_LoadTexture(renderer, path.c_str());
    ui->backdropLoaded = (ui->backdropTexture != nullptr);
}

void ui_move_sprite(UI* ui, int dx, int dy) {
    if (!ui->spriteLoaded) return;
    ui->spriteRect.x += dx;
    ui->spriteRect.y += dy;
    // Clamp within stage
    if (ui->spriteRect.x < ui->stagePanel.x)
        ui->spriteRect.x = ui->stagePanel.x;
    if (ui->spriteRect.y < ui->stagePanel.y)
        ui->spriteRect.y = ui->stagePanel.y;
    if (ui->spriteRect.x + ui->spriteRect.w > ui->stagePanel.x + ui->stagePanel.w)
        ui->spriteRect.x = ui->stagePanel.x + ui->stagePanel.w - ui->spriteRect.w;
    if (ui->spriteRect.y + ui->spriteRect.h > ui->stagePanel.y + ui->stagePanel.h)
        ui->spriteRect.y = ui->stagePanel.y + ui->stagePanel.h - ui->spriteRect.h;

    SDL_Point stagePos = ui_screen_to_stage(ui,
                                            ui->spriteRect.x + ui->spriteRect.w/2,
                                            ui->spriteRect.y + ui->spriteRect.h/2);
    ui->displayX = stagePos.x;
    ui->displayY = stagePos.y;
}

void ui_reset_sprite_pos(UI* ui) {
    if (!ui->spriteLoaded) return;
    SDL_Point screen = ui_stage_to_screen(ui, 0, 0);
    ui->spriteRect.x = screen.x - ui->spriteRect.w/2;
    ui->spriteRect.y = screen.y - ui->spriteRect.h/2;
    ui->displayX = ui->displayY = 0;
}

void ui_set_sprite_visible(UI* ui, bool visible) {
    ui->isVisible = visible;
}

void ui_set_sprite_size(UI* ui, double size) {
    if (!ui->spriteLoaded) return;
    int cx = ui->spriteRect.x + ui->spriteRect.w/2;
    int cy = ui->spriteRect.y + ui->spriteRect.h/2;
    float scale = (float)(size / 100.0) * 0.25f;
    ui->spriteRect.w = (int)(ui->spriteWidth  * scale);
    ui->spriteRect.h = (int)(ui->spriteHeight * scale);
    ui->spriteRect.x = cx - ui->spriteRect.w/2;
    ui->spriteRect.y = cy - ui->spriteRect.h/2;
}

void ui_set_sprite_screen_pos(UI* ui, double stageX, double stageY) {
    if (!ui->spriteLoaded) return;
    SDL_Point screen = ui_stage_to_screen(ui, stageX, stageY);
    ui->spriteRect.x = screen.x - ui->spriteRect.w/2;
    ui->spriteRect.y = screen.y - ui->spriteRect.h/2;
    ui->displayX = stageX;
    ui->displayY = stageY;
}

void ui_set_sprite(UI* ui, Sprite* sprite) {
    ui->currentSprite = sprite;
}

void ui_update_sprite_info(UI* ui, double x, double y, double size, double direction) {
    ui->displayX         = x;
    ui->displayY         = y;
    ui->displaySize      = size;
    ui->displayDirection = direction;

    ui->settingPanel.sprites[0].x        = x;
    ui->settingPanel.sprites[0].y        = y;
    ui->settingPanel.sprites[0].size     = size / 100.0;
    ui->settingPanel.sprites[0].rotation = direction * 180.0 / M_PI;
    ui->settingPanel.sprites[0].visible  = ui->isVisible;
    if (ui->settingPanel.sprites[0].name.empty())
        ui->settingPanel.sprites[0].name = "Cat";
    if (ui->spriteLoaded && ui->spriteTexture && !ui->settingPanel.sprites[0].texture)
        ui->settingPanel.sprites[0].texture = ui->spriteTexture;
}

// ── Coordinate helpers ────────────────────────────────────────────────────────

SDL_Point ui_stage_to_screen(const UI* ui, double stageX, double stageY) {
    int cx = ui->stagePanel.x + ui->stagePanel.w / 2;
    int cy = ui->stagePanel.y + ui->stagePanel.h / 2;
    return { cx + (int)stageX, cy - (int)stageY };
}

SDL_Point ui_screen_to_stage(const UI* ui, int screenX, int screenY) {
    int cx = ui->stagePanel.x + ui->stagePanel.w / 2;
    int cy = ui->stagePanel.y + ui->stagePanel.h / 2;
    return { screenX - cx, cy - screenY };
}

// ── Sequence helpers ──────────────────────────────────────────────────────────

const std::vector<CodeItem>& ui_get_sequence(const UI* ui) {
    return ui->sequence;
}

std::vector<Block> ui_get_blocks_for_exec(const UI* ui) {
    std::vector<Block> blocks;
    for (const auto& item : ui->sequence) {
        Block block;
        block.id = item.blockId;
        if      (item.blockId >= 100 && item.blockId < 200) block.category = MOTION;
        else if (item.blockId >= 200 && item.blockId < 300) block.category = LOOKS;
        else if (item.blockId >= 300 && item.blockId < 400) block.category = SOUND;
        else if (item.blockId >= 400 && item.blockId < 500) block.category = EVENTS;
        else if (item.blockId >= 500 && item.blockId < 600) block.category = CONTROL;
        else if (item.blockId >= 600 && item.blockId < 700) block.category = SENSING;
        else if (item.blockId >= 700 && item.blockId < 800) block.category = OPERATORS;
        else if (item.blockId >= 800 && item.blockId < 900) block.category = VARIABLES;
        else block.category = 0;

        block.number1  = item.number1;
        block.number2  = item.number2;
        block.text1    = item.text1;
        block.text2    = item.text2;
        block.arg1     = nullptr;
        block.arg2     = nullptr;
        block.next     = nullptr;
        block.substack = nullptr;
        blocks.push_back(block);
    }
    return blocks;
}

void ui_clear_sequence(UI* ui) {
    ui->sequence.clear();
}

void ui_add_to_sequence(UI* ui, const CodeItem& item) {
    CodeItem ci = item;
    if (!ci.hasNumber1 && !ci.hasNumber2 && !ci.hasText1 && !ci.hasText2) {
        for (const auto& bd : getAllBlocks()) {
            if (bd.id == ci.blockId) {
                ci.hasNumber1 = bd.hasNumber1;
                ci.hasNumber2 = bd.hasNumber2;
                ci.hasText1   = bd.hasText1;
                ci.hasText2   = bd.hasText2;
                break;
            }
        }
    }
    ui->sequence.push_back(ci);
}

// ── Button-flag accessors ─────────────────────────────────────────────────────

bool ui_was_start_clicked (const UI* ui) { return ui->startClicked; }
void ui_reset_start_clicked(UI* ui)      { ui->startClicked = false; }
bool ui_was_reset_clicked (const UI* ui) { return ui->resetClicked; }
void ui_reset_reset_clicked(UI* ui)      { ui->resetClicked = false; }

// ── Layout getters ────────────────────────────────────────────────────────────

SDL_Rect ui_get_stage_panel(const UI* ui)  { return ui->stagePanel; }
SDL_Rect ui_get_sprite_rect(const UI* ui)  { return ui->spriteRect; }

void ui_save_project(UI* ui) {
    std::ofstream file("project.txt");
    for (const auto& item : ui->sequence)
        file << item.blockId << " "
             << item.number1 << " "
             << item.number2 << "\n";
    file.close();
}

void ui_load_project(UI* ui) {
    std::ifstream file("project.txt");
    ui->sequence.clear();
    int id;
    double n1, n2;

    while (file >> id >> n1 >> n2) {
        CodeItem ci;
        ci.blockId = id;
        ci.number1 = n1;
        ci.number2 = n2;
        ui->sequence.push_back(ci);
    }
}

//void ui_load_backdrop(UI* ui, SDL_Renderer* renderer, const std::string& path) {
//    if (ui->backdropTexture)
//        SDL_DestroyTexture(ui->backdropTexture);
//
//    ui->backdropTexture = IMG_LoadTexture(renderer, path.c_str());
//    ui->backdropLoaded = (ui->backdropTexture != nullptr);
//}


