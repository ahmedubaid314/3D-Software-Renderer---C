#include "../include/render.h"

RenderTarget *rendertarget_create(int width, int height) {
    RenderTarget *target = (RenderTarget *)malloc(sizeof(RenderTarget));

    target->height = height;
    target->width = width;
    target->color_buffer = (uint32_t *)malloc(sizeof(uint32_t) * height * width);

    rendertarget_clear(target, COLOR_BLACK);

    return target;
}

void rendertarget_clear(RenderTarget *target, uint32_t color) {

    for (int i = 0; i < target->height * target->width; i++) {
        target->color_buffer[i] = color;
    }
}

void render_mesh(RenderTarget *target, Mesh *mesh, Camera *camera, Mat4 model_transform, Mat4 projection_matrix) {

    Vec2f *screen_vertices = (Vec2f *)malloc(sizeof(Vec2f) * mesh->num_vertices);

    for (int i = 0; i < mesh->num_vertices; i++) {
        screen_vertices[i] = project3D(mesh->vertices[i], camera, model_transform, projection_matrix, target->width, target->height);
    }

    for (int i = 0; i < mesh->num_triangles; i++) {
        rasterize_triangle(target, screen_vertices[mesh->triangles[i].v0], screen_vertices[mesh->triangles[i].v1], screen_vertices[mesh->triangles[i].v2]);
    }
}
