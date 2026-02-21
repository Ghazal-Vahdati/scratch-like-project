//
// Created by Markazi.co on 2/19/2026.
//
#include "ui.h"
#include <iostream>
#include <algorithm>
#include <map>
#include "structures.h"
#include "blocks_common.h"
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>

// Convert stage coordinates (center at 0,0) to screen coordinates
SDL_Point UI::stageToScreen(double stageX, double stageY) const {
    SDL_Point screen;
    int centerX = stagePanel.x + stagePanel.w / 2;
    int centerY = stagePanel.y + stagePanel.h / 2;

    screen.x = centerX + (int)stageX;
    screen.y = centerY - (int)stageY; // Screen Y increases downward

    return screen;
}

// Convert screen coordinates to stage coordinates (center at 0,0)
SDL_Point UI::screenToStage(int screenX, int screenY) const {
    SDL_Point stage;
    int centerX = stagePanel.x + stagePanel.w / 2;
    int centerY = stagePanel.y + stagePanel.h / 2;

    stage.x = screenX - centerX;
    stage.y = centerY - screenY;

    return stage;
}

UI::UI(int width, int height)
{
    activeCategory = "none";
    currentSprite = nullptr;

    // Initialize sprite members
    spriteTexture = nullptr;
    spriteLoaded = false;
    spriteRect = {0, 0, 0, 0};
    spriteSrcRect = {0, 0, 0, 0};
    spriteWidth = 0;
    spriteHeight = 0;
    spriteScale = 0.25f;
    spriteYOffset = -80;
    variablesPanelOpen = false;

    // Initialize SDL_ttf
    if (TTF_Init() == -1) {
        std::cerr << "SDL_ttf could not initialize! TTF_Error: " << TTF_GetError() << std::endl;
        fontNormal = nullptr;
        fontSmall = nullptr;
        fontLarge = nullptr;
    } else {
        // Load fonts with different sizes
        fontNormal = TTF_OpenFont("C:/Windows/Fonts/arial.ttf", 16);
        fontSmall = TTF_OpenFont("C:/Windows/Fonts/arial.ttf", 12);
        fontLarge = TTF_OpenFont("C:/Windows/Fonts/arialbd.ttf", 20);

        if (!fontNormal) {
            std::cerr << "Failed to load normal font! TTF_Error: " << TTF_GetError() << std::endl;
        }
        if (!fontSmall) {
            std::cerr << "Failed to load small font! TTF_Error: " << TTF_GetError() << std::endl;
        }
        if (!fontLarge) {
            std::cerr << "Failed to load large font! TTF_Error: " << TTF_GetError() << std::endl;
        }
    }

    updateLayout(width, height);
}

UI::~UI()
{
    if (spriteTexture) {
        SDL_DestroyTexture(spriteTexture);
    }
    if (fontNormal) TTF_CloseFont(fontNormal);
    if (fontSmall) TTF_CloseFont(fontSmall);
    if (fontLarge) TTF_CloseFont(fontLarge);
    TTF_Quit();
}

void UI::loadSprite(SDL_Renderer* renderer, const std::string& imagePath)
{
    // Clean up previous texture if exists
    if (spriteTexture) {
        SDL_DestroyTexture(spriteTexture);
        spriteTexture = nullptr;
    }

    // Load the new sprite
    spriteTexture = IMG_LoadTexture(renderer, imagePath.c_str());
    if (spriteTexture) {
        SDL_QueryTexture(spriteTexture, NULL, NULL, &spriteWidth, &spriteHeight);

        spriteSrcRect = {0, 0, spriteWidth, spriteHeight};
        spriteRect.w = spriteWidth * spriteScale;
        spriteRect.h = spriteHeight * spriteScale;

        // Start at stage center (0,0)
        SDL_Point screenPos = stageToScreen(0, 0);
        spriteRect.x = screenPos.x - spriteRect.w/2;
        spriteRect.y = screenPos.y - spriteRect.h/2;

        spriteLoaded = true;

        // Display coordinates (stage coordinates)
        displayX = 0;
        displayY = 0;

        // Position in center of stage panel with 1.5x scale
        float sizeOfSpriteRect = 0.25;
        spriteRect.x = stagePanel.x + (stagePanel.w - spriteWidth * spriteScale) / 2;
        spriteRect.y = stagePanel.y + (stagePanel.h - spriteHeight * spriteScale) / 2 + spriteYOffset;
        spriteRect.w = spriteWidth * spriteScale;
        spriteRect.h = spriteHeight * spriteScale;
        spriteLoaded = true;
        std::cout << "Sprite loaded: " << imagePath << std::endl;

        // Set initial display coordinates
        displayX = 0;
        displayY = 0;

        // Register in setting panel slot 0
        if (settingPanel.sprites[0].name.empty())
            settingPanel.sprites[0].name = "Cat";
        settingPanel.sprites[0].texture   = spriteTexture;
        settingPanel.sprites[0].imagePath = imagePath;
        settingPanel.sprites[0].visible   = true;
    } else {
        spriteLoaded = false;
        std::cerr << "Failed to load sprite: " << imagePath << " - " << IMG_GetError() << std::endl;
    }
}

