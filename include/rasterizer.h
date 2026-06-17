#ifndef RASTERIZER_H
#define RASTERIZER_H

#include "render_target.h"
#include "vec.h"

// Rasterizes a Triangle onto the color buffer - Using Baycentric Coordinates
void rasterize_triangle(RenderTarget *target, Vec2f vA, Vec2f vB, Vec2f vC);

// Computes Weight w1 for our Baycentric Coordinate
static inline float baycentric_compute_w1(Vec2f vA, Vec2f vB, Vec2f vC, Vec2f vP) {
    return (vA.x * (vC.x - vA.y) + (vP.y - vA.y) * (vC.x - vA.x) - vP.x * (vC.y - vA.y)) / ((vB.y - vA.y) * (vC.x - vA.x) - (vB.x - vA.x) * (vC.y - vA.y));
}

// Computes Weight w2 for our Baycentric Coordinate
static inline float baycentric_compute_w2(Vec2f vA, Vec2f vB, Vec2f vC, Vec2f vP, float w1) {
    return (vP.y - vA.y - w1 * (vB.y - vA.y)) / (vC.y - vA.y);
}

#endif
