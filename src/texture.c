#include "../include/texture.h"
#include <stdint.h>

#define STB_IMAGE_IMPLEMENTATION
#include "../external/stb/stb_image.h"

Texture *texture_load(const char *path) {

    int width, height;
    unsigned char *pixels = stbi_load(path, &width, &height, NULL, STBI_rgb_alpha);

    if (pixels == NULL) {
        printf("Failed to load texture: %s\n", stbi_failure_reason());
        return NULL;
    }

    Texture *texture = (Texture *)malloc(sizeof(Texture));
    texture->data = (uint32_t *)malloc(sizeof(uint32_t) * width * height);
    texture->width = width;
    texture->height = height;

    // Pack texture into 32bit
    for (size_t i = 0; i < (size_t)(width * height); i++) {
        uint8_t r = pixels[i * 4 + 0];
        uint8_t g = pixels[i * 4 + 1];
        uint8_t b = pixels[i * 4 + 2];
        uint8_t a = pixels[i * 4 + 3];

        texture->data[i] = (r << 24) | (g << 16) | (b << 8) | a;
    }

    stbi_image_free(pixels);

    return texture;
}

void texture_free(Texture *texture) {
    if (texture == NULL) {
        printf("Texture Memory has already been freed\n");
    }

    free(texture->data);
    free(texture);
}
