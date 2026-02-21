//
// Created by Markazi.co on 2/19/2026.
//

#ifndef UI_H
#define UI_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <string>
#include <vector>
#include "structures.h"
#include "Setting_Panel.h"
#include "VariablesPanel.h"

// Forward declaration of TTF_Font
struct _TTF_Font;
typedef struct _TTF_Font TTF_Font;

// Data sent to backend later
struct CodeItem {
    int blockId;
    std::string category;
    std::string displayName;
    double number1, number2;
    std::string text1, text2;
    // Which fields this block actually uses (set from BlockData when added)
    bool hasNumber1 = false;
    bool hasNumber2 = false;
    bool hasText1   = false;
    bool hasText2   = false;
};

class UI {
public:
    UI(int width, int height);
    ~UI();

    void updateLayout(int width, int height);
    void render(SDL_Renderer* renderer);
    void handleClick(int mouseX, int mouseY);
    void loadSprite(SDL_Renderer* renderer, const std::string& imagePath);
    void moveSprite(int dx, int dy);
    void resetSpritePosition();
    bool wasStartClicked() const { return startClicked; }
    void resetStartClicked() { startClicked = false; }
    bool wasResetClicked() const { return resetClicked; }
    void resetResetClicked() { resetClicked = false; }
    void setSpriteVisible(bool visible);
    void setSpriteSize(double size);
    void handleMouseMove(int mx, int my);
    void handleMouseUp();
    void handleTextInput(const char* text);
    void handleKeyDown(SDL_Keycode key);
    void setSprite(Sprite* sprite) { currentSprite = sprite;}
    SDL_Point stageToScreen(double stageX, double stageY) const;
    SDL_Point screenToStage(int screenX, int screenY) const;
    void setSpriteScreenPos(double stageX, double stageY);

    const std::vector<CodeItem>& getSequence() const;
    std::vector<Block> getBlocksForExecution() const;

    SDL_Rect getStagePanel() const { return stagePanel; }
    SDL_Rect getSpriteRect() const { return spriteRect; }

    void clearSequence();
    void addToSequence(const CodeItem& item);
    void updateSpriteInfo(double x, double y, double size, double direction);

    SettingPanel* getSettingPanel() { return &settingPanel; }


private:

    VariablesPanel variablesPanel;
    bool variablesPanelOpen;
    SDL_Rect variablesButton;
    TTF_Font* fontNormal;  // Normal font (16pt)
    TTF_Font* fontSmall;   // Small font (12pt) for long text
    TTF_Font* fontLarge;   // Large font (20pt) for titles

    SDL_Texture* spriteTexture;
    SDL_Rect spriteRect;
    SDL_Rect spriteSrcRect;
    SDL_Rect startButton;
    SDL_Rect resetButton;
    int spriteWidth;
    int spriteHeight;
    bool spriteLoaded;
    bool startClicked=false;
    float spriteScale;
    int spriteYOffset;
    bool resetClicked = false;
    bool isVisible = true;
    bool isDragging = false;
    int dragOffsetX = 0;
    int dragOffsetY = 0;
    bool isDraggingBlock = false;
    int draggingBlockIndex = -1;
    int blockDragOffsetY = 0;
    int ghostY = 0;
    double displayX = 0;
    double displayY = 0;
    double displaySize = 100;
    double displayDirection = 0;
    SettingPanel settingPanel;
    bool settingPanelOpen = false;
    bool settingPanelInitialized = false;
    SDL_Rect settingsButton;
    Sprite* currentSprite;


    // ── Inline sequence-block editing ──────────────────────────
    // Which block in the sequence is being edited (-1 = none)
    int  editingBlockIndex = -1;
    // Which field: 0=number1, 1=number2, 2=text1, 3=text2
    int  editingField      = -1;
    std::string editBuf;           // current typed text
    bool editActive        = false;

    void drawText(SDL_Renderer* renderer,
                  const std::string& text,
                  int x, int y,
                  SDL_Color color = {255, 255, 255, 255},
                  int fontSize = 16);  // Added fontSize parameter

    bool isLongText(const std::string& text);  // Helper to check text length

    struct Category {
        SDL_Rect rect;
        std::string name;
        SDL_Color color;
    };

    struct CodeButton
    {
        SDL_Rect rect;
        int blockId;
        std::string category;
        std::string name;
        SDL_Color color;
        // Default parameter values
        double defaultNumber1;
        double defaultNumber2;
        std::string defaultText1;
        std::string defaultText2;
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