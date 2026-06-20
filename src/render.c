#include "../include/render.h"

RenderTarget *rendertarget_create(int width, int height) {
    RenderTarget *target = (RenderTarget *)malloc(sizeof(RenderTarget));

    target->height = height;
    target->width = width;
    target->color_buffer = (uint32_t *)malloc(sizeof(uint32_t) * height * width);
    target->depth_buffer = (float *)malloc(sizeof(float) * height * width);

    rendertarget_clear(target, COLOR_BLACK);

    return target;
}

void rendertarget_clear(RenderTarget *target, uint32_t color) {

    for (int i = 0; i < target->height * target->width; i++) {
        target->color_buffer[i] = color;
        target->depth_buffer[i] = FLT_MAX;
    }
}

void render_mesh(RenderTarget *target, Mesh *mesh, Texture *texture, Camera *camera, Mat4 model_transform, Mat4 projection_matrix) {

    ProjectedVertex *screen_vertices = (ProjectedVertex *)malloc(sizeof(ProjectedVertex) * mesh->num_vertices);

    for (int i = 0; i < mesh->num_vertices; i++) {
        screen_vertices[i] = project3D(mesh->vertices[i], camera, model_transform, projection_matrix, target->width, target->height);
    }

    uint32_t colors[] = {COLOR_RED, COLOR_GREEN, COLOR_BLUE, COLOR_YELLOW, COLOR_CYAN, COLOR_ORANGE, COLOR_ORANGE};

    for (int i = 0; i < mesh->num_triangles; i++) {
        rasterize_triangle(target, screen_vertices[mesh->triangles[i].v0], screen_vertices[mesh->triangles[i].v1], screen_vertices[mesh->triangles[i].v2], texture, mesh->texture_points[mesh->triangles[i].t0], mesh->texture_points[mesh->triangles[i].t1], mesh->texture_points[mesh->triangles[i].t2], colors[i % 6]);
    }
}

void rendertarget_free(RenderTarget *target) {
    if (!target) {
        printf("[RENDER TARGET] Render Target Memory has already been freed\n");
        return;
    }

    free(target->color_buffer);
    free(target->depth_buffer);
    free(target);
    target = NULL;
}
