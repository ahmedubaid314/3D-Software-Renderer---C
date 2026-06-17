#include "include/mat.h"
#include "include/mesh.h"
#include "include/render.h"
#include "include/render_target.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#define FONT_SIZE 24

void render_text(SDL_Renderer *renderer, TTF_Font *font, const char *text, int x, int y, SDL_Color color) {
    SDL_Surface *surface = TTF_RenderText_Solid(font, text, color);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect rect = {x, y, surface->w, surface->h};
    SDL_RenderCopy(renderer, texture, NULL, &rect);
    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
}

int main() {
    const int SCREEN_WIDTH = 1920;
    const int SCREEN_HEIGHT = 1080;
    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();

    SDL_Window *window = SDL_CreateWindow(
        "Renderer",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH, SCREEN_HEIGHT,
        SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    TTF_Font *font = TTF_OpenFont("./assets/fonts/Ubuntu-Regular.ttf", FONT_SIZE);
    if (!font) {
        printf("Font load failed: %s\n", TTF_GetError());
        return 1;
    }

    SDL_Color textColor = {255, 255, 255, 255};
    RenderTarget *target = rendertarget_create(SCREEN_WIDTH, SCREEN_HEIGHT);
    Camera camera = {
        .position = {0, 0, 5},
        .forward = {0, 0, -1},
        .up = {0, 1, 0}};
    float fov = degrees_to_radians(45.0f);
    float aspect = (float)SCREEN_WIDTH / (float)SCREEN_HEIGHT;
    Mat4 projection = mat4_perspective(fov, aspect, 0.1f, 1000.0f);
    Mesh *mesh = mesh_load_OBJ("./assets/models/Suzanne_monkey.obj");
    float rotation = 0.0f;
    int running = 1;
    SDL_Event event;
    uint32_t frame_count = 0;
    uint32_t last_time = SDL_GetTicks();
    float fps = 0.0f;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }
        rendertarget_clear(target, COLOR_BLACK);
        Mat4 model = mat4_rotation_y(rotation);
        rotation += 0.02f;
        render_mesh(target, mesh, &camera, model, projection);
        SDL_Texture *texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STATIC, SCREEN_WIDTH, SCREEN_HEIGHT);
        SDL_UpdateTexture(texture, NULL, target->color_buffer, SCREEN_WIDTH * sizeof(uint32_t));
        SDL_RenderCopy(renderer, texture, NULL, NULL);

        // FPS counter
        frame_count++;
        uint32_t current_time = SDL_GetTicks();
        if (current_time - last_time >= 1000) {
            fps = (float)frame_count * 1000.0f / (current_time - last_time);
            last_time = current_time;
            frame_count = 0;
        }

        char fps_text[64];
        snprintf(fps_text, sizeof(fps_text), "FPS: %.1f", fps);

        char res_text[64];
        snprintf(res_text, sizeof(res_text), "Resolution: %dx%d", SCREEN_WIDTH, SCREEN_HEIGHT);

        render_text(renderer, font, fps_text, 10, SCREEN_HEIGHT - 60, textColor);
        render_text(renderer, font, res_text, 10, SCREEN_HEIGHT - 30, textColor);

        SDL_RenderPresent(renderer);
        SDL_DestroyTexture(texture);
        SDL_Delay(16);
    }
    rendertarget_free(target);
    mesh_free(mesh);
    TTF_CloseFont(font);
    SDL_Quit();
    return 0;
}
