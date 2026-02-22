#ifndef UI_H
#define UI_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <string>
#include <vector>
#include "structures.h"
#include "Setting_Panel.h"
#include "VariablesPanel.h"

struct _TTF_Font;
typedef struct _TTF_Font TTF_Font;


// ── Data a block carries into the execution sequence ────────────────────────
struct CodeItem {
    int         blockId;
    std::string category;
    std::string displayName;
    double      number1, number2;
    std::string text1, text2;
    bool        hasNumber1 = false;
    bool        hasNumber2 = false;
    bool        hasText1   = false;
    bool        hasText2   = false;
};

// ── Internal sub-types (kept here so ui.cpp can use them directly) ───────────
struct UiCategory {
    SDL_Rect    rect;
    std::string name;
    SDL_Color   color;
};

struct UiCodeButton {
    SDL_Rect    rect;
    int         blockId;
    std::string category;
    std::string name;
    SDL_Color   color;
    double      defaultNumber1;
    double      defaultNumber2;
    std::string defaultText1;
    std::string defaultText2;
};

// ── Main UI state ────────────────────────────────────────────────────────────
struct UI {
    // Fonts
    TTF_Font* fontNormal;
    TTF_Font* fontSmall;
    TTF_Font* fontLarge;

    // Sprite rendering
    SDL_Texture* spriteTexture;
    SDL_Rect     spriteRect;
    SDL_Rect     spriteSrcRect;
    int          spriteWidth;
    int          spriteHeight;
    bool         spriteLoaded;
    float        spriteScale;
    int          spriteYOffset;
    bool         isVisible;

    // Sprite drag
    bool isDragging;
    int  dragOffsetX;
    int  dragOffsetY;

    // Block drag-reorder
    bool isDraggingBlock;
    int  draggingBlockIndex;
    int  blockDragOffsetY;
    int  ghostY;

    // Displayed sprite info (stage coordinates)
    double displayX;
    double displayY;
    double displaySize;
    double displayDirection;

    // Layout rects
    SDL_Rect categoryPanel;
    SDL_Rect codePanel;
    SDL_Rect stagePanel;
    SDL_Rect codeBlocksArea;
    SDL_Rect sequenceArea;
    SDL_Rect clearButton;
    SDL_Rect startButton;
    SDL_Rect resetButton;
    SDL_Rect settingsButton;
    SDL_Rect variablesButton;
    SDL_Rect saveButton;
    SDL_Rect loadButton;
    SDL_Rect logButton;
    SDL_Rect soundButton;
    bool soundButtonClicked;

    // Panels
    SettingPanel  settingPanel;
    bool          settingPanelOpen;
    bool          settingPanelInitialized;
    VariablesPanel variablesPanel;
    bool           variablesPanelOpen;

    // Block palette + sequence
    std::vector<UiCategory>   categories;
    std::vector<UiCodeButton> codeButtons;
    std::vector<CodeItem>     sequence;
    std::string               activeCategory;

    // Inline sequence-block editing
    int         editingBlockIndex;
    int         editingField;       // 0=number1  1=number2  2=text1  3=text2
    std::string editBuf;
    bool        editActive;

    // Button-press flags (consumed by main loop)
    bool startClicked;
    bool resetClicked;
    bool saveClicked;
    bool loadClicked;
    bool logPanelOpen;
    std::vector<std::string> executionLog;

    // Backdrop
    SDL_Texture* backdropTexture;
    bool backdropLoaded;

    // Sound flag
    bool soundEnabled;

    // Pointer to the game sprite (owned by main)
    Sprite* currentSprite;
};

void ui_save_project(UI* ui);
void ui_load_project(UI* ui);

// ── Lifecycle ────────────────────────────────────────────────────────────────
void ui_init        (UI* ui, int width, int height);
void ui_destroy     (UI* ui);
void ui_update_layout(UI* ui, int width, int height);

// ── Per-frame ────────────────────────────────────────────────────────────────
void ui_render      (UI* ui, SDL_Renderer* renderer);

// ── Input ────────────────────────────────────────────────────────────────────
void ui_handle_click     (UI* ui, int mouseX, int mouseY);
void ui_handle_mouse_move(UI* ui, int mx, int my);
void ui_handle_mouse_up  (UI* ui);
void ui_handle_text_input(UI* ui, const char* text);
void ui_handle_key_down  (UI* ui, SDL_Keycode key);

// ── Sprite control ───────────────────────────────────────────────────────────
void       ui_load_sprite       (UI* ui, SDL_Renderer* renderer, const std::string& imagePath);
void       ui_load_backdrop(UI* ui, SDL_Renderer* renderer, const std::string& path);
void       ui_move_sprite       (UI* ui, int dx, int dy);
void       ui_reset_sprite_pos  (UI* ui);
void       ui_set_sprite_visible(UI* ui, bool visible);
void       ui_set_sprite_size   (UI* ui, double size);
void       ui_set_sprite_screen_pos(UI* ui, double stageX, double stageY);
void       ui_update_sprite_info(UI* ui, double x, double y, double size, double direction);
void       ui_set_sprite        (UI* ui, Sprite* sprite);

// ── Coordinate helpers ───────────────────────────────────────────────────────
SDL_Point  ui_stage_to_screen(const UI* ui, double stageX, double stageY);
SDL_Point  ui_screen_to_stage(const UI* ui, int screenX, int screenY);

// ── Sequence helpers ─────────────────────────────────────────────────────────
const std::vector<CodeItem>& ui_get_sequence        (const UI* ui);
std::vector<Block>           ui_get_blocks_for_exec (const UI* ui);
void                         ui_clear_sequence      (UI* ui);
void                         ui_add_to_sequence     (UI* ui, const CodeItem& item);

// ── Button-flag accessors ────────────────────────────────────────────────────
bool ui_was_start_clicked (const UI* ui);
void ui_reset_start_clicked(UI* ui);
bool ui_was_reset_clicked (const UI* ui);
void ui_reset_reset_clicked(UI* ui);

// ── Layout getters ───────────────────────────────────────────────────────────
SDL_Rect ui_get_stage_panel (const UI* ui);
SDL_Rect ui_get_sprite_rect (const UI* ui);

#endif