#include <cstdio>

#include <glad/glad.h>
#include <SDL3/SDL.h>
// #include <SDL3/sdl_opengl.h>

#include "common/common.hpp"
#include "common/gl_glue.hpp"
#include "renderer/renderer.hpp"

int main()
{
    bassert(SDL_Init(SDL_INIT_VIDEO));

    SDL_Window* window = SDL_CreateWindow("Hello SDL3",
                                          800, 600,
                                          SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    bassert(window);

    SDL_GLContext gl_ctx = SDL_GL_CreateContext(window);
    SDL_GL_MakeCurrent(window, gl_ctx);
    SDL_GL_SetSwapInterval(1);

    gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress);
    trace("Vendor:   %s", glGetString(GL_VENDOR));
    trace("Renderer: %s", glGetString(GL_RENDERER));
    trace("Version:  %s", glGetString(GL_VERSION));

    renderer_init();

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

        glg_clear(V4(1.0f, 0.0f, 0.0f, 0.0f));
        glg_set_viewport_size(V2I(800, 600));

        renderer_add_vert(V2(-0.5f, -0.5f), V4(1.0f, 0.0f, 0.0f, 1.0f));
        renderer_add_vert(V2(0.5f, -0.5f), V4(0.0f, 1.0f, 0.0f, 1.0f));
        renderer_add_vert(V2(0.0f, 0.5f), V4(0.0f, 0.0f, 1.0f, 1.0f));

        // glViewport(0, 0, 800, 600);
        // glClearColor(1.0f, 0.0f, 0.0f, 0.0f);
        // glClear(GL_COLOR_BUFFER_BIT);

        // glBegin(GL_TRIANGLES);
        //     glColor3f(1.0f, 0.0f, 0.0f); // Red
        //     glVertex2f(-0.5f, -0.5f);

        //     glColor3f(0.0f, 1.0f, 0.0f); // Green
        //     glVertex2f(0.5f, -0.5f);

        //     glColor3f(0.0f, 0.0f, 1.0f); // Blue
        //     glVertex2f(0.0f, 0.5f);
        // glEnd();

        renderer_draw();

        SDL_GL_SwapWindow(window);
    }

    SDL_GL_DestroyContext(gl_ctx);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
