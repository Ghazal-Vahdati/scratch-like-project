//
// Created by Markazi.co on 2/21/2026.
//
#include "VariablesPanel.h"
#include <algorithm>

static bool pointInRect(int x, int y, const SDL_Rect& r) {
    return (x >= r.x && x <= r.x + r.w && y >= r.y && y <= r.y + r.h);
}

VariablesPanel::VariablesPanel()
        : renderer(nullptr)
        , font(nullptr)
        , bounds{0, 0, 250, 300}
        , currentSprite(nullptr)
        , scrollOffset(0)
        , maxScroll(0)
        , visible(true)
        , open(true)
        , showAddDialog(false)
        , isStringVar(false)
        , editingIndex(-1)
        , editingValue(false)
        , textInputActive(false)
{
    newVarName = "";
    newVarValue = "";
    editBuf = "";
}

VariablesPanel::~VariablesPanel() {
}

void VariablesPanel::init(SDL_Renderer* r, TTF_Font* f) {
    renderer = r;
    font = f;
}

void VariablesPanel::setBounds(int x, int y, int w, int h) {
    bounds = {x, y, w, h};
    updateLayout();
}

void VariablesPanel::setSprite(Sprite* sprite) {
    currentSprite = sprite;
    updateFromSprite();
}

void VariablesPanel::updateFromSprite() {
    if (!currentSprite) return;

    variables.clear();

    for (const auto& pair : currentSprite->spriteVariables) {
        VariableUI var;
        var.name = pair.first;
        var.numValue = pair.second.numValue;
        var.strValue = pair.second.strValue;
        var.isString = pair.second.isString;
        variables.push_back(var);
    }

    updateLayout();
}

void VariablesPanel::updateLayout() {
    int y = bounds.y + 30;  // Start below header
    int itemHeight = 30;
    int itemWidth = bounds.w - 20;

    for (size_t i = 0; i < variables.size(); i++) {
        variables[i].rect = {bounds.x + 10, y, itemWidth, itemHeight};
        variables[i].editBtn = {bounds.x + bounds.w - 60, y + 5, 25, 20};
        variables[i].deleteBtn = {bounds.x + bounds.w - 30, y + 5, 20, 20};
        y += itemHeight + 5;
    }

    maxScroll = std::max(0, y - (bounds.y + bounds.h - 20));

    // Add dialog layout
    addNameRect = {bounds.x + 20, bounds.y + 100, 200, 25};
    addValueRect = {bounds.x + 20, bounds.y + 140, 200, 25};
    addConfirmRect = {bounds.x + 50, bounds.y + 180, 70, 25};
    addCancelRect = {bounds.x + 130, bounds.y + 180, 70, 25};
    stringToggleRect = {bounds.x + 20, bounds.y + 175, 15, 15};
}

void VariablesPanel::render(SDL_Renderer* r) {
    if (!visible || !open) return;

    // Panel background
    SDL_SetRenderDrawColor(r, 240, 240, 250, 230);
    SDL_RenderFillRect(r, &bounds);

    // Border
    SDL_SetRenderDrawColor(r, 100, 100, 150, 255);
    SDL_RenderDrawRect(r, &bounds);

    // Header
    SDL_Rect header = {bounds.x, bounds.y, bounds.w, 25};
    SDL_SetRenderDrawColor(r, 80, 80, 120, 255);
    SDL_RenderFillRect(r, &header);
    drawText("Variables", bounds.x + 10, bounds.y + 5, {255, 255, 255, 255}, 14);

    // Add variable button
    SDL_Rect addBtn = {bounds.x + bounds.w - 80, bounds.y + 2, 70, 21};
    SDL_SetRenderDrawColor(r, 60, 140, 60, 255);
    SDL_RenderFillRect(r, &addBtn);
    drawText("+ Add", addBtn.x + 10, addBtn.y + 3, {255, 255, 255, 255}, 10);

    if (showAddDialog) {
        drawAddDialog();
        return;
    }

    // Variables list
    int startY = bounds.y + 30 - scrollOffset;

    for (size_t i = 0; i < variables.size(); i++) {
        const auto& var = variables[i];
        SDL_Rect bgRect = {bounds.x + 5, startY, bounds.w - 10, 25};

        // Background
        SDL_SetRenderDrawColor(r, i % 2 ? 250 : 240, 240, 240, 255);
        SDL_RenderFillRect(r, &bgRect);

        // Variable name
        std::string display = var.name + ": ";
        if (var.isString) {
            display += "\"" + var.strValue + "\"";
        } else {
            display += std::to_string((int)var.numValue);
        }

        drawText(display, bounds.x + 10, startY + 5, {0, 0, 0, 255}, 12);

        // Edit button (small pencil)
        SDL_Rect editBtn = {bounds.x + bounds.w - 60, startY + 3, 25, 19};
        SDL_SetRenderDrawColor(r, 70, 70, 200, 255);
        SDL_RenderFillRect(r, &editBtn);
        drawText("E", editBtn.x + 8, editBtn.y + 3, {255, 255, 255, 255}, 10);

        // Delete button (red X)
        SDL_Rect delBtn = {bounds.x + bounds.w - 30, startY + 3, 25, 19};
        SDL_SetRenderDrawColor(r, 200, 50, 50, 255);
        SDL_RenderFillRect(r, &delBtn);
        drawText("X", delBtn.x + 8, delBtn.y + 3, {255, 255, 255, 255}, 10);

        startY += 30;
    }
}

