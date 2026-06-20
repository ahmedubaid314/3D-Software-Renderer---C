#ifndef RASTERIZER_H
#define RASTERIZER_H

#include "camera.h"
#include "mesh.h"
#include "render_target.h"
#include "texture.h"
#include "vec.h"

// Rasterizes a Triangle onto the color buffer - Using Baycentric Coordinates
void rasterize_triangle(RenderTarget *target, ProjectedVertex vA, ProjectedVertex vB, ProjectedVertex vC, Texture *texture, TextureCoordinate t0, TextureCoordinate t1, TextureCoordinate t2, uint32_t color);

// Magic Cramers Method - https://gamedev.stackexchange.com/questions/23743/whats-the-most-efficient-way-to-find-barycentric-coordinates
static inline void baycentric_compute_weights(Vec2f p, Vec2f a, Vec2f b, Vec2f c, float *w0, float *w1, float *w2) {
    Vec2f v0 = vec2f_sub(b, a);
    Vec2f v1 = vec2f_sub(c, a);
    Vec2f v2 = vec2f_sub(p, a);

    float d00 = vec2f_dotprod(v0, v0);
    float d01 = vec2f_dotprod(v0, v1);
    float d11 = vec2f_dotprod(v1, v1);
    float d20 = vec2f_dotprod(v2, v0);
    float d21 = vec2f_dotprod(v2, v1);

    float denom = d00 * d11 - d01 * d01;

    *w1 = (d11 * d20 - d01 * d21) / denom;
    *w2 = (d00 * d21 - d01 * d20) / denom;
    *w0 = 1.0f - *w1 - *w2;
}

static inline float edge_function(Vec2f a, Vec2f b, Vec2f p) {
    return (p.x - a.x) * (b.y - a.y) - (p.y - a.y) * (b.x - a.x);
}

#endif
