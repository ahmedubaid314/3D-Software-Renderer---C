#include "../include/rasterizer.h"
#include <stdio.h>

void rasterize_triangle(RenderTarget *target, ProjectedVertex vA, ProjectedVertex vB, ProjectedVertex vC, uint32_t color) {

    float area = edge_function(vA.vertex, vB.vertex, vC.vertex);
    printf("A (%f, %f), B (%f, %f), C (%f, %f) Area = %f\n", vA.vertex.x, vA.vertex.y, vB.vertex.x, vB.vertex.y, vC.vertex.x, vC.vertex.y, area);

    if (edge_function(vA.vertex, vB.vertex, vC.vertex) < 0)
        return;

    int MIN_X = floorf(fmin(fmin(vA.vertex.x, vB.vertex.x), vC.vertex.x)); // returns minimum x
    int MIN_Y = floorf(fmin(fmin(vA.vertex.y, vB.vertex.y), vC.vertex.y)); // returns minimum y

    int MAX_X = floorf(fmax(fmax(vA.vertex.x, vB.vertex.x), vC.vertex.x)); // returns maximum x
    int MAX_Y = floorf(fmax(fmax(vA.vertex.y, vB.vertex.y), vC.vertex.y)); // returns maximum y

    MIN_X = fmax(0, MIN_X);
    MAX_X = fmin(target->width, MAX_X);
    MIN_Y = fmax(0, MIN_Y);
    MAX_Y = fmin(target->height, MAX_Y);

    for (int x_c = MIN_X; x_c < MAX_X; x_c++) {
        for (int y_c = MIN_Y; y_c < MAX_Y; y_c++) {
            Vec2f vP = {x_c + 0.5f, y_c + 0.5f};

            float w0, w1, w2;

            baycentric_compute_weights(vP, vA.vertex, vB.vertex, vC.vertex, &w0, &w1, &w2);

            if (w1 >= 0 && w2 >= 0 && w0 >= 0) {
                // P is inside Triangle

                float correction = w0 / vA.clip_w + w1 / vB.clip_w + w2 / vC.clip_w;

                float cw0 = (w0 / vA.clip_w) / correction;
                float cw1 = (w1 / vB.clip_w) / correction;
                float cw2 = (w2 / vC.clip_w) / correction;

                float pixel_depth = cw0 * vA.depth + cw1 * vB.depth + cw2 * vC.depth;

                if (pixel_depth < target->depth_buffer[y_c * target->width + x_c]) {
                    target->color_buffer[y_c * target->width + x_c] = color;
                    target->depth_buffer[y_c * target->width + x_c] = pixel_depth;
                }
            }
        }
    }
}
