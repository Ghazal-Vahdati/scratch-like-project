//
// Created by pc on 2/20/2026.
//

#ifndef SCRATCH_LIKE_PROJECT_SETTING_PANEL_H
#define SCRATCH_LIKE_PROJECT_SETTING_PANEL_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <string>
#include <iostream>
using namespace std;
using namespace std;

enum EditField {
    EDIT_NONE = 0,
    EDIT_X,
    EDIT_Y,
    EDIT_SIZE,
    EDIT_ROTATION,
    EDIT_NAME
};

struct bgEntry {
    string  name;
    string  path;
    SDL_Texture* thumb;
    SDL_Texture* full;
};

struct spriteInfo {
    string name;
    string imagePath;
    SDL_Texture* texture;
    double x;
    double y;
    double size;
    double rotation;
    bool visible;
    bool dragging;
    int dragOffX;
    int dragOffY;
};

struct SettingPanel {
    SDL_Renderer* renderer;
    TTF_Font* font;
    SDL_Rect bounds ;
    bool open;
    bgEntry bgs[2];
    int activeBg;
    spriteInfo sprites [2];
    int activeSprite;
    bool BgSectionOpen;
    bool SpriteSectionOpen;
    EditField editField;
    string editBuf;
    bool textInputOn;
    bool browseRequested;
};

void setting_init (SettingPanel* s, SDL_Renderer* r, TTF_Font* font);
void setting_set_bg_slot (SettingPanel* s, int idx, const string& name, const string& path, SDL_Texture* thumb, SDL_Texture* full);
void setting_replace_bg_slot (SettingPanel* s, int idx, const std::string& name, const std::string& path, SDL_Texture* thumb, SDL_Texture* full);
void setting_set_sprite_slot (SettingPanel* s, int idx, const std::string& name, const std::string& path, SDL_Texture* tex, double x, double y, double size, double rotation, bool visible);
void setting_set_bounds (SettingPanel* s, const SDL_Rect& stagePanel);
SDL_Texture* setting_active_bg_texture (const SettingPanel* s);

int setting_active_sprite_index (const SettingPanel* s);
SDL_Texture* setting_active_sprite_texture (const SettingPanel* s);
bool setting_active_sprite_visible (const SettingPanel* s);
double setting_active_sprite_rotation (const SettingPanel* s);

SDL_Rect setting_active_sprite_rect (const SettingPanel* s);

SDL_Texture* setting_get_sprite_texture(const SettingPanel* s, int idx);

bool setting_handle_event(SettingPanel* s, const SDL_Event* e, const SDL_Rect& stagePanel);

void setting_render(SettingPanel* s);

#endif //SCRATCH_LIKE_PROJECT_SETTING_PANEL_H