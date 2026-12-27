#include <stdlib.h>
#include "matrix.h"
float* elementWiseMultiply(float* A, float* B, int rows, int cols)
{
    static float C[9];
    if (!A || !B || rows < 1 || rows > 3 || cols < 1 || cols > 3)
        return NULL;
    for (int i = 0; i < rows * cols; i++)
    {
        C[i] = A[i] * B[i];
    }
    return C;
}
