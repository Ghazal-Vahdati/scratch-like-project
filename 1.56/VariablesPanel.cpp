#include "VariablesPanel.h"
#include <algorithm>

// ── Internal helpers ────────────────────────────────────────────────────────

static bool vp_point_in_rect(int x, int y, const SDL_Rect& r) {
    return (x >= r.x && x <= r.x + r.w && y >= r.y && y <= r.y + r.h);
}

static void vp_draw_text(VariablesPanel* vp, const std::string& text,
                         int x, int y, SDL_Color color, int /*fontSize*/ = 12)
{
    if (!vp->font || text.empty()) return;
    SDL_Surface* surface = TTF_RenderText_Blended(vp->font, text.c_str(), color);
    if (!surface) return;
    SDL_Texture* texture = SDL_CreateTextureFromSurface(vp->renderer, surface);
    if (texture) {
        SDL_Rect dest = {x, y, surface->w, surface->h};
        SDL_RenderCopy(vp->renderer, texture, nullptr, &dest);
        SDL_DestroyTexture(texture);
    }
    SDL_FreeSurface(surface);
}

static void vp_draw_add_dialog(VariablesPanel* vp) {
    // Semi-transparent overlay
    SDL_SetRenderDrawBlendMode(vp->renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(vp->renderer, 0, 0, 0, 100);
    SDL_Rect overlay = {vp->bounds.x, vp->bounds.y, vp->bounds.w, vp->bounds.h};
    SDL_RenderFillRect(vp->renderer, &overlay);

    // Dialog box
    SDL_Rect dialog = {vp->bounds.x + 20, vp->bounds.y + 50, vp->bounds.w - 40, 150};
    SDL_SetRenderDrawColor(vp->renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(vp->renderer, &dialog);
    SDL_SetRenderDrawColor(vp->renderer, 0, 0, 0, 255);
    SDL_RenderDrawRect(vp->renderer, &dialog);

    vp_draw_text(vp, "New Variable", dialog.x + 10, dialog.y + 5, {0,0,0,255}, 14);

    // Name field
    SDL_RenderDrawRect(vp->renderer, &vp->addNameRect);
    std::string nameLine = "Name: " + vp->newVarName +
                           (vp->textInputActive && vp->editingIndex == -2 ? "|" : "");
    vp_draw_text(vp, nameLine, vp->addNameRect.x + 5, vp->addNameRect.y + 5, {0,0,0,255}, 12);

    // Value field
    SDL_RenderDrawRect(vp->renderer, &vp->addValueRect);
    std::string valDisplay = vp->newVarValue;
    if (vp->isStringVar) valDisplay = "\"" + valDisplay + "\"";
    std::string valLine = "Value: " + valDisplay +
                          (vp->textInputActive && vp->editingIndex == -3 ? "|" : "");
    vp_draw_text(vp, valLine, vp->addValueRect.x + 5, vp->addValueRect.y + 5, {0,0,0,255}, 12);

    // String toggle checkbox
    SDL_RenderDrawRect(vp->renderer, &vp->stringToggleRect);
    if (vp->isStringVar) {
        SDL_SetRenderDrawColor(vp->renderer, 0, 150, 0, 255);
        SDL_Rect check = {vp->stringToggleRect.x + 3, vp->stringToggleRect.y + 3, 9, 9};
        SDL_RenderFillRect(vp->renderer, &check);
    }
    vp_draw_text(vp, "String", vp->stringToggleRect.x + 20, vp->stringToggleRect.y, {0,0,0,255}, 12);

    // Confirm button
    SDL_SetRenderDrawColor(vp->renderer, 60, 140, 60, 255);
    SDL_RenderFillRect(vp->renderer, &vp->addConfirmRect);
    vp_draw_text(vp, "OK", vp->addConfirmRect.x + 20, vp->addConfirmRect.y + 5, {255,255,255,255}, 12);

    // Cancel button
    SDL_SetRenderDrawColor(vp->renderer, 140, 60, 60, 255);
    SDL_RenderFillRect(vp->renderer, &vp->addCancelRect);
    vp_draw_text(vp, "Cancel", vp->addCancelRect.x + 10, vp->addCancelRect.y + 5, {255,255,255,255}, 10);
}

// ── Public API ──────────────────────────────────────────────────────────────

void vp_init(VariablesPanel* vp, SDL_Renderer* renderer, TTF_Font* font) {
    vp->renderer      = renderer;
    vp->font          = font;
    vp->bounds        = {0, 0, 250, 300};
    vp->currentSprite = nullptr;
    vp->scrollOffset  = 0;
    vp->maxScroll     = 0;
    vp->visible       = true;
    vp->open          = true;
    vp->showAddDialog = false;
    vp->newVarName    = "";
    vp->newVarValue   = "";
    vp->isStringVar   = false;
    vp->editingIndex  = -1;
    vp->editingValue  = false;
    vp->editBuf       = "";
    vp->textInputActive = false;
}

void vp_set_bounds(VariablesPanel* vp, int x, int y, int w, int h) {
    vp->bounds = {x, y, w, h};
    vp_update_layout(vp);
}

void vp_set_sprite(VariablesPanel* vp, Sprite* sprite) {
    vp->currentSprite = sprite;
    vp_update_from_sprite(vp);
}

void vp_update_from_sprite(VariablesPanel* vp) {
    if (!vp->currentSprite) return;
    vp->variables.clear();
    for (const auto& pair : vp->currentSprite->spriteVariables) {
        VariableUI var;
        var.name     = pair.first;
        var.numValue = pair.second.numValue;
        var.strValue = pair.second.strValue;
        var.isString = pair.second.isString;
        vp->variables.push_back(var);
    }
    vp_update_layout(vp);
}

void vp_update_layout(VariablesPanel* vp) {
    int y          = vp->bounds.y + 30;
    int itemHeight = 30;
    int itemWidth  = vp->bounds.w - 20;

    for (size_t i = 0; i < vp->variables.size(); i++) {
        vp->variables[i].rect      = {vp->bounds.x + 10, y, itemWidth, itemHeight};
        vp->variables[i].editBtn   = {vp->bounds.x + vp->bounds.w - 60, y + 5, 25, 20};
        vp->variables[i].deleteBtn = {vp->bounds.x + vp->bounds.w - 30, y + 5, 20, 20};
        y += itemHeight + 5;
    }

    vp->maxScroll = std::max(0, y - (vp->bounds.y + vp->bounds.h - 20));

    // Add-dialog layout
    vp->addNameRect      = {vp->bounds.x + 20, vp->bounds.y + 100, 200, 25};
    vp->addValueRect     = {vp->bounds.x + 20, vp->bounds.y + 140, 200, 25};
    vp->addConfirmRect   = {vp->bounds.x + 50, vp->bounds.y + 180,  70, 25};
    vp->addCancelRect    = {vp->bounds.x + 130,vp->bounds.y + 180,  70, 25};
    vp->stringToggleRect = {vp->bounds.x + 20, vp->bounds.y + 175,  15, 15};
}

void vp_render(VariablesPanel* vp) {
    if (!vp->visible || !vp->open) return;

    // Panel background + border
    SDL_SetRenderDrawColor(vp->renderer, 240, 240, 250, 230);
    SDL_RenderFillRect(vp->renderer, &vp->bounds);
    SDL_SetRenderDrawColor(vp->renderer, 100, 100, 150, 255);
    SDL_RenderDrawRect(vp->renderer, &vp->bounds);

    // Header
    SDL_Rect header = {vp->bounds.x, vp->bounds.y, vp->bounds.w, 25};
    SDL_SetRenderDrawColor(vp->renderer, 80, 80, 120, 255);
    SDL_RenderFillRect(vp->renderer, &header);
    vp_draw_text(vp, "Variables", vp->bounds.x + 10, vp->bounds.y + 5, {255,255,255,255}, 14);

    // Add button
    SDL_Rect addBtn = {vp->bounds.x + vp->bounds.w - 80, vp->bounds.y + 2, 70, 21};
    SDL_SetRenderDrawColor(vp->renderer, 60, 140, 60, 255);
    SDL_RenderFillRect(vp->renderer, &addBtn);
    vp_draw_text(vp, "+ Add", addBtn.x + 10, addBtn.y + 3, {255,255,255,255}, 10);

    if (vp->showAddDialog) {
        vp_draw_add_dialog(vp);
        return;
    }

    // Variable list
    int startY = vp->bounds.y + 30 - vp->scrollOffset;
    for (size_t i = 0; i < vp->variables.size(); i++) {
        const auto& var = vp->variables[i];
        SDL_Rect bgRect = {vp->bounds.x + 5, startY, vp->bounds.w - 10, 25};
        SDL_SetRenderDrawColor(vp->renderer, i % 2 ? 250 : 240, 240, 240, 255);
        SDL_RenderFillRect(vp->renderer, &bgRect);

        std::string display = var.name + ": ";
        display += var.isString ? ("\"" + var.strValue + "\"")
                                : std::to_string((int)var.numValue);
        vp_draw_text(vp, display, vp->bounds.x + 10, startY + 5, {0,0,0,255}, 12);

        // Edit button
        SDL_Rect editBtn = {vp->bounds.x + vp->bounds.w - 60, startY + 3, 25, 19};
        SDL_SetRenderDrawColor(vp->renderer, 70, 70, 200, 255);
        SDL_RenderFillRect(vp->renderer, &editBtn);
        vp_draw_text(vp, "E", editBtn.x + 8, editBtn.y + 3, {255,255,255,255}, 10);

        // Delete button
        SDL_Rect delBtn = {vp->bounds.x + vp->bounds.w - 30, startY + 3, 25, 19};
        SDL_SetRenderDrawColor(vp->renderer, 200, 50, 50, 255);
        SDL_RenderFillRect(vp->renderer, &delBtn);
        vp_draw_text(vp, "X", delBtn.x + 8, delBtn.y + 3, {255,255,255,255}, 10);

        startY += 30;
    }
}

bool vp_handle_event(VariablesPanel* vp, const SDL_Event* event) {
    if (!vp->visible || !vp->open) return false;

    if (event->type == SDL_MOUSEBUTTONDOWN) {
        int mx = event->button.x;
        int my = event->button.y;

        if (!vp_point_in_rect(mx, my, vp->bounds)) return false;

        // Add button
        SDL_Rect addBtn = {vp->bounds.x + vp->bounds.w - 80, vp->bounds.y + 2, 70, 21};
        if (vp_point_in_rect(mx, my, addBtn)) {
            vp->showAddDialog = true;
            vp->newVarName    = "";
            vp->newVarValue   = "";
            vp->isStringVar   = false;
            return true;
        }

        if (vp->showAddDialog) {
            if (vp_point_in_rect(mx, my, vp->addNameRect)) {
                vp->editingIndex  = -2;
                vp->editingValue  = false;
                vp->editBuf       = vp->newVarName;
                vp->textInputActive = true;
                SDL_StartTextInput();
                return true;
            }
            if (vp_point_in_rect(mx, my, vp->addValueRect)) {
                vp->editingIndex  = -3;
                vp->editingValue  = true;
                vp->editBuf       = vp->newVarValue;
                vp->textInputActive = true;
                SDL_StartTextInput();
                return true;
            }
            if (vp_point_in_rect(mx, my, vp->stringToggleRect)) {
                vp->isStringVar = !vp->isStringVar;
                return true;
            }
            if (vp_point_in_rect(mx, my, vp->addConfirmRect)) {
                if (!vp->newVarName.empty() && vp->currentSprite) {
                    // Prevent duplicate names
                    if (vp->currentSprite->spriteVariables.count(vp->newVarName) == 0) {
                        myVariable newVar;
                        if (vp->isStringVar) {
                            newVar.isString  = true;
                            newVar.strValue  = vp->newVarValue;
                            newVar.numValue  = 0;
                        } else {
                            newVar.isString  = false;
                            newVar.numValue  = vp->newVarValue.empty() ? 0 : std::stod(vp->newVarValue);
                            newVar.strValue  = "";
                        }
                        vp->currentSprite->spriteVariables[vp->newVarName] = newVar;
                        vp_update_from_sprite(vp);
                    }
                }
                vp->showAddDialog   = false;
                vp->textInputActive = false;
                SDL_StopTextInput();
                return true;
            }
            if (vp_point_in_rect(mx, my, vp->addCancelRect)) {
                vp->showAddDialog   = false;
                vp->textInputActive = false;
                SDL_StopTextInput();
                return true;
            }
            return true;
        }

        // Variable row interactions
        int startY = vp->bounds.y + 30 - vp->scrollOffset;
        for (size_t i = 0; i < vp->variables.size(); i++) {
            SDL_Rect editBtn = {vp->bounds.x + vp->bounds.w - 60, startY + 3, 25, 19};
            SDL_Rect delBtn  = {vp->bounds.x + vp->bounds.w - 30, startY + 3, 25, 19};

            if (vp_point_in_rect(mx, my, editBtn)) {
                vp_start_editing(vp, (int)i, true);
                return true;
            }
            if (vp_point_in_rect(mx, my, delBtn)) {
                if (vp->currentSprite)
                    vp->currentSprite->spriteVariables.erase(vp->variables[i].name);
                vp_update_from_sprite(vp);
                return true;
            }
            startY += 30;
        }
    }

    if (event->type == SDL_TEXTINPUT && vp->textInputActive) {
        if      (vp->editingIndex == -2) vp->newVarName  += event->text.text;
        else if (vp->editingIndex == -3) vp->newVarValue += event->text.text;
        else if (vp->editingIndex >= 0)  vp->editBuf     += event->text.text;
        return true;
    }

    if (event->type == SDL_KEYDOWN && vp->textInputActive) {
        if (event->key.keysym.sym == SDLK_BACKSPACE) {
            if      (vp->editingIndex == -2 && !vp->newVarName.empty())  vp->newVarName.pop_back();
            else if (vp->editingIndex == -3 && !vp->newVarValue.empty()) vp->newVarValue.pop_back();
            else if (vp->editingIndex >= 0  && !vp->editBuf.empty())     vp->editBuf.pop_back();
            return true;
        }
        if (event->key.keysym.sym == SDLK_RETURN) {
            vp_stop_editing(vp);
            return true;
        }
        if (event->key.keysym.sym == SDLK_ESCAPE) {
            if (vp->showAddDialog) vp->showAddDialog = false;
            vp_stop_editing(vp);
            return true;
        }
    }

    return false;
}

void vp_start_editing(VariablesPanel* vp, int index, bool valueField) {
    vp->editingIndex = index;
    vp->editingValue = valueField;
    if (index >= 0 && index < (int)vp->variables.size()) {
        if (valueField) {
            vp->editBuf = vp->variables[index].isString
                          ? vp->variables[index].strValue
                          : std::to_string((int)vp->variables[index].numValue);
        } else {
            vp->editBuf = vp->variables[index].name;
        }
    }
    vp->textInputActive = true;
    SDL_StartTextInput();
}

void vp_stop_editing(VariablesPanel* vp) {
    if (vp->editingIndex >= 0 &&
        vp->editingIndex < (int)vp->variables.size() &&
        vp->currentSprite)
    {
        std::string oldName = vp->variables[vp->editingIndex].name;
        myVariable var = vp->currentSprite->spriteVariables[oldName];

        if (vp->editingValue) {
            if (var.isString)
                var.strValue = vp->editBuf;
            else
                var.numValue = vp->editBuf.empty() ? 0 : std::stod(vp->editBuf);
            vp->currentSprite->spriteVariables[oldName] = var;
        } else {
            // Rename: only allow if new name doesn't already exist
            if (!vp->editBuf.empty() &&
                vp->currentSprite->spriteVariables.count(vp->editBuf) == 0)
            {
                vp->currentSprite->spriteVariables[vp->editBuf] = var;
                vp->currentSprite->spriteVariables.erase(oldName);
            }
        }
        vp_update_from_sprite(vp);
    }

    vp->editingIndex    = -1;
    vp->editBuf.clear();
    vp->textInputActive = false;
    SDL_StopTextInput();
}