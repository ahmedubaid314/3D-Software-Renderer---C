#ifndef RENDER_TARGET_H
#define RENDER_TARGET_H

#include <float.h>
#include <stdint.h>

// Output Surface of Renderer
typedef struct {
    int width;
    int height;
    uint32_t *color_buffer;
    float *depth_buffer;

} RenderTarget;

#define COLOR_BLACK 0x000000FF
#define COLOR_WHITE 0xFFFFFFFF
#define COLOR_RED 0xFF0000FF
#define COLOR_GREEN 0x00FF00FF
#define COLOR_BLUE 0x0000FFFF
#define COLOR_YELLOW 0xFFFF00FF
#define COLOR_GRAY 0x808080FF
#define COLOR_CYAN 0x00FFFFFF
#define COLOR_MAGENTA 0xFF00FFFF
#define COLOR_ORANGE 0xFFA500FF

#endif
