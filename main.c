#include "include/camera.h"
#include <stdio.h>

int main() {
    // Camera setup
    Camera camera = {
        .position = {0, 0, 5},
        .forward = {0, 0, -1},
        .up = {0, 1, 0}};

    // Model matrix (identity, cube at origin)
    Mat4 model = mat4_get_identity();

    // Perspective projection
    float fov = degrees_to_radians(45.0f);
    float aspect = 1920.0f / 1080.0f;
    Mat4 projection = mat4_perspective(fov, aspect, 0.1f, 1000.0f);

    // Cube corners
    Vec3f corners[8] = {
        {-1, -1, -1},
        {1, -1, -1},
        {1, 1, -1},
        {-1, 1, -1},
        {-1, -1, 1},
        {1, -1, 1},
        {1, 1, 1},
        {-1, 1, 1}};

    // Project each corner
    for (int i = 0; i < 8; i++) {
        Vec2f screen = project3D(corners[i], &camera, model, projection, 1920.0f, 1080.0f);
        printf("Corner %d: (%.2f, %.2f)\n", i, screen.x, screen.y);
    }

    return 0;
}
