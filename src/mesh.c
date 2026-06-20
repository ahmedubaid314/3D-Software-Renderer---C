#include "../include/mesh.h"
#include <stdio.h>

Mesh *mesh_load_OBJ(const char *path) {

    FILE *f = fopen(path, "r");

    if (f == NULL) {
        printf("[OBJ FILE] File could not be opened\n");
        return NULL;
    }

    Mesh *mesh = (Mesh *)malloc(sizeof(Mesh));

    mesh->num_triangles = 0;
    mesh->num_vertices = 0;
    mesh->num_texture_points = 0;

    char line[256];
    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "v ", 2) == 0)
            mesh->num_vertices++;

        else if (strncmp(line, "vt ", 3) == 0)
            mesh->num_texture_points++;

        else if (strncmp(line, "f ", 2) == 0) {

            int count = 0;
            char *token = strtok(line, " \t\n");

            while ((token = strtok(NULL, " \t\n")) != NULL) {
                count++;
            }

            if (count == 4) {
                // Quad
                mesh->num_triangles += 2;
            } else if (count == 3) {
                // Triangle

                mesh->num_triangles++;
            }
        }
    }

    mesh->vertices = (Position *)malloc(sizeof(Position) * mesh->num_vertices);
    mesh->texture_points = (TextureCoordinate *)malloc(sizeof(TextureCoordinate) * mesh->num_texture_points);
    mesh->triangles = (Triangle *)malloc(sizeof(Triangle) * mesh->num_triangles);

    rewind(f);

    int i_vertex = 0, i_triangle = 0, i_texture = 0;

    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "v ", 2) == 0) {
            sscanf(line, "v %f %f %f", &mesh->vertices[i_vertex].x, &mesh->vertices[i_vertex].y, &mesh->vertices[i_vertex].z);
            i_vertex++;

        } else if (strncmp(line, "vt ", 3) == 0) {
            sscanf(line, "vt %f %f", &mesh->texture_points[i_texture].x, &mesh->texture_points[i_texture].y);
            i_texture++;
        }

        else if (strncmp(line, "f ", 2) == 0) {
            char line_copy[256];
            strcpy(line_copy, line);

            int count = 0;
            char *token = strtok(line, " ");
            token = strtok(NULL, " ");

            int face_count = 0;
            int face_v[4], face_t[4];
            while (token != NULL) {
                sscanf(token, "%d/%d", &face_v[face_count], &face_t[face_count]);
                face_count++;
                token = strtok(NULL, " ");
            }

            if (face_count == 3) {
                // Triangle
                mesh->triangles[i_triangle].v0 = face_v[0] - 1;
                mesh->triangles[i_triangle].v1 = face_v[1] - 1;
                mesh->triangles[i_triangle].v2 = face_v[2] - 1;

                mesh->triangles[i_triangle].t0 = face_t[0] - 1;
                mesh->triangles[i_triangle].t1 = face_t[1] - 1;
                mesh->triangles[i_triangle].t2 = face_t[2] - 1;

                i_triangle++;

            } else if (face_count == 4) {
                // Texture

                mesh->triangles[i_triangle].v0 = face_v[0] - 1;
                mesh->triangles[i_triangle].v1 = face_v[1] - 1;
                mesh->triangles[i_triangle].v2 = face_v[2] - 1;

                mesh->triangles[i_triangle].t0 = face_t[0] - 1;
                mesh->triangles[i_triangle].t1 = face_t[1] - 1;
                mesh->triangles[i_triangle].t2 = face_t[2] - 1;

                i_triangle++;

                mesh->triangles[i_triangle].v0 = face_v[0] - 1;
                mesh->triangles[i_triangle].v1 = face_v[2] - 1;
                mesh->triangles[i_triangle].v2 = face_v[3] - 1;

                mesh->triangles[i_triangle].t0 = face_t[0] - 1;
                mesh->triangles[i_triangle].t1 = face_t[2] - 1;
                mesh->triangles[i_triangle].t2 = face_t[3] - 1;

                i_triangle++;
            }
        }
    }

    fclose(f);

    return mesh;
}

void mesh_free(Mesh *mesh) {

    if (!mesh) {
        printf("[MESH] Mesh Memory has already been freed\n");
        return;
    }

    free(mesh->triangles);
    free(mesh->vertices);
    free(mesh->texture_points);
    free(mesh);
    mesh = NULL;
}