void UI::moveSprite(int dx, int dy)
{
    if (spriteLoaded) {
        spriteRect.x += dx;
        spriteRect.y += dy;

        // Keep sprite within stage panel bounds
        if (spriteRect.x < stagePanel.x) spriteRect.x = stagePanel.x;
        if (spriteRect.y < stagePanel.y) spriteRect.y = stagePanel.y;
        if (spriteRect.x + spriteRect.w > stagePanel.x + stagePanel.w)
            spriteRect.x = stagePanel.x + stagePanel.w - spriteRect.w;
        if (spriteRect.y + spriteRect.h > stagePanel.y + stagePanel.h)
            spriteRect.y = stagePanel.y + stagePanel.h - spriteRect.h;

        // Update display coordinates (stage coordinates)
        SDL_Point stagePos = screenToStage(spriteRect.x + spriteRect.w/2,
                                           spriteRect.y + spriteRect.h/2);
        displayX = stagePos.x;
        displayY = stagePos.y;
    }
}

void UI::setSpriteScreenPos(double stageX, double stageY) {
    if (!spriteLoaded) return;
    SDL_Point screen = stageToScreen(stageX, stageY);
    spriteRect.x = screen.x - spriteRect.w / 2;
    spriteRect.y = screen.y - spriteRect.h / 2;
    displayX = stageX;
    displayY = stageY;
}

void UI::resetSpritePosition()
{
    if (spriteLoaded) {
        SDL_Point screenPos = stageToScreen(0, 0);
        spriteRect.x = screenPos.x - spriteRect.w/2;
        spriteRect.y = screenPos.y - spriteRect.h/2;

        displayX = 0;
        displayY = 0;
    }
}

bool UI::isLongText(const std::string& text)
{
    return text.length() > 12;
}