void VariablesPanel::drawAddDialog() {
    // Semi-transparent overlay
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 100);
    SDL_Rect overlay = {bounds.x, bounds.y, bounds.w, bounds.h};
    SDL_RenderFillRect(renderer, &overlay);

    // Dialog box
    SDL_Rect dialog = {bounds.x + 20, bounds.y + 50, bounds.w - 40, 150};
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &dialog);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderDrawRect(renderer, &dialog);

    drawText("New Variable", dialog.x + 10, dialog.y + 5, {0, 0, 0, 255}, 14);

    // Name field
    SDL_RenderDrawRect(renderer, &addNameRect);
    drawText("Name: " + newVarName + (textInputActive && editingIndex == -2 ? "|" : ""),
             addNameRect.x + 5, addNameRect.y + 5, {0, 0, 0, 255}, 12);

    // Value field
    SDL_RenderDrawRect(renderer, &addValueRect);
    std::string valueDisplay = newVarValue;
    if (isStringVar) valueDisplay = "\"" + valueDisplay + "\"";
    drawText("Value: " + valueDisplay + (textInputActive && editingIndex == -3 ? "|" : ""),
             addValueRect.x + 5, addValueRect.y + 5, {0, 0, 0, 255}, 12);

    // String toggle
    SDL_RenderDrawRect(renderer, &stringToggleRect);
    if (isStringVar) {
        SDL_SetRenderDrawColor(renderer, 0, 150, 0, 255);
        SDL_Rect check = {stringToggleRect.x + 3, stringToggleRect.y + 3, 9, 9};
        SDL_RenderFillRect(renderer, &check);
    }
    drawText("String", stringToggleRect.x + 20, stringToggleRect.y, {0, 0, 0, 255}, 12);

    // Confirm button
    SDL_SetRenderDrawColor(renderer, 60, 140, 60, 255);
    SDL_RenderFillRect(renderer, &addConfirmRect);
    drawText("OK", addConfirmRect.x + 20, addConfirmRect.y + 5, {255, 255, 255, 255}, 12);

    // Cancel button
    SDL_SetRenderDrawColor(renderer, 140, 60, 60, 255);
    SDL_RenderFillRect(renderer, &addCancelRect);
    drawText("Cancel", addCancelRect.x + 10, addCancelRect.y + 5, {255, 255, 255, 255}, 10);
}

