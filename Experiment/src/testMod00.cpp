#include <SDL.h>
#include <iostream>

SDL_Window* create_modal_window(SDL_Window* parent, const char* title, int width, int height) {
    int parent_x, parent_y;
    SDL_GetWindowPosition(parent, &parent_x, &parent_y);
    
    int parent_w, parent_h;
    SDL_GetWindowSize(parent, &parent_w, &parent_h);
    
    int modal_x = parent_x + (parent_w - width) / 2;
    int modal_y = parent_y + (parent_h - height) / 2;
    
    SDL_Window* modal = SDL_CreateWindow(
        title,
        modal_x, modal_y,
        width, height,
        SDL_WINDOW_MODAL | SDL_WINDOW_BORDERLESS
    );
    
    return modal;
}
