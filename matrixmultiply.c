#include "matrix.h"
#include <stdio.h>
#include <stdlib.h>
float* matrixMultiply3x3(float* A, float* B, int rowsA, int colsA, int colsB)
{
    static float C[9];
    if (!A || !B || rowsA != 3 || colsA != 3 || colsB != 3)
        return NULL;
    for (int i = 0; i < rowsA; i++)
    {
        for (int j = 0; j < colsB; j++)
        {
            C[i * colsB + j] = 0.0f;
            for (int k = 0; k < colsA; k++)
            {
                C[i * colsB + j] += A[i * colsA + k] * B[k * colsB + j];
            }
        }
    }
    return C;
}
