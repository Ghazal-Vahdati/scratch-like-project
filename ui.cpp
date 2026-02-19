//
// Created by Markazi.co on 2/19/2026.
//
#include "ui.h"

UI::UI(int width, int height)
{
    activeCategory = "looks";
    updateLayout(width, height);
}

void UI::updateLayout(int w, int h)
{
    categoryPanel = {0, 0, w * 15 / 100, h};
    codePanel     = {w * 15 / 100, 0, w * 45 / 100, h};
    stagePanel    = {w * 60 / 100, 0, w * 40 / 100, h};

    // Split code panel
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
            20,
            20
    };

    initCategories();
    initCodeButtons();
}


void UI::initCategories()
{
    categories.clear();

    int size = 50;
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
                20,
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
    int startX = codePanel.x + 20;
    int y = 20;
    int height = 30;
    int spacing = 10;

    auto addBlock = [&](std::string cat,
                        std::string name,
                        SDL_Color color)
    {
        SDL_Rect r = {startX, y, 180, height};
        codeButtons.push_back({r, cat, name, color});
        y += height + spacing;
    };

    // MOTION
    y = 20;
    addBlock("motion", "Move 10 steps", {76,151,255,255});
    addBlock("motion", "Turn 15 deg", {76,151,255,255});

    // LOOKS
    y = 20;
    addBlock("looks", "Say Hello", {153,102,255,255});
    addBlock("looks", "Hide", {153,102,255,255});
    addBlock("looks", "Show", {153,102,255,255});

    // SOUND
    y = 20;
    addBlock("sound", "Play sound", {207,99,207,255});

    // EVENTS
    y = 20;
    addBlock("events", "When clicked", {255,191,0,255});

    // CONTROL
    y = 20;
    addBlock("control", "Wait 1 sec", {255,171,25,255});
    addBlock("control", "Repeat 10", {255,171,25,255});

    // SENSING
    y = 20;
    addBlock("sensing", "Touching?", {92,177,214,255});

    // OPERATORS
    y = 20;
    addBlock("operators", "x + y", {89,192,89,255});

    // VARIABLES
    y = 20;
    addBlock("variables", "Set variable", {255,140,26,255});

//    int startX = codeBlocksArea.x + 20;
//
//    codeButtons.push_back({{startX, 20, 150, 25}, "looks", "Say"});
//    codeButtons.push_back({{startX, 80, 150, 25}, "looks", "Hide"});
//    codeButtons.push_back({{startX,140, 150, 25}, "looks", "Show"});
//
//    codeButtons.push_back({{startX, 20, 150, 25}, "motion", "Move"});
//    codeButtons.push_back({{startX, 80, 150, 25}, "motion", "Turn"});
//
//    codeButtons.push_back({{startX, 20, 150, 25}, "events", "When Clicked"});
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

    SDL_SetRenderDrawColor(renderer, 180, 220, 255, 255);
    SDL_RenderFillRect(renderer, &codeBlocksArea);

    SDL_SetRenderDrawColor(renderer, 210, 210, 210, 255);
    SDL_RenderFillRect(renderer, &sequenceArea);


    // Categories
    for (auto &cat : categories)
    {
        SDL_SetRenderDrawColor(renderer,
                               cat.color.r,
                               cat.color.g,
                               cat.color.b,
                               255);

        SDL_RenderFillRect(renderer, &cat.rect);
    }

    // Code buttons (only active category)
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

//            drawText(renderer,
//                     btn.name,
//                     btn.rect.x + 10,
//                     btn.rect.y + 5);
        }
    }

    // Sequence
    int y = codePanel.y + 20;

    for (auto &item : sequence)
    {
        SDL_Rect r = {sequenceArea.x + 20, y, 180, 30};

        SDL_Color color;

        for (auto &btn : codeButtons)
            if (btn.category == item.category)
                color = btn.color;

        SDL_SetRenderDrawColor(renderer,
                               color.r,
                               color.g,
                               color.b,
                               255);

        SDL_RenderFillRect(renderer, &r);

//        drawText(renderer,
//                 item.name,
//                 r.x + 10,
//                 r.y + 5);

        y += 40;
    }

    // Clear button
    SDL_SetRenderDrawColor(renderer, 200, 0, 0, 255);
    SDL_RenderFillRect(renderer, &clearButton);
//    drawText(renderer, "Clear",
//             clearButton.x + 20,
//             clearButton.y + 5);
}

void UI::handleClick(int mx, int my)
{
    // Category switch
    for (auto &cat : categories)
        if (pointInRect(mx, my, cat.rect))
            activeCategory = cat.name;

    // Code add
    for (auto &btn : codeButtons)
        if (btn.category == activeCategory &&
            pointInRect(mx, my, btn.rect))
            sequence.push_back({btn.category, btn.name});

    // Clear sequence
    if (pointInRect(mx, my, clearButton))
        sequence.clear();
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

