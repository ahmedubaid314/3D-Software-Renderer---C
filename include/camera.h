#ifndef CAMERA_H
#define CAMERA_H

#include "../include/mat.h"
#include "vec.h"

typedef struct {
    Vec3f position;
    Vec3f forward;
    Vec3f up;
} Camera;

typedef struct {
    Vec2f vertex;
    Vec2f texture_coordinate;
    float depth;
    float clip_w;
} ProjectedVertex;

// Builds the View Matrix for given camera settings
Mat4 camera_get_view_matrix(Camera *camera);

// Projects 3d point onto 2d view screen
ProjectedVertex project3D(Vec3f vertex, Camera *camera, Mat4 model, Mat4 projection, float width, float height);

#endif
