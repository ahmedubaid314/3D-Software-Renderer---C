#include "../include/camera.h"
#include <stdio.h>

Mat4 camera_get_view_matrix(Camera *camera) {
    return mat4_view(camera->position, camera->forward, camera->up);
}

/*

  Project 3D:
  - Our Vertex Points are in what is called model space. Think of it as something local to that models origin
  - We apply Model Matrix (Translations, Rotations, and Scales) to get that to world space
  - Our World Space essentially contains all our objects

  - We Then Apply a View Projection that essentially makes our camera the origin and rearranges other vertices relative to that
  - Finally our perspective projection is used to slowly get our points to our 2d screen
  - NDC coords are something we get by dividing Vector4 components by w component to get Vector3
  - NDC is in range [-1, 1] so we then need to map it to our screen dimensions e.g [0, 1920], [0, 1080]

*/

//
ProjectedVertex project3D(Vec3f vertex, Camera *camera, Mat4 model, Mat4 projection, float width, float height) {

    // Transfrom vertex from model coordinates to world coordinates
    Vec4f vertex_world = mat4_multiply_vec3(&model, vertex);

    // Apply View Matrix

    Mat4 view = camera_get_view_matrix(camera);
    Vec4f vertex_view = mat4_multiply_vec4(&view, vertex_world);

    // Apply Projection
    Vec4f vertex_projected = mat4_multiply_vec4(&projection, vertex_view);

    Vec3f vertex_ndc = vec4f_perspective_divide(vertex_projected);

    return (ProjectedVertex){
        .vertex = {
            (vertex_ndc.x + 1) * width / 2,
            (1 - vertex_ndc.y) * height / 2},
        .depth = vertex_view.z,
        .clip_w = -vertex_projected.w};
}
