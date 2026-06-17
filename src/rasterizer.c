#include "../include/rasterizer.h"

void rasterize_triangle(RenderTarget *target, Vec2f vA, Vec2f vB, Vec2f vC) {

    int MIN_X = floorf(fmin(fmin(vA.x, vB.x), vC.x)); // returns minimum x
    int MIN_Y = floorf(fmin(fmin(vA.y, vB.y), vC.y)); // returns minimum y

    int MAX_X = floorf(fmax(fmax(vA.x, vB.x), vC.x)); // returns maximum x
    int MAX_Y = floorf(fmax(fmax(vA.y, vB.y), vC.y)); // returns maximum y

    MIN_X = fmax(0, MIN_X);
    MAX_X = fmin(target->width, MAX_X);
    MIN_Y = fmax(0, MIN_Y);
    MAX_Y = fmin(target->height, MAX_Y);

    for (int x_c = MIN_X; x_c < MAX_X; x_c++) {
        for (int y_c = MIN_Y; y_c < MAX_Y; y_c++) {
            Vec2f vP = {x_c + 0.5f, y_c + 0.5f};

            float w1 = baycentric_compute_w1(vA, vB, vC, vP);
            float w2 = baycentric_compute_w2(vA, vB, vC, vP, w1);

            if (w1 >= 0 && w2 >= 0 && (w1 + w2) <= 1) {
                // P is inside Triangle

                target->color_buffer[y_c * target->width + x_c] = COLOR_RED;
            }
        }
    }
}
