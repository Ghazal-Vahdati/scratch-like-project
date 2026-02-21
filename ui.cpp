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

UI::UI(int width, int height)
{
    activeCategory = "none";

    // Initialize sprite members
    spriteTexture = nullptr;
    spriteLoaded = false;
    spriteRect = {0, 0, 0, 0};
    spriteSrcRect = {0, 0, 0, 0};
    spriteWidth = 0;
    spriteHeight = 0;
    spriteScale = 0.25f;
    spriteYOffset = -80;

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
        // Get sprite dimensions
        SDL_QueryTexture(spriteTexture, NULL, NULL, &spriteWidth, &spriteHeight);

        // Set source rectangle (whole image)
        spriteSrcRect.x = 0;
        spriteSrcRect.y = 0;
        spriteSrcRect.w = spriteWidth;
        spriteSrcRect.h = spriteHeight;

        // Position in center of stage panel with 1.5x scale
        float sizeOfSpriteRect = 0.25;
        spriteRect.x = stagePanel.x + (stagePanel.w - spriteWidth * spriteScale) / 2;
        spriteRect.y = stagePanel.y + (stagePanel.h - spriteHeight * spriteScale) / 2 + spriteYOffset;
        spriteRect.w = spriteWidth * spriteScale;
        spriteRect.h = spriteHeight * spriteScale;
        spriteLoaded = true;
        std::cout << "Sprite loaded: " << imagePath << std::endl;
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
    }
}

void UI::resetSpritePosition()
{
    if (spriteLoaded) {
        spriteRect.x = stagePanel.x + (stagePanel.w - spriteWidth * spriteScale) / 2;
        spriteRect.y = stagePanel.y + (stagePanel.h - spriteHeight * spriteScale) / 2 + spriteYOffset;
        spriteRect.w = spriteWidth * spriteScale;
        spriteRect.h = spriteHeight * spriteScale;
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

    // Sequence
    int y = sequenceArea.y + 50;

    for (int i = 0; i < (int)sequence.size(); i++) {
        auto& item = sequence[i];

        // Skip the block being dragged (draw it as ghost instead)
        if (isDraggingBlock && i == draggingBlockIndex) {
            // Draw ghost at current drag position
            SDL_Rect ghostRect = {sequenceArea.x + 10, ghostY, 200, 30};
            SDL_SetRenderDrawColor(renderer, 150, 150, 150, 150);
            SDL_RenderFillRect(renderer, &ghostRect);
            drawText(renderer, item.displayName,
                     ghostRect.x + 5, ghostRect.y + 7,
                     {255, 255, 255, 255}, 12);
            y += 35;
            continue;
        }

        SDL_Rect r = {sequenceArea.x + 10, y, 200, 30};

        SDL_Color color = {180, 180, 180, 255};
        for (auto &btn : codeButtons) {
            if (btn.category == item.category) {
                color = btn.color;
                break;
            }
        }

        SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255);
        SDL_RenderFillRect(renderer, &r);

        int fontSize = 12;
        if (isLongText(item.displayName)) fontSize = 9;

        drawText(renderer, item.displayName,
                 r.x + 5, r.y + 7,
                 {255, 255, 255, 255}, fontSize);

        // Delete button (red X)
        SDL_Rect deleteBtn = {sequenceArea.x + 210, y + 8, 15, 15};
        SDL_SetRenderDrawColor(renderer, 200, 50, 50, 255);
        SDL_RenderFillRect(renderer, &deleteBtn);
        drawText(renderer, "X", deleteBtn.x + 5, deleteBtn.y + 3,
                 {255, 255, 255, 255}, 12);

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
}

void UI::handleClick(int mx, int my) {
    // Category switch
    for (auto &cat: categories)
        if (pointInRect(mx, my, cat.rect))
            activeCategory = cat.name;

    // Code add - only for active category
    for (auto &btn: codeButtons)
        if (btn.category == activeCategory &&
            pointInRect(mx, my, btn.rect))
            sequence.push_back({
                                       btn.blockId,
                                       btn.category,
                                       btn.name,
                                       btn.defaultNumber1,
                                       btn.defaultNumber2,
                                       btn.defaultText1,
                                       btn.defaultText2
                               });

    // Clear sequence
    if (pointInRect(mx, my, clearButton)) {
        sequence.clear();
        activeCategory = "motion";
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

    // Check for delete button clicks on sequence blocks
    int y = sequenceArea.y + 50;
    for (int i = 0; i < (int)sequence.size(); i++) {
        // Delete button (small red X on right side of each block)
        SDL_Rect deleteBtn = {
                sequenceArea.x + 220,
                y + 5,
                20, 20
        };
        if (pointInRect(mx, my, deleteBtn)) {
            sequence.erase(sequence.begin() + i);
            return;
        }

        // Start drag on sequence block
        SDL_Rect blockRect = {sequenceArea.x + 10, y, 200, 30};
        if (pointInRect(mx, my, blockRect)) {
            isDraggingBlock = true;
            draggingBlockIndex = i;
            blockDragOffsetY = my - y;
            ghostY = y;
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
    }

    // Block drag
    if (isDraggingBlock) {
        ghostY = my - blockDragOffsetY;
    }
}

void UI::handleMouseUp() {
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