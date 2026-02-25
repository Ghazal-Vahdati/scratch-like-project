#ifndef VARIABLES_PANEL_H
#define VARIABLES_PANEL_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>
#include <vector>
#include "structures.h"

struct VariableUI {
    std::string name;
    double      numValue;
    std::string strValue;
    bool        isString;
    SDL_Rect    rect;
    SDL_Rect    editBtn;
    SDL_Rect    deleteBtn;
};

struct VariablesPanel {
    SDL_Renderer* renderer;
    TTF_Font*     font;
    SDL_Rect      bounds;
    Sprite*       currentSprite;

    std::vector<VariableUI> variables;
    int  scrollOffset;
    int  maxScroll;
    bool visible;
    bool open;

    // Add-variable dialog
    bool        showAddDialog;
    std::string newVarName;
    std::string newVarValue;
    bool        isStringVar;
    SDL_Rect    addNameRect;
    SDL_Rect    addValueRect;
    SDL_Rect    addConfirmRect;
    SDL_Rect    addCancelRect;
    SDL_Rect    stringToggleRect;

    // Inline editing
    int         editingIndex;
    bool        editingValue;
    std::string editBuf;
    bool        textInputActive;
};

// Lifecycle
void vp_init           (VariablesPanel* vp, SDL_Renderer* renderer, TTF_Font* font);
void vp_set_bounds     (VariablesPanel* vp, int x, int y, int w, int h);
void vp_set_sprite     (VariablesPanel* vp, Sprite* sprite);
void vp_update_from_sprite(VariablesPanel* vp);

// Per-frame
void vp_render         (VariablesPanel* vp);
bool vp_handle_event   (VariablesPanel* vp, const SDL_Event* event);

// Internal helpers (can stay in .cpp as static, declared here for clarity)
void vp_update_layout  (VariablesPanel* vp);
void vp_start_editing  (VariablesPanel* vp, int index, bool valueField);
void vp_stop_editing   (VariablesPanel* vp);

#endif