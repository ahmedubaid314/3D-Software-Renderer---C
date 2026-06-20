#ifndef TEXTURE_H
#define TEXTURE_H

#include <stdint.h>
typedef struct {
    uint32_t *data;
    int width;
    int height;
} Texture;

// Load Texture From File - Supports PNG, TGA, and PPM
Texture *texture_load(const char *path);

// Free Texture Memory
void texture_free(Texture *texture);

#endif
