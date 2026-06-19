#include "../include/mesh.h"

Mesh *mesh_load_OBJ(const char *path) {

    FILE *f = fopen(path, "r");

    if (f == NULL) {
        printf("[OBJ FILE] File could not be opened\n");
        return NULL;
    }

    Mesh *mesh = (Mesh *)malloc(sizeof(Mesh));

    mesh->num_triangles = 0;
    mesh->num_vertices = 0;

    char line[256];
    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "v ", 2) == 0)
            mesh->num_vertices++;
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
    mesh->triangles = (Triangle *)malloc(sizeof(Triangle) * mesh->num_triangles);

    rewind(f);

    int i_vertex = 0, i_triangle = 0;

    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "v ", 2) == 0) {
            sscanf(line, "v %f %f %f", &mesh->vertices[i_vertex].x, &mesh->vertices[i_vertex].y, &mesh->vertices[i_vertex].z);
            i_vertex++;

        } else if (strncmp(line, "f ", 2) == 0) {
            char line_copy[256];
            strcpy(line_copy, line);

            int count = 0;
            char *token = strtok(line, " \t\n");

            while ((token = strtok(NULL, " \t\n")) != NULL) {
                count++;
            }

            if (count == 4) {
                // Quad
                int values[4];
                sscanf(line_copy, "f %d %d %d %d", &values[0], &values[1], &values[2], &values[3]);

                // 1 2 3
                mesh->triangles[i_triangle].v0 = values[0] - 1;
                mesh->triangles[i_triangle].v1 = values[1] - 1;
                mesh->triangles[i_triangle].v2 = values[2] - 1;

                i_triangle++;

                mesh->triangles[i_triangle].v0 = values[0] - 1;
                mesh->triangles[i_triangle].v1 = values[2] - 1;
                mesh->triangles[i_triangle].v2 = values[3] - 1;

                // mesh->triangles[i_triangle].v0 = values[2] - 1;
                // mesh->triangles[i_triangle].v1 = values[3] - 1;
                // mesh->triangles[i_triangle].v2 = values[0] - 1;
                //
                i_triangle++;

            } else if (count == 3) {
                // Triangle

                sscanf(line_copy, "f %d %d %d", &mesh->triangles[i_triangle].v0, &mesh->triangles[i_triangle].v1, &mesh->triangles[i_triangle].v2);

                mesh->triangles[i_triangle].v0--;
                mesh->triangles[i_triangle].v1--;
                mesh->triangles[i_triangle].v2--;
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

    free(mesh);
    mesh = NULL;
}
