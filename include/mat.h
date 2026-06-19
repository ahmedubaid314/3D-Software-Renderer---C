#ifndef MAT_H
#define MAT_H

#include "vec.h"
#include <math.h>

// Matrix 4x4 - 64 Bytes
typedef struct {
    float m[4][4];
} Mat4;

// Returns the 4x4 Identity Matrix
static inline Mat4 mat4_get_identity() {
    return (Mat4){
        {{1, 0, 0, 0},
         {0, 1, 0, 0},
         {0, 0, 1, 0},
         {0, 0, 0, 1}}};
}

// Returns product of 2 Mat4 Matrices in result parameter
Mat4 mat4_multiply_mat4(const Mat4 *m1, const Mat4 *m2);

// Returns sum of 2 Mat4 Matrices in result parameter
void mat4_add(const Mat4 *m1, const Mat4 *m2, Mat4 *result);

// Returns difference of 2 Mat4 Matrices in result parameter
void mat4_sub(const Mat4 *m1, const Mat4 *m2, Mat4 *result);

// Returns a Mat4 times Vec4f
static inline Vec4f mat4_multiply_vec4(const Mat4 *m1, Vec4f v1) {
    return (Vec4f){
        (m1->m[0][0] * v1.x) + (m1->m[0][1] * v1.y) + (m1->m[0][2] * v1.z) + (m1->m[0][3] * v1.w),
        (m1->m[1][0] * v1.x) + (m1->m[1][1] * v1.y) + (m1->m[1][2] * v1.z) + (m1->m[1][3] * v1.w),
        (m1->m[2][0] * v1.x) + (m1->m[2][1] * v1.y) + (m1->m[2][2] * v1.z) + (m1->m[2][3] * v1.w),
        (m1->m[3][0] * v1.x) + (m1->m[3][1] * v1.y) + (m1->m[3][2] * v1.z) + (m1->m[3][3] * v1.w)};
}

// Returns a Mat4 times Vec3f in Vec4f (Homogenous Coordinates) - W = 1
static inline Vec4f mat4_multiply_vec3(const Mat4 *m1, Vec3f v1) {
    return mat4_multiply_vec4(m1, (Vec4f){v1.x, v1.y, v1.z, 1});
}

// Returns the transpose of a matrix
static inline Mat4 mat4_transpose(const Mat4 *m1) {
    return (Mat4){
        {{m1->m[0][0], m1->m[1][0], m1->m[2][0], m1->m[3][0]},
         {m1->m[0][1], m1->m[1][1], m1->m[2][1], m1->m[3][1]},
         {m1->m[0][2], m1->m[1][2], m1->m[2][2], m1->m[3][2]},
         {m1->m[0][3], m1->m[1][3], m1->m[2][3], m1->m[3][3]}}};
}

// Returns the Translation Matrix for translation of (x, y, z)
static inline Mat4 mat4_translation_matrix(float x, float y, float z) {

    return (Mat4){
        {{1, 0, 0, x},
         {0, 1, 0, y},
         {0, 0, 1, z},
         {0, 0, 0, 1}}};
}

#define PI 3.14159265358979323846

// Convert Degrees to Radians
static inline float degrees_to_radians(float degrees) {
    return (PI / 180) * degrees;
}

// Gives a rotation matrix along x-axis
static inline Mat4 mat4_rotation_x(float radians) {
    return (Mat4){
        {{1, 0, 0, 0},
         {0, cosf(radians), -sinf(radians), 0},
         {0, sinf(radians), cosf(radians), 0},
         {0, 0, 0, 1}}};
}

// Gives a rotation matrix along y-axis
static inline Mat4 mat4_rotation_y(float radians) {
    return (Mat4){
        {{cosf(radians), 0, sinf(radians), 0},
         {0, 1, 0, 0},
         {-sinf(radians), 0, cosf(radians), 0},
         {0, 0, 0, 1}}};
}

// Gives a rotation matrix along z-axis
static inline Mat4 mat4_rotation_z(float radians) {
    return (Mat4){
        {{cosf(radians), -sinf(radians), 0, 0},
         {sinf(radians), cosf(radians), 0, 0},
         {0, 0, 1, 0},
         {0, 0, 0, 1}}};
}

// Gives a scaling matrix
static inline Mat4 mat4_scaling(float x_factor, float y_factor, float z_factor) {
    return (Mat4){
        {{x_factor, 0, 0, 0},
         {0, y_factor, 0, 0},
         {0, 0, z_factor, 0},
         {0, 0, 0, 1}}};
}

/*
  Returns a Perspective Projection Matrix
  - FOV: Field of View
  - Aspect Ratio: SCREEN_WIDTH / SCREEN_HEIGHT
  - Near: Distance to near clipping plane
  - Far: Distance to far clipping plane
*/
static inline Mat4 mat4_perspective(float fov, float aspect_ratio, float near, float far) {
    float f = 1.0f / tanf(fov / 2.0f);
    float nf = 1.0f / (near - far);

    return (Mat4){
        {{f / aspect_ratio, 0, 0, 0},
         {0, f, 0, 0},
         {0, 0, -1, 0},

         {0, 0, (far + near) * nf, (2 * far * near) * nf}}};
}
/*
  Returns a View Matrix
  - Position: Camera Location in World Space
  - Forward: Direction Camera is Looking (Unit Vector)
  - Up: Up Direction for camera
*/
static inline Mat4 mat4_view(Vec3f position, Vec3f forward, Vec3f up) {
    Vec3f right = vec3f_crossprod(forward, up);
    right = vec3f_normalize(right);

    up = vec3f_crossprod(right, forward);
    up = vec3f_normalize(up);

    Vec3f neg_forward = vec3f_scale(forward, -1.0f);

    Mat4 result = {
        {{right.x, right.y, right.z, -vec3f_dotprod(right, position)},
         {up.x, up.y, up.z, -vec3f_dotprod(up, position)},
         {neg_forward.x, neg_forward.y, neg_forward.z, -vec3f_dotprod(neg_forward, position)},
         {0, 0, 0, 1}}};

    return result;
}

// Applies the provided transform to the base matrix - Use to chain transforms together for scene objects
static inline void mat4_apply(Mat4 *base, const Mat4 *transform) {
    *base = mat4_multiply_mat4(base, transform);
}

#endif
