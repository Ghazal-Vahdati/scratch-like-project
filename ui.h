//
// Created by Markazi.co on 2/19/2026.
//

#ifndef UI_H
#define UI_H
#include <SDL2/SDL.h>

#include <string>
#include <vector>

// Data sent to backend later
struct CodeItem {
    std::string category;
    std::string name;
};

class UI {
public:
    UI(int width, int height);

    void updateLayout(int width, int height);
    void render(SDL_Renderer* renderer);
    void handleClick(int mouseX, int mouseY);

    const std::vector<CodeItem>& getSequence() const;

private:
    struct Category {
        SDL_Rect rect;
        std::string name;
        SDL_Color color;
    };

    struct CodeButton
    {
        SDL_Rect rect;
        std::string category;
        std::string name;
        SDL_Color color;
    };

    SDL_Rect categoryPanel;
    SDL_Rect codePanel;
    SDL_Rect stagePanel;
    SDL_Rect codeBlocksArea;
    SDL_Rect sequenceArea;
    SDL_Rect clearButton;

    std::vector<Category> categories;
    std::vector<CodeButton> codeButtons;
    std::vector<CodeItem> sequence;

    std::string activeCategory;

    void initCategories();
    void initCodeButtons();
    bool pointInRect(int x, int y, const SDL_Rect& r);
};

#endif