void UI::drawText(SDL_Renderer* renderer, const std::string& text, int x, int y, SDL_Color color, int fontSize)
{
    TTF_Font* selectedFont = fontNormal;

    if (fontSize == 12 || (fontSize == 16 && isLongText(text))) {
        selectedFont = fontSmall;
    } else if (fontSize == 20) {
        selectedFont = fontLarge;
    }

    if (!selectedFont || text.empty()) return;

    SDL_Surface* surface = TTF_RenderText_Blended(selectedFont, text.c_str(), color);
    if (!surface) {
        std::cerr << "Unable to create text surface! TTF_Error: " << TTF_GetError() << std::endl;
        return;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (!texture) {
        std::cerr << "Unable to create texture from surface! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_FreeSurface(surface);
        return;
    }

    SDL_Rect destRect = {x, y, surface->w, surface->h};
    SDL_RenderCopy(renderer, texture, NULL, &destRect);

    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
}

void UI::updateLayout(int w, int h)
{
    categoryPanel = {0, 0, w * 15 / 100, h};
    codePanel     = {w * 15 / 100, 0, w * 45 / 100, h};
    stagePanel    = {w * 60 / 100, 0, w * 40 / 100, h};

    codeBlocksArea = {
            codePanel.x,
            codePanel.y,
            codePanel.w / 2,
            codePanel.h
    };

    sequenceArea = {
            codePanel.x + codePanel.w / 2,
            codePanel.y,
            codePanel.w / 2,
            codePanel.h
    };

    clearButton = {
            sequenceArea.x + 10,
            sequenceArea.y + 10,
            60,
            30
    };

    startButton = {
            clearButton.x + clearButton.w + 10,
            clearButton.y,
            60,
            30
    };

    resetButton = {
            startButton.x + startButton.w + 10,
            startButton.y,
            60,
            30
    };

    // Settings button sits at the bottom-right of the stage panel
    settingsButton = {
            stagePanel.x + stagePanel.w - 110,
            stagePanel.y + stagePanel.h - 35,
            100,
            28
    };

    // Variables button - next to settings button
    variablesButton = {
            stagePanel.x + stagePanel.w - 220,
            stagePanel.y + stagePanel.h - 35,
            100,
            28
    };

    // Only init the panel once; just update its position/size on resize
    if (!settingPanelInitialized) {
        setting_init(&settingPanel, nullptr, fontSmall);
        settingPanel.open = false;   // start closed
        settingPanelInitialized = true;
    }
    // Keep font up to date (font only available after TTF_Init)
    settingPanel.font = fontSmall;

    // Panel floats above the settings button, anchored to stage bottom-right
    const int panelW = 300;
    settingPanel.bounds.w = panelW;
    settingPanel.bounds.x = stagePanel.x + stagePanel.w - panelW - 5;
    // height is computed dynamically by setting_render; put a reasonable start
    settingPanel.bounds.h = 350;
    settingPanel.bounds.y = stagePanel.y + stagePanel.h - settingPanel.bounds.h - 40;

    initCategories();
    initCodeButtons();
}

void UI::initCategories()
{
    categories.clear();

    int size = 70;
    int spacing = 15;
    int startY = 20;

    struct CatData {
        std::string name;
        SDL_Color color;
    };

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

    for (int i = 0; i < data.size(); i++)
    {
        SDL_Rect r = {
                categoryPanel.x + 20,
                startY + i * (size + spacing),
                size,
                size
        };

        categories.push_back({r, data[i].name, data[i].color});
    }
}

void UI::initCodeButtons()
{
    codeButtons.clear();

    // Get all blocks
    std::vector<BlockData> allBlocks = getAllBlocks();

    // Group blocks by category
    std::map<std::string, std::vector<BlockData>> blocksByCategory;
    for (const auto& block : allBlocks) {
        blocksByCategory[block.category].push_back(block);
    }

    // Layout settings
    int startX = codeBlocksArea.x + 10;
    int buttonWidth = 200;
    int buttonHeight = 35;
    int spacing = 5;

    // Create buttons for ALL categories at their respective positions
    for (const auto& pair : blocksByCategory) {
        const std::string& category = pair.first;
        const std::vector<BlockData>& blocks = pair.second;

        int currentY = 20;  // Start from top for each category

        for (const auto& block : blocks) {
            SDL_Rect r = {startX, currentY, buttonWidth, buttonHeight};
            codeButtons.push_back({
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

void UI::render(SDL_Renderer* renderer)
{
    // Panels
    SDL_SetRenderDrawColor(renderer, 220, 220, 220, 255);
    SDL_RenderFillRect(renderer, &categoryPanel);

    SDL_SetRenderDrawColor(renderer, 200, 220, 255, 255);
    SDL_RenderFillRect(renderer, &codePanel);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &stagePanel);

    if (spriteLoaded && spriteTexture && isVisible) {
        SDL_RenderCopy(renderer, spriteTexture, &spriteSrcRect, &spriteRect);
    }


    SDL_SetRenderDrawColor(renderer, 180, 220, 255, 255);
    SDL_RenderFillRect(renderer, &codeBlocksArea);

    SDL_SetRenderDrawColor(renderer, 210, 210, 210, 255);
    SDL_RenderFillRect(renderer, &sequenceArea);

    // Categories
    for (auto &cat : categories)
    {
        // Highlight active category
        if (cat.name == activeCategory) {
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_Rect highlight = {cat.rect.x - 2, cat.rect.y - 2, cat.rect.w + 4, cat.rect.h + 4};
            SDL_RenderDrawRect(renderer, &highlight);
        }

        SDL_SetRenderDrawColor(renderer,
                               cat.color.r,
                               cat.color.g,
                               cat.color.b,
                               255);

        SDL_RenderFillRect(renderer, &cat.rect);

        // Draw category name
        drawText(renderer, cat.name,
                 cat.rect.x + 5,
                 cat.rect.y + cat.rect.h/2 - 8,
                 {255, 255, 255, 255},
                 14);
    }

    // Code buttons - only show active category
    for (auto &btn : codeButtons)
    {
        if (btn.category == activeCategory)
        {
            SDL_SetRenderDrawColor(renderer,
                                   btn.color.r,
                                   btn.color.g,
                                   btn.color.b,
                                   255);

            SDL_RenderFillRect(renderer, &btn.rect);

            // Draw button text
            int fontSize = 14;
            if (isLongText(btn.name)) {
                fontSize = 10;
            }

            drawText(renderer, btn.name,
                     btn.rect.x + 5,
                     btn.rect.y + 8,
                     {255, 255, 255, 255},
                     fontSize);
        }
    }
// Sequence blocks rendering
    int y = sequenceArea.y + 55;

    for (int i = 0; i < (int)sequence.size(); i++) {
        auto& item = sequence[i];

        // Skip dragged block - draw as ghost
        if (isDraggingBlock && i == draggingBlockIndex) {
            SDL_Rect ghostRect = {sequenceArea.x + 10, ghostY, 200, 30};
            SDL_SetRenderDrawColor(renderer, 150, 150, 150, 150);
            SDL_RenderFillRect(renderer, &ghostRect);
            drawText(renderer, item.displayName, ghostRect.x + 5, ghostRect.y + 7,
                     {255,255,255,255}, 12);
            y += 35;
            continue;
        }

        // Find block colour
        SDL_Color color = {180, 180, 180, 255};
        for (auto& btn : codeButtons)
            if (btn.category == item.category) { color = btn.color; break; }

        bool isEditing = (editActive && editingBlockIndex == i);
        SDL_Rect blockRect = {sequenceArea.x + 10, y, 200, 30};

        if (isEditing) {
            // ── EDITING MODE ──
            SDL_SetRenderDrawColor(renderer, 255, 255, 200, 255);
            SDL_RenderFillRect(renderer, &blockRect);
            SDL_SetRenderDrawColor(renderer, 30, 120, 255, 255);
            SDL_RenderDrawRect(renderer, &blockRect);

            // Show prompt and typed value with cursor
            std::string prompt = (item.hasText1 && !item.hasNumber1) ? "Text: " : "Value: ";
            drawText(renderer, prompt + editBuf + "|",
                     blockRect.x + 6, blockRect.y + 7,
                     {0, 0, 0, 255}, 11);  // Small font for editing
        } else {
            // ── NORMAL MODE ──
            SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255);
            SDL_RenderFillRect(renderer, &blockRect);

            // Build display string: name with current value embedded
            std::string display = item.displayName;
            std::string valueDisplay = "";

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
                else if (item.hasNumber2)
                    valueDisplay = fmt(item.number2);
            } else if (item.hasText1 && !item.text1.empty()) {
                valueDisplay = item.text1;
            }

            // Calculate if we need to split
            bool hasValue = !valueDisplay.empty();

            if (hasValue) {
                // Draw block name (left side) - normal font
                int nameFontSize = 12;
                drawText(renderer, display,
                         blockRect.x + 5, blockRect.y + 7,
                         {255,255,255,255}, nameFontSize);

                // Draw value (right side) - SMALLER FONT (9-10px)
                int valueFontSize = 9;
                if (valueDisplay.length() > 8) valueFontSize = 8;

                // Optional: draw a light separator
                SDL_SetRenderDrawColor(renderer, 0, 0, 0, 50);
                SDL_RenderDrawLine(renderer,
                                   blockRect.x + 130, blockRect.y + 5,
                                   blockRect.x + 130, blockRect.y + blockRect.h - 5);

                drawText(renderer, valueDisplay,
                         blockRect.x + 135, blockRect.y + 8,
                         {255,255,255,255}, valueFontSize);
            } else {
                // No value to show - normal font for whole block
                int fs = (display.length() > 18) ? 10 : 12;
                drawText(renderer, display,
                         blockRect.x + 5, blockRect.y + 7,
                         {255,255,255,255}, fs);
            }
        }

        // Delete button (red X) - always small
        SDL_Rect deleteBtn = {sequenceArea.x + 214, y + 7, 16, 16};
        SDL_SetRenderDrawColor(renderer, 200, 50, 50, 255);
        SDL_RenderFillRect(renderer, &deleteBtn);
        drawText(renderer, "X", deleteBtn.x + 4, deleteBtn.y + 2, {255,255,255,255}, 9);

        y += 35;
    }

    // Clear button
    SDL_SetRenderDrawColor(renderer, 180, 32, 65, 255); //Red
    SDL_RenderFillRect(renderer, &clearButton);

    drawText(renderer, "Clear",
             clearButton.x + 12,
             clearButton.y + 7,
             {255, 255, 255, 255},
             12);

    SDL_SetRenderDrawColor(renderer, 62, 180, 137, 255);  // Green
    SDL_RenderFillRect(renderer, &startButton);
    drawText(renderer, "Start",
             startButton.x + 12,
             startButton.y + 7,
             {255, 255, 255, 255},
             12);

    SDL_SetRenderDrawColor(renderer, 200, 173, 127, 255);  // Beige
    SDL_RenderFillRect(renderer, &resetButton);
    drawText(renderer, "Reset",
             resetButton.x + 12,
             resetButton.y + 7,
             {255, 255, 255, 255},
             12);

    // Vertical welcome text
    const char* welcomeText = "WELCOME TO SHARIF EE DEPARTMENT";
    std::string welcome = welcomeText;

    int startX = 115;
    int startY = 35;

    for (size_t i = 0; i < welcome.length(); i++) {
        std::string character(1, welcome[i]);

        if (welcome[i] == ' ') {
            startY += 15;
            continue;
        }

        drawText(renderer, character,
                 startX,
                 startY + i * 18,
                 {0, 0, 0, 255},
                 10);
    }
    // Stage label top right
    drawText(renderer, "Stage", stagePanel.x + stagePanel.w - 60, stagePanel.y + 5, {80,80,80,255}, 12);

    // Bottom info bar (compact, sits above the settings button)
    SDL_Rect bottomBar = {stagePanel.x, stagePanel.y + stagePanel.h - 80, stagePanel.w, 44};
    SDL_SetRenderDrawColor(renderer, 230, 230, 230, 255);
    SDL_RenderFillRect(renderer, &bottomBar);
    SDL_SetRenderDrawColor(renderer, 180, 180, 180, 255);
    SDL_RenderDrawRect(renderer, &bottomBar);

    drawText(renderer, "x: " + std::to_string((int)displayX),       bottomBar.x + 8,   bottomBar.y + 6,  {0,0,0,255}, 12);
    drawText(renderer, "y: " + std::to_string((int)displayY),        bottomBar.x + 90,  bottomBar.y + 6,  {0,0,0,255}, 12);
    drawText(renderer, "Size: " + std::to_string((int)displaySize),  bottomBar.x + 175, bottomBar.y + 6,  {0,0,0,255}, 12);
    int dirDeg = (int)(displayDirection * 180.0 / M_PI);
    dirDeg = (dirDeg % 360 + 360) % 360;
    drawText(renderer, "Dir: " + std::to_string(dirDeg) + "d",       bottomBar.x + 8,   bottomBar.y + 24, {0,0,0,255}, 12);
    drawText(renderer, isVisible ? "Visible" : "Hidden",              bottomBar.x + 175, bottomBar.y + 24, {0,0,0,255}, 12);

    // Settings toggle button - bottom-right of stage area, above info bar
    SDL_SetRenderDrawColor(renderer,
                           settingPanel.open ? 40 : 70,
                           settingPanel.open ? 80 : 100,
                           160, 255);
    SDL_RenderFillRect(renderer, &settingsButton);
    drawText(renderer, settingPanel.open ? "Settings [ON]" : "Settings",
             settingsButton.x + 6, settingsButton.y + 6, {255,255,255,255}, 12);

    // Floating settings panel - rendered last so it draws on top of everything
    settingPanel.renderer = renderer;
    if (settingPanel.open)
        setting_render(&settingPanel);

    // Variables toggle button
    SDL_SetRenderDrawColor(renderer,
                           variablesPanelOpen ? 40 : 70,
                           variablesPanelOpen ? 80 : 100,
                           160, 255);
    SDL_RenderFillRect(renderer, &variablesButton);
    drawText(renderer, variablesPanelOpen ? "Variables [ON]" : "Variables",
             variablesButton.x + 6, variablesButton.y + 6, {255,255,255,255}, 12);

// Variables panel
    if (variablesPanelOpen) {
        variablesPanel.render(renderer);
    }
}

void UI::handleClick(int mx, int my) {

    // Settings button
    if (pointInRect(mx, my, settingsButton)) {
        // Cancel any inline edit when toggling settings
        if (editActive) {
            editActive = false; editingBlockIndex = -1;
            editingField = -1; editBuf.clear();
            SDL_StopTextInput();
        }
        settingPanel.open = !settingPanel.open;
        return;
    }

    // Pass to setting panel ONLY if open
    if (settingPanel.open) {
        SDL_Event mockEvent;
        mockEvent.type = SDL_MOUSEBUTTONDOWN;
        mockEvent.button.button = SDL_BUTTON_LEFT;
        mockEvent.button.x = mx;
        mockEvent.button.y = my;
        bool handled = setting_handle_event(&settingPanel, &mockEvent, stagePanel);
        // Sync visibility change back to main UI
        isVisible = settingPanel.sprites[0].visible;
        if (handled) return;
    }

    // Category switch
    for (auto &cat: categories)
        if (pointInRect(mx, my, cat.rect))
            activeCategory = cat.name;

    // Code add - only for active category
    for (auto &btn: codeButtons)
        if (btn.category == activeCategory &&
            pointInRect(mx, my, btn.rect)) {
            // Find the full BlockData to get hasNumber/hasText flags
            CodeItem ci;
            ci.blockId      = btn.blockId;
            ci.category     = btn.category;
            ci.displayName  = btn.name;
            ci.number1      = btn.defaultNumber1;
            ci.number2      = btn.defaultNumber2;
            ci.text1        = btn.defaultText1;
            ci.text2        = btn.defaultText2;
            // Populate flags from the original BlockData
            for (const auto& bd : getAllBlocks()) {
                if (bd.id == btn.blockId) {
                    ci.hasNumber1 = bd.hasNumber1;
                    ci.hasNumber2 = bd.hasNumber2;
                    ci.hasText1   = bd.hasText1;
                    ci.hasText2   = bd.hasText2;
                    break;
                }
            }
            sequence.push_back(ci);
        }

    // Clear sequence
    if (pointInRect(mx, my, clearButton)) {
        sequence.clear();
        //activeCategory = "motion";
    }

    // Start button
    if (pointInRect(mx, my, startButton)) {
        startClicked = true;
        std::cout << "Start button clicked!" << std::endl;
    }

    // Reset button
    if (pointInRect(mx, my, resetButton)) {
        resetClicked = true;
        std::cout << "Reset button clicked!" << std::endl;
    }

    // Variables button
    if (pointInRect(mx, my, variablesButton)) {
        variablesPanelOpen = !variablesPanelOpen;
        if (variablesPanelOpen && currentSprite) {
            variablesPanel.setSprite(currentSprite);
            variablesPanel.updateFromSprite();
        }
        return;
    }

    // Check for clicks on sequence blocks
    int y = sequenceArea.y + 55;
    for (int i = 0; i < (int)sequence.size(); i++) {
        CodeItem& item = sequence[i];

        // Delete button
        SDL_Rect deleteBtn = {sequenceArea.x + 214, y + 7, 16, 16};
        if (pointInRect(mx, my, deleteBtn)) {
            if (editActive) {
                editActive = false; editingBlockIndex = -1;
                editingField = -1; editBuf.clear();
                SDL_StopTextInput();
            }
            sequence.erase(sequence.begin() + i);
            return;
        }

        // Click the block body - check if clicking on value area first
        SDL_Rect blockRect = {sequenceArea.x + 10, y, 200, 30};

// Calculate value area based on block type
        SDL_Rect valueRect = {0, 0, 0, 0};
        bool hasValueArea = false;

        if (item.hasNumber1 || item.hasNumber2 || item.hasText1) {
            // Value area is on the right side of the block (approx 60-80 pixels)
            valueRect = {sequenceArea.x + 130, y + 3, 70, 24};            hasValueArea = true;
            hasValueArea = true;
        }

// Check if clicking on value area (for editing)
        if (hasValueArea && pointInRect(mx, my, valueRect)) {
            // Start editing mode
            editActive = true;
            editingBlockIndex = i;

            // Determine which field to edit
            if (item.hasNumber1) {
                editingField = 0;
                editBuf = std::to_string(item.number1);
            } else if (item.hasNumber2) {
                editingField = 1;
                editBuf = std::to_string(item.number2);
            } else {
                editingField = 2;
                editBuf = item.text1;
            }

            // Clean up number display
            if (editingField < 2 && editBuf.find('.') != std::string::npos) {
                editBuf.erase(editBuf.find_last_not_of('0') + 1);
                if (editBuf.back() == '.') editBuf.pop_back();
            }

            SDL_StartTextInput();
            return;
        }
// If clicking on block but NOT on value area, treat as drag
        else if (pointInRect(mx, my, blockRect)) {
            // Cancel any active editing
            if (editActive) {
                editActive = false;
                editingBlockIndex = -1;
                editingField = -1;
                editBuf.clear();
                SDL_StopTextInput();
            }

            // Start dragging
            isDraggingBlock = true;
            draggingBlockIndex = i;
            blockDragOffsetY = my - y;
            ghostY = y;
            return;
        }

        y += 35;
    }

    // Start sprite drag
    if (spriteLoaded && pointInRect(mx, my, spriteRect)) {
        isDragging = true;
        dragOffsetX = mx - spriteRect.x;
        dragOffsetY = my - spriteRect.y;
    }
}

bool UI::pointInRect(int x, int y, const SDL_Rect& r)
{
    return (x >= r.x && x <= r.x + r.w &&
            y >= r.y && y <= r.y + r.h);
}

const std::vector<CodeItem>& UI::getSequence() const
{
    return sequence;
}

void UI::setSpriteVisible(bool visible) {
    isVisible = visible;
}

void UI::setSpriteSize(double size) {
    if (spriteLoaded) {
        int centerX = spriteRect.x + spriteRect.w / 2;
        int centerY = spriteRect.y + spriteRect.h / 2;
        float scale = (size / 100.0f) * 0.25f;
        spriteRect.w = (int)(spriteWidth * scale);
        spriteRect.h = (int)(spriteHeight * scale);
        spriteRect.x = centerX - spriteRect.w / 2;
        spriteRect.y = centerY - spriteRect.h / 2;
    }
}

std::vector<Block> UI::getBlocksForExecution() const
{
    std::vector<Block> blocks;

    for (const auto& item : sequence) {
        Block block;
        block.id = item.blockId;

        if (item.blockId >= 100 && item.blockId < 200) block.category = MOTION;
        else if (item.blockId >= 200 && item.blockId < 300) block.category = LOOKS;
        else if (item.blockId >= 300 && item.blockId < 400) block.category = SOUND;
        else if (item.blockId >= 400 && item.blockId < 500) block.category = EVENTS;
        else if (item.blockId >= 500 && item.blockId < 600) block.category = CONTROL;
        else if (item.blockId >= 600 && item.blockId < 700) block.category = SENSING;
        else if (item.blockId >= 700 && item.blockId < 800) block.category = OPERATORS;
        else if (item.blockId >= 800 && item.blockId < 900) block.category = VARIABLES;
        else block.category = 0;

        block.number1 = item.number1;
        block.number2 = item.number2;
        block.text1 = item.text1;
        block.text2 = item.text2;
        block.arg1 = nullptr;
        block.arg2 = nullptr;
        block.next = nullptr;
        block.substack = nullptr;

        blocks.push_back(block);
    }

    return blocks;
}

void UI::handleMouseMove(int mx, int my) {

    SDL_Event mockEvent;
    mockEvent.type = SDL_MOUSEMOTION;
    mockEvent.motion.x = mx;
    mockEvent.motion.y = my;
    setting_handle_event(&settingPanel, &mockEvent, stagePanel);

    // Sprite drag
    if (isDragging && spriteLoaded) {
        spriteRect.x = mx - dragOffsetX;
        spriteRect.y = my - dragOffsetY;

        if (spriteRect.x < stagePanel.x)
            spriteRect.x = stagePanel.x;
        if (spriteRect.y < stagePanel.y)
            spriteRect.y = stagePanel.y;
        if (spriteRect.x + spriteRect.w > stagePanel.x + stagePanel.w)
            spriteRect.x = stagePanel.x + stagePanel.w - spriteRect.w;
        if (spriteRect.y + spriteRect.h > stagePanel.y + stagePanel.h)
            spriteRect.y = stagePanel.y + stagePanel.h - spriteRect.h;

        // Update display coordinates
        SDL_Point stagePos = screenToStage(spriteRect.x + spriteRect.w/2,
                                           spriteRect.y + spriteRect.h/2);
        displayX = stagePos.x;
        displayY = stagePos.y;
    }

    // Block drag
    if (isDraggingBlock) {
        ghostY = my - blockDragOffsetY;
    }
}

void UI::handleMouseUp() {

    SDL_Event mockEvent;
    mockEvent.type = SDL_MOUSEBUTTONUP;
    mockEvent.button.button = SDL_BUTTON_LEFT;
    mockEvent.button.x = 0;
    mockEvent.button.y = 0;
    setting_handle_event(&settingPanel, &mockEvent, stagePanel);

    // Drop block at new position
    if (isDraggingBlock && draggingBlockIndex >= 0) {
        // Figure out where the block was dropped
        int y = sequenceArea.y + 50;
        int newIndex = (int)sequence.size() - 1;

        for (int i = 0; i < (int)sequence.size(); i++) {
            if (ghostY < y + 17) {
                newIndex = i;
                break;
            }
            y += 35;
        }

        // Reorder sequence
        if (newIndex != draggingBlockIndex) {
            CodeItem item = sequence[draggingBlockIndex];
            sequence.erase(sequence.begin() + draggingBlockIndex);
            if (newIndex > (int)sequence.size())
                newIndex = (int)sequence.size();
            sequence.insert(sequence.begin() + newIndex, item);
        }

        isDraggingBlock = false;
        draggingBlockIndex = -1;
    }

    isDragging = false;
}

void UI::handleTextInput(const char* text) {
    // 1. Setting panel gets first priority when it's open and has a field active
    if (settingPanel.open && settingPanel.editField != EDIT_NONE) {
        SDL_Event e;
        e.type = SDL_TEXTINPUT;
        strncpy(e.text.text, text, SDL_TEXTINPUTEVENT_TEXT_SIZE - 1);
        e.text.text[SDL_TEXTINPUTEVENT_TEXT_SIZE - 1] = '\0';
        setting_handle_event(&settingPanel, &e, stagePanel);
        return;
    }

    // 2. Inline sequence-block editing
    if (editActive && editingBlockIndex >= 0 &&
        editingBlockIndex < (int)sequence.size()) {
        for (const char* p = text; *p; ++p) {
            char c = *p;
            bool isDigit = (c >= '0' && c <= '9');
            bool isMinus = (c == '-' && editBuf.empty());
            bool isDot   = (c == '.' && editBuf.find('.') == std::string::npos
                            && (editingField == 0 || editingField == 1));
            bool isText  = (editingField == 2 || editingField == 3);

            if (isText) {
                if (editBuf.size() < 64) editBuf += c;
            } else if (isDigit || isMinus || isDot) {
                if (editBuf.size() < 12) editBuf += c;
            }
        }
    }
}

void UI::handleKeyDown(SDL_Keycode key) {
    // 1. Setting panel gets priority
    if (settingPanel.open && settingPanel.editField != EDIT_NONE) {
        SDL_Event e;
        e.type = SDL_KEYDOWN;
        e.key.keysym.sym = key;
        e.key.keysym.mod = 0;
        setting_handle_event(&settingPanel, &e, stagePanel);
        return;
    }

    // 2. Inline sequence-block editing
    if (editActive && editingBlockIndex >= 0 &&
        editingBlockIndex < (int)sequence.size()) {

        if (key == SDLK_BACKSPACE) {
            if (!editBuf.empty()) editBuf.pop_back();
            return;
        }

        if (key == SDLK_RETURN || key == SDLK_KP_ENTER) {
            // Commit the value back into the sequence item
            CodeItem& item = sequence[editingBlockIndex];
            try {
                if (editingField == 0 && !editBuf.empty())
                    item.number1 = std::stod(editBuf);
                else if (editingField == 1 && !editBuf.empty())
                    item.number2 = std::stod(editBuf);
                else if (editingField == 2)
                    item.text1 = editBuf;
                else if (editingField == 3)
                    item.text2 = editBuf;
            } catch (...) {}

            // Also update the displayName to reflect new value
            // (best-effort: replace first number found in name)
            editActive = false;
            editingBlockIndex = -1;
            editingField = -1;
            editBuf.clear();
            SDL_StopTextInput();
            return;
        }

        if (key == SDLK_ESCAPE) {
            // Cancel — discard changes
            editActive = false;
            editingBlockIndex = -1;
            editingField = -1;
            editBuf.clear();
            SDL_StopTextInput();
            return;
        }
    }
}

void UI::clearSequence() {
    sequence.clear();
}

void UI::addToSequence(const CodeItem& item) {
    CodeItem ci = item;
    // Re-populate has-flags from BlockData in case this came from a load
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
    sequence.push_back(ci);
}

void UI::updateSpriteInfo(double x, double y, double size, double direction) {
    displayX = x;
    displayY = y;
    displaySize = size;
    displayDirection = direction;
    // Sync to setting panel sprite slot 0
    settingPanel.sprites[0].x        = x;
    settingPanel.sprites[0].y        = y;
    settingPanel.sprites[0].size     = size / 100.0;
    settingPanel.sprites[0].rotation = direction * 180.0 / M_PI;
    settingPanel.sprites[0].visible  = isVisible;
    if (settingPanel.sprites[0].name.empty())
        settingPanel.sprites[0].name = "Cat";
    // Keep texture in sync if sprite loaded
    if (spriteLoaded && spriteTexture && !settingPanel.sprites[0].texture)
        settingPanel.sprites[0].texture = spriteTexture;
}