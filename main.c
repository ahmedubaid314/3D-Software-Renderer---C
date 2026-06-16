#include "include/vec.h"
#include <stdio.h>

int main() {
    Vec3f v1 = vec3f_create(1, 0, 0);
    Vec3f v2 = vec3f_create(0, 1, 0);

    Vec3f cross = vec3f_crossprod(v1, v2);
    printf("Cross product: (%f, %f, %f)\n", cross.x, cross.y, cross.z); // Should be (0, 0, 1)

    Vec3f normalized = vec3f_normalize(v1);
    printf("Normalized: (%f, %f, %f)\n", normalized.x, normalized.y, normalized.z); // Should be (1, 0, 0)

    float dot = vec3f_dotprod(v1, v2);
    printf("Dot product: %f\n", dot); // Should be 0

    return 0;
}
