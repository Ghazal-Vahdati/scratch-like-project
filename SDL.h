#ifndef SCRATCH_SDL_H
#define SCRATCH_SDL_H

#include <iostream>
#include <vector>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL2_gfx.h>

struct Block;
void mouseClick(SDL_Event event);
void renderBlocks(SDL_Renderer* renderer);
void renderLayout(SDL_Renderer* renderer);
void renderSprite(SDL_Renderer* renderer);
void initLayout(int width, int height);

extern std::vector<Block> blocks;
extern SDL_Rect paletteBlock;
extern SDL_Rect paletteArea, scriptArea, stageArea, controlBar;

#endif