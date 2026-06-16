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
static inline float vec2f_magnitude_square(Vec2f v1) {
    return vec2f_dotprod(v1, v1);
}

// Returns Normalized Vector of a Vector2f
static inline Vec2f vec2f_normalize(Vec2f v1) {
    float mag = vec2f_magnitude(v1);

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
    return (Vec3f){
        v1.x / mag, v1.y / mag, v1.z / mag};
}

// Returns Scaled Vector3f
static inline Vec3f vec3f_scale(Vec3f v1, float scalar) {
    return (Vec3f){
        v1.x * scalar, v1.y * scalar, v1.z * scalar};
}

#endif