bool VariablesPanel::handleEvent(const SDL_Event* event) {
    if (!visible || !open) return false;

    if (event->type == SDL_MOUSEBUTTONDOWN) {
        int mx = event->button.x;
        int my = event->button.y;

        if (!pointInRect(mx, my, bounds)) return false;

        // Add button
        SDL_Rect addBtn = {bounds.x + bounds.w - 80, bounds.y + 2, 70, 21};
        if (pointInRect(mx, my, addBtn)) {
            showAddDialog = true;
            newVarName = "";
            newVarValue = "";
            isStringVar = false;
            return true;
        }

        if (showAddDialog) {
            if (pointInRect(mx, my, addNameRect)) {
                editingIndex = -2;  // Name field
                editingValue = false;
                editBuf = newVarName;
                textInputActive = true;
                SDL_StartTextInput();
                return true;
            }
            if (pointInRect(mx, my, addValueRect)) {
                editingIndex = -3;  // Value field
                editingValue = true;
                editBuf = newVarValue;
                textInputActive = true;
                SDL_StartTextInput();
                return true;
            }
            if (pointInRect(mx, my, stringToggleRect)) {
                isStringVar = !isStringVar;
                return true;
            }
            if (pointInRect(mx, my, addConfirmRect)) {
                if (!newVarName.empty() && currentSprite) {
                    myVariable newVar;
                    if (isStringVar) {
                        newVar.isString = true;
                        newVar.strValue = newVarValue;
                        newVar.numValue = 0;
                    } else {
                        newVar.isString = false;
                        newVar.numValue = newVarValue.empty() ? 0 : std::stod(newVarValue);
                        newVar.strValue = "";
                    }
                    currentSprite->spriteVariables[newVarName] = newVar;
                    updateFromSprite();
                }
                showAddDialog = false;
                textInputActive = false;
                SDL_StopTextInput();
                return true;
            }
            if (pointInRect(mx, my, addCancelRect)) {
                showAddDialog = false;
                textInputActive = false;
                SDL_StopTextInput();
                return true;
            }
            return true;
        }

        // Handle variable interactions
        int startY = bounds.y + 30 - scrollOffset;
        for (size_t i = 0; i < variables.size(); i++) {
            SDL_Rect editBtn = {bounds.x + bounds.w - 60, startY + 3, 25, 19};
            SDL_Rect delBtn = {bounds.x + bounds.w - 30, startY + 3, 25, 19};

            if (pointInRect(mx, my, editBtn)) {
                startEditing(i, true);
                return true;
            }
            if (pointInRect(mx, my, delBtn)) {
                if (currentSprite) {
                    currentSprite->spriteVariables.erase(variables[i].name);
                    updateFromSprite();
                }
                return true;
            }
            startY += 30;
        }
    }

    if (event->type == SDL_TEXTINPUT && textInputActive) {
        if (editingIndex == -2) {
            newVarName += event->text.text;
        } else if (editingIndex == -3) {
            newVarValue += event->text.text;
        } else if (editingIndex >= 0) {
            editBuf += event->text.text;
        }
        return true;
    }

    if (event->type == SDL_KEYDOWN && textInputActive) {
        if (event->key.keysym.sym == SDLK_BACKSPACE) {
            if (editingIndex == -2 && !newVarName.empty()) {
                newVarName.pop_back();
            } else if (editingIndex == -3 && !newVarValue.empty()) {
                newVarValue.pop_back();
            } else if (editingIndex >= 0 && !editBuf.empty()) {
                editBuf.pop_back();
            }
            return true;
        }
        if (event->key.keysym.sym == SDLK_RETURN) {
            stopEditing();
            return true;
        }
        if (event->key.keysym.sym == SDLK_ESCAPE) {
            if (showAddDialog) {
                showAddDialog = false;
            }
            stopEditing();
            return true;
        }
    }

    return false;
}

void VariablesPanel::startEditing(int index, bool valueField) {
    editingIndex = index;
    editingValue = valueField;
    if (index >= 0 && index < (int)variables.size()) {
        if (valueField) {
            editBuf = variables[index].isString ?
                      variables[index].strValue :
                      std::to_string((int)variables[index].numValue);
        } else {
            editBuf = variables[index].name;
        }
    }
    textInputActive = true;
    SDL_StartTextInput();
}

void VariablesPanel::stopEditing() {
    if (editingIndex >= 0 && editingIndex < (int)variables.size() && currentSprite) {
        std::string oldName = variables[editingIndex].name;
        myVariable var = currentSprite->spriteVariables[oldName];

        if (editingValue) {
            // Update value
            if (var.isString) {
                var.strValue = editBuf;
            } else {
                var.numValue = editBuf.empty() ? 0 : std::stod(editBuf);
            }
            currentSprite->spriteVariables[oldName] = var;
        } else {
            // Rename variable
            currentSprite->spriteVariables[editBuf] = var;
            currentSprite->spriteVariables.erase(oldName);
        }
        updateFromSprite();
    }

    editingIndex = -1;
    editBuf.clear();
    textInputActive = false;
    SDL_StopTextInput();
}

void VariablesPanel::drawText(const std::string& text, int x, int y, SDL_Color color, int fontSize) {
    if (!font || text.empty()) return;

    // Use the font (you might want to create different sizes)
    TTF_Font* useFont = font;  // Assume font is already the right size

    SDL_Surface* surface = TTF_RenderText_Blended(useFont, text.c_str(), color);
    if (!surface) return;

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (texture) {
        SDL_Rect dest = {x, y, surface->w, surface->h};
        SDL_RenderCopy(renderer, texture, nullptr, &dest);
        SDL_DestroyTexture(texture);
    }
    SDL_FreeSurface(surface);
}