#ifndef RENDER_H
#define RENDER_H

#include "camera.h"
#include "mesh.h"
#include "rasterizer.h"
#include "render_target.h"
#include "texture.h"
#include <stdlib.h>

// Creates a Render Target with Height and Width. Initial Color Buffer is Black
RenderTarget *rendertarget_create(int width, int height);

// Clears the color buffer with new color
void rendertarget_clear(RenderTarget *target, uint32_t color);

// Renders a Mesh onto the Render Target with Settings (Camera, Model Transform, Projection)
void render_mesh(RenderTarget *target, Mesh *mesh, Texture *texture, Camera *camera, Mat4 model_transform, Mat4 projection_matrix);

// Frees the memory for a render target and sets pointer to NULL
void rendertarget_free(RenderTarget *target);

#endif
