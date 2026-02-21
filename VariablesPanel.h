//
// Created by Markazi.co on 2/21/2026.
//

//
// Created for Scratch-like project
//

#ifndef VARIABLES_PANEL_H
#define VARIABLES_PANEL_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>
#include <vector>
#include <map>
#include "structures.h"

class VariablesPanel {
public:
    VariablesPanel();
    ~VariablesPanel();

    void init(SDL_Renderer* renderer, TTF_Font* font);
    void setBounds(int x, int y, int w, int h);
    void render(SDL_Renderer* renderer);
    bool handleEvent(const SDL_Event* event);

    void setSprite(Sprite* sprite);  // Link to current sprite
    void updateFromSprite();         // Refresh from sprite's variables

private:
    struct VariableUI {
        std::string name;
        double numValue;
        std::string strValue;
        bool isString;
        SDL_Rect rect;
        SDL_Rect editBtn;
        SDL_Rect deleteBtn;
    };

    SDL_Renderer* renderer;
    TTF_Font* font;
    SDL_Rect bounds;
    Sprite* currentSprite;

    std::vector<VariableUI> variables;
    int scrollOffset;
    int maxScroll;
    bool visible;
    bool open;

    // Add variable dialog
    bool showAddDialog;
    std::string newVarName;
    std::string newVarValue;
    bool isStringVar;
    SDL_Rect addNameRect;
    SDL_Rect addValueRect;
    SDL_Rect addConfirmRect;
    SDL_Rect addCancelRect;
    SDL_Rect stringToggleRect;

    // Editing
    int editingIndex;
    bool editingValue;
    std::string editBuf;
    bool textInputActive;

    void updateLayout();
    void drawText(const std::string& text, int x, int y, SDL_Color color, int fontSize = 12);
    void drawPanel();
    void drawAddDialog();
    void startEditing(int index, bool valueField);
    void stopEditing();
};

#endif