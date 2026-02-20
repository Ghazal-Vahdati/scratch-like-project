#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "ui.h"

// DO NOT include SDL_ttf.h here!

const int WINDOW_WIDTH = 1000;
const int WINDOW_HEIGHT = 700;

int main(int argc, char* argv[])
{
    SDL_Init(SDL_INIT_VIDEO);

    int imgFlags = IMG_INIT_PNG | IMG_INIT_JPG;
    if (!(IMG_Init(imgFlags) & imgFlags)) {
        SDL_Log("Failed to initialize SDL_image: %s", IMG_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
            "Scratch UI",
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            WINDOW_WIDTH,
            WINDOW_HEIGHT,
            SDL_WINDOW_SHOWN
    );

    SDL_Renderer* renderer =
            SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    UI ui(WINDOW_WIDTH, WINDOW_HEIGHT);
    ui.loadSprite(renderer, "Scratch-Cat-Cool.png");

    bool running = true;
    SDL_Event event;

    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = false;

            if (event.type == SDL_MOUSEBUTTONDOWN)
                ui.handleClick(event.button.x, event.button.y);
        }

        int w, h;
        SDL_GetWindowSize(window, &w, &h);
        ui.updateLayout(w, h);

        SDL_SetRenderDrawColor(renderer, 240, 240, 240, 255);
        SDL_RenderClear(renderer);

        ui.render(renderer);

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();

    return 0;
}