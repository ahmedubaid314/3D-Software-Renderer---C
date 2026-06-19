#include "../include/mat.h"

Mat4 mat4_multiply_mat4(const Mat4 *m1, const Mat4 *m2) {

    Mat4 result = {0};

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            result.m[i][j] = 0;
            for (int k = 0; k < 4; k++) {
                result.m[i][j] += m1->m[i][k] * m2->m[k][j];
            }
        }
    }

    return result;
}

void mat4_add(const Mat4 *m1, const Mat4 *m2, Mat4 *result) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            result->m[i][j] = m1->m[i][j] + m2->m[i][j];
        }
    }
}

void mat4_sub(const Mat4 *m1, const Mat4 *m2, Mat4 *result) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            result->m[i][j] = m1->m[i][j] - m2->m[i][j];
        }
    }
}
