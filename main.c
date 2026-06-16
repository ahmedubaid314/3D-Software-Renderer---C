
#include <SDL2/SDL.h>
#include <stdbool.h>

int main(int argc, char *argv[]) {
  // Initialize SDL2 Video subsystem
  if (SDL_Init(SDL_INIT_VIDEO) < 0) {
    SDL_Log("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
    return 1;
  }

  // Create window
  SDL_Window *window =
      SDL_CreateWindow("SDL2 Draw Line Example", SDL_WINDOWPOS_CENTERED,
                       SDL_WINDOWPOS_CENTERED, 640, 480, SDL_WINDOW_SHOWN);

  if (!window) {
    SDL_Log("Window could not be created! SDL_Error: %s\n", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  // Create hardware-accelerated renderer
  SDL_Renderer *renderer = SDL_CreateRenderer(
      window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

  if (!renderer) {
    SDL_Log("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }

  // Main loop flag
  bool quit = false;
  SDL_Event event;

  // Game loop
  while (!quit) {
    // Handle events to keep the window responsive and allow closing it
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        quit = true;
      }
    }

    // 1. Clear the screen (Set background color to black)
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // 2. Draw the line (Set line color to white)
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    // Draws a diagonal line from top-left (100, 100) to bottom-right (540, 380)
    SDL_RenderDrawLine(renderer, 100, 100, 540, 380);

    // 3. Present the back-buffer to the screen
    SDL_RenderPresent(renderer);
  }

  // Cleanup resources
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();

  return 0;
}
