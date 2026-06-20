#include "../include/scene.h"
#include "../include/mat.h"
#include "../include/render_target.h"

/*
    Scene Object
*/

SceneObject *sceneobject_create(Mesh *mesh, Texture *texture, Mat4 *initial, Mat4 *delta) {
    SceneObject *object = (SceneObject *)malloc(sizeof(SceneObject));

    object->mesh = mesh;
    object->texture = texture;
    object->initial = initial;
    object->delta = delta;

    return object;
}

void sceneobject_delta(SceneObject *object, Mat4 *delta) {
    object->delta = delta;
}

void sceneobject_free(SceneObject *object) {
    free(object);
}

/*
    Scene
*/

Scene *scene_create(Camera *camera, int screen_width, int screen_height) {
    Scene *scene = (Scene *)malloc(sizeof(Scene));

    scene->max_scene_objects = INITIAL_SCENE_OBJECTS;
    scene->objects = (SceneObject **)malloc(sizeof(SceneObject *) * INITIAL_SCENE_OBJECTS);
    scene->render_target = rendertarget_create(screen_width, screen_height);
    scene->camera = camera;
    scene->num_objects = 0;

    return scene;
}

static void resize(Scene *scene) {
    scene->max_scene_objects *= 2;
    scene->objects = (SceneObject **)realloc(scene->objects,
                                             sizeof(SceneObject *) * scene->max_scene_objects);
}

void scene_add_sceneobject(Scene *scene, SceneObject *object) {
    if (scene->num_objects + 1 == scene->max_scene_objects)
        resize(scene);

    scene->objects[scene->num_objects++] = object;
}

void scene_camera(Scene *scene, Camera *camera) {
    scene->camera = camera;
}

void scene_add_rendertarget(Scene *scene, RenderTarget *render_target) {
    scene->render_target = render_target;
}

static void render_text(SDL_Renderer *renderer, TTF_Font *font, const char *text, int x, int y, SDL_Color color) {
    SDL_Surface *surface = TTF_RenderText_Solid(font, text, color);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect rect = {x, y, surface->w, surface->h};
    SDL_RenderCopy(renderer, texture, NULL, &rect);
    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
}

void scene_render(Scene *scene, const int FPS, const int DEBUG_MODE) {
    const int SCREEN_WIDTH = scene->render_target->width;
    const int SCREEN_HEIGHT = scene->render_target->height;

    // SDL init
    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();

    SDL_Window *window = SDL_CreateWindow(
        "Renderer",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH, SCREEN_HEIGHT,
        SDL_WINDOW_SHOWN);

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    TTF_Font *font = TTF_OpenFont("./assets/fonts/Ubuntu-Regular.ttf", 24);
    if (!font) {
        printf("Font load failed: %s\n", TTF_GetError());
        SDL_Quit();
        return;
    }

    // Setup projection (could move to Scene struct if camera changes)
    float fov = degrees_to_radians(45.0f);
    float aspect = (float)SCREEN_WIDTH / (float)SCREEN_HEIGHT;
    Mat4 projection = mat4_perspective(fov, aspect, 0.1f, 1000.0f);

    SDL_Color text_color = {255, 255, 255, 255};
    int running = 1;
    SDL_Event event;

    uint32_t frame_count = 0;
    uint32_t last_time = SDL_GetTicks();
    float fps_value = 0.0f;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }

        // Clear and render
        rendertarget_clear(scene->render_target, COLOR_BLACK);

        // Render all objects
        for (int i = 0; i < scene->num_objects; i++) {
            SceneObject *obj = scene->objects[i];

            // Apply delta transform each frame
            *obj->initial = mat4_multiply_mat4(obj->initial, obj->delta);

            render_mesh(scene->render_target, obj->mesh, obj->texture, scene->camera, *obj->initial, projection);
        }

        // Copy to SDL texture
        SDL_Texture *texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888,
                                                 SDL_TEXTUREACCESS_STATIC,
                                                 SCREEN_WIDTH, SCREEN_HEIGHT);
        SDL_UpdateTexture(texture, NULL, scene->render_target->color_buffer,
                          SCREEN_WIDTH * sizeof(uint32_t));
        SDL_RenderCopy(renderer, texture, NULL, NULL);

        // FPS counter
        frame_count++;
        uint32_t current_time = SDL_GetTicks();
        if (current_time - last_time >= 1000) {
            fps_value = (float)frame_count * 1000.0f / (current_time - last_time);
            last_time = current_time;
            frame_count = 0;
        }

        // Debug text
        if (DEBUG_MODE) {
            char fps_text[64];
            snprintf(fps_text, sizeof(fps_text), "FPS: %.1f", fps_value);
            render_text(renderer, font, fps_text, 10, SCREEN_HEIGHT - 60, text_color);

            char res_text[64];
            snprintf(res_text, sizeof(res_text), "Resolution: %dx%d", SCREEN_WIDTH, SCREEN_HEIGHT);
            render_text(renderer, font, res_text, 10, SCREEN_HEIGHT - 30, text_color);

            char obj_text[64];
            snprintf(obj_text, sizeof(obj_text), "Objects: %d", scene->num_objects);
            render_text(renderer, font, obj_text, 10, SCREEN_HEIGHT - 90, text_color);
        }

        SDL_RenderPresent(renderer);
        SDL_DestroyTexture(texture);
        SDL_Delay(16);
    }

    // Cleanup
    TTF_CloseFont(font);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();
}
