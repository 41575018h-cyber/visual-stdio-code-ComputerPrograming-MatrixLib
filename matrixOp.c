#include"matrixOp.h"
#include<stdio.h>

float*transpose(float* A, int rows, int cols)
{
    float* result = (float*)malloc(sizeof(float) * rows * cols);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            result[j * rows + i] = A[i * cols + j];
        }
    }
    return result;
}


float*invMatrix3x3(float* A, int rows, int cols)
{
    float* adj = adjoint(A, rows, cols);
    float det = determinant3x3(A)[0];
    if (det == 0)
    {
        printf("Matrix is singular and cannot be inverted.\n");
        return NULL;
    }
    float* inv = (float*)malloc(sizeof(float) * rows * cols);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            inv[i * cols + j] = adj[i * cols + j] / det;
        }
    }
    free(adj);
    return inv;
}

