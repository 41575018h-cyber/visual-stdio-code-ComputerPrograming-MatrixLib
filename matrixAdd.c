
#include <stdlib.h>
#include "matrix.h"

float* matrixAdd(float* A, float* B, int rows, int cols)
{
    if (A == NULL || B == NULL || rows <= 0 || cols <= 0)
        return NULL;

    float* C = malloc(rows * cols * sizeof(float));

    if (C == NULL)
        return NULL;

    for (int i = 0; i < rows * cols; i++)
    {
        C[i] = A[i] + B[i];
    }

    return C;
}
