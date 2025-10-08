#include <SDL3/SDL_events.h>
#include <cstdio>

#include <SDL3/SDL.h>

#include "common/util.hpp"

int main()
{
    bassert(SDL_Init(SDL_INIT_VIDEO));

    SDL_Window* window = SDL_CreateWindow("Hello SDL3",
                                          800, 600,
                                          SDL_WINDOW_RESIZABLE);
    bassert(window);
    
    bool running = true;
    while (running)
    {
        SDL_Event event;
        while(SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                running = false;
            }
        }
    }

    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
