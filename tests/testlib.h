// Shared test utilities. Use tprintf() instead of printf() for
// unbuffered output that survives checkpoint/restore.
#ifndef TESTLIB_H
#define TESTLIB_H

#include <stdarg.h>
#include <stdio.h>
#include <unistd.h>
#include <SDL2/SDL.h>

/* Unbuffered printf to stdout via write(). Necessary because stdio
 * buffers are part of process memory and get restored along with
 * everything else, losing buffered output. */
__attribute__((format(printf, 1, 2))) static void tprintf(const char *fmt, ...) {
    char buf[256];
    va_list ap;
    va_start(ap, fmt);
    int len = vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    write(1, buf, len);
}

/* Simple helper functions for SDL initialization, frame rendering, and quitting */
SDL_Window* window;
SDL_Renderer *renderer;

void sdl_init() {
    SDL_setenv("SDL_VIDEODRIVER", "dummy", 1);
    SDL_Init(SDL_INIT_VIDEO);

    window = SDL_CreateWindow("Title",SDL_WINDOWPOS_UNDEFINED,
            SDL_WINDOWPOS_UNDEFINED,
            640,
            480,
            SDL_WINDOW_SHOWN);

    renderer = SDL_CreateRenderer(window,-1,SDL_RENDERER_SOFTWARE);
}


void sdl_frame() {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    SDL_RenderPresent(renderer);
}

void sdl_quit() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

#endif
