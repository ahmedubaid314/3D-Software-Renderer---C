#ifndef MESH_H
#define MESH_H

#include "../include/vec.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Represents a Triangle Primitive - Stores 3 Indices of Vertex Array and Texture Point Array
typedef struct {
    int v0, v1, v2;
    int t0, t1, t2;
} Triangle;

// Alias of Vec3f
typedef Vec3f Position;

// Texture Coordinates - (u, v) - Alias of Vec2f
typedef Vec2f TextureCoordinate;

// Stores mesh geometry data
typedef struct {

    Position *vertices;
    TextureCoordinate *texture_points;

    Triangle *triangles;

    int num_vertices;
    int num_triangles;
    int num_texture_points;

} Mesh;

// Returns a Heap Allocated Mesh from a OBJ File. Caller's Responsibility to Free Memory
Mesh *mesh_load_OBJ(const char *path);

// Properly Frees a mesh
void mesh_free(Mesh *mesh);

#endif
