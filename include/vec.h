#ifndef VEC_H
#define VEC_H

#include <math.h>

/*
  Vector2f Struct Definition + Vector2f Functions
*/

// 2D Vector - 8 Bytes
typedef struct {
    float x, y;
} Vec2f;

// Returns a created Vector2f
static inline Vec2f vec2f_create(float x, float y) {
    return (Vec2f){x, y};
}

// Returns Sum of two Vector2f
static inline Vec2f vec2f_add(Vec2f v1, Vec2f v2) {
    return (Vec2f){
        v1.x + v2.x,
        v1.y + v2.y};
}

// Returns Difference of two Vector2f
static inline Vec2f vec2f_sub(Vec2f v1, Vec2f v2) {
    return (Vec2f){
        v1.x - v2.x,
        v1.y - v2.y};
}

// Returns Dot Product of two Vector2f
static inline float vec2f_dotprod(Vec2f v1, Vec2f v2) {
    return (v1.x * v2.x) + (v1.y * v2.y);
}

// Returns Magnitude of a Vector2f
static inline float vec2f_magnitude(Vec2f v1) {
    return sqrtf(vec2f_dotprod(v1, v1));
}

// Returns Magnitude Square of a Vector2f
static inline float vec2f_magnitude_squared(Vec2f v1) {
    return vec2f_dotprod(v1, v1);
}

// Returns Normalized Vector of a Vector2f
static inline Vec2f vec2f_normalize(Vec2f v1) {
    float mag = vec2f_magnitude(v1);

    if (mag == 0)
        return (Vec2f){0, 0}; // Return the 0 vector

    return (Vec2f){
        v1.x / mag, v1.y / mag};
}

// Returns a scaled Vector2f
static inline Vec2f vec2f_scale(Vec2f v1, float scalar) {
    return (Vec2f){
        v1.x * scalar, v1.y * scalar};
}

/*
  Vector3f Struct Definition + Vector3f Functions
*/

// 3D Vector - 12 Bytes
typedef struct {
    float x, y, z;
} Vec3f;

// Returns a Vector3f
static inline Vec3f vec3f_create(float x, float y, float z) {
    return (Vec3f){
        x, y, z};
};

// Returns Sum of Two Vector3f
static inline Vec3f vec3f_add(Vec3f v1, Vec3f v2) {
    return (Vec3f){
        v1.x + v2.x,
        v1.y + v2.y,
        v1.z + v2.z};
}

// Returns Difference of two Vector3f
static inline Vec3f vec3f_sub(Vec3f v1, Vec3f v2) {
    return (Vec3f){
        v1.x - v2.x,
        v1.y - v2.y,
        v1.z - v2.z};
}

// Returns Dot Product of two Vector3f
static inline float vec3f_dotprod(Vec3f v1, Vec3f v2) {
    return (v1.x * v2.x) + (v1.y * v2.y) + (v1.z * v2.z);
}

// Returns Cross Product of two Vector3f
static inline Vec3f vec3f_crossprod(Vec3f v1, Vec3f v2) {
    return (Vec3f){
        (v1.y * v2.z) - (v1.z * v2.y),
        (v1.z * v2.x) - (v1.x * v2.z),
        (v1.x * v2.y) - (v1.y * v2.x)};
}

// Returns Magnitude of a Vector3f
static inline float vec3f_magnitude(Vec3f v1) {
    return sqrtf(vec3f_dotprod(v1, v1));
}

// Returns Magnitude Squared of a Vector3f
static inline float vec3f_magnitude_squared(Vec3f v1) {
    return vec3f_dotprod(v1, v1);
}

// Returns Normalized Vector of a Vector3f
static inline Vec3f vec3f_normalize(Vec3f v1) {
    float mag = vec3f_magnitude(v1);

    if (mag == 0)
        return (Vec3f){0, 0, 0}; // Return the 0 vector
    return (Vec3f){
        v1.x / mag, v1.y / mag, v1.z / mag};
}

// Returns Scaled Vector3f
static inline Vec3f vec3f_scale(Vec3f v1, float scalar) {
    return (Vec3f){
        v1.x * scalar, v1.y * scalar, v1.z * scalar};
}

/*
  Vector4f Struct Definition + Vector4f Functions
*/

/*
  4D Vectors - 12 Bytes
  Mostly Used as a Homogenous Coordinates
*/
typedef struct {
    float x, y, z, w;
} Vec4f;

// Returns a Vector4f
static inline Vec4f vec4f_create(float x, float y, float z, float w) {
    return (Vec4f){x, y, z, w};
}

// Returns Sum of two Vector4f
static inline Vec4f vec4f_add(Vec4f v1, Vec4f v2) {
    return (Vec4f){
        v1.x + v2.x,
        v1.y + v2.y,
        v1.z + v2.z,
        v1.w + v2.w};
}

// Returns Difference of two Vector4f
static inline Vec4f vec4f_sub(Vec4f v1, Vec4f v2) {
    return (Vec4f){
        v1.x + v2.x,
        v1.y + v2.y,
        v1.z + v2.z,
        v1.w + v2.w};
}

// Returns Dot Product of two Vector4f
static inline float vec4f_dotprod(Vec4f v1, Vec4f v2) {
    return (v1.x * v2.x) + (v1.y * v2.y) + (v1.z * v2.z) + (v1.w * v2.w);
}

// Returns Magnitude of a Vector4f
static inline float vec4f_magnitude(Vec4f v1) {
    return sqrtf(vec4f_dotprod(v1, v1));
}

// Returns Magnitude Squared of a Vector4f
static inline float vec4f_magnitude_squared(Vec4f v1) {
    return vec4f_dotprod(v1, v1);
}

// Returns a Normalized Vector4f
static inline Vec4f vec4f_normalize(Vec4f v1) {
    float mag = vec4f_magnitude(v1);
    if (mag == 0)
        return (Vec4f){0, 0, 0, 0}; // Returns 0 Vector
                                    //
    return (Vec4f){
        v1.x / mag, v1.y / mag, v1.z / mag, v1.w / mag};
}

// Returns a Scaled Vector4f
static inline Vec4f vec4f_scale(Vec4f v1, float scalar) {
    return (Vec4f){
        v1.x * scalar, v1.y * scalar, v1.z * scalar, v1.w * scalar};
}

// Converts a Vector4f into Vector3f by eliminating w component
static inline Vec3f vec4f_xyz(Vec4f v) {
    return (Vec3f){v.x, v.y, v.z};
}

// Converts Vector4f (Clip Space Point) into Vector3f (Normalized Device Coordinates)
static inline Vec3f vec4f_perspective_divide(Vec4f v) {
    return (Vec3f){v.x / v.w, v.y / v.w, v.z / v.w};
}

#endif
