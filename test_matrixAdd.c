#include <stdio.h>
#include <stdlib.h>
#include "matrix.h"

// 測試矩陣加法及維度檢查
void testMatrixAdd(float* A, float* B,
                   int rowsA, int colsA,
                   int rowsB, int colsB)
{
    // 判斷兩個矩陣的維度是否相同
    if (rowsA != rowsB || colsA != colsB)
    {
        printf("Error: Matrix dimensions do not match.\n");
        return;
    }

    // 呼叫矩陣加法函式
    float* C = matrixAdd(A, B, rowsA, colsA);

    if (C == NULL)
    {
        printf("Matrix addition failed.\n");
        return;
    }

    // 輸出結果矩陣
    for (int i = 0; i < rowsA; i++)
    {
        for (int j = 0; j < colsA; j++)
        {
            printf("%.1f ", C[i * colsA + j]);
        }
        printf("\n");
    }

    // 釋放記憶體
    /* Result belongs to the library. */
}

int test_matrixAdd(void)
{
    // 測試一：正數矩陣
    float A[] = {1, 2, 3, 4};
    float B[] = {5, 6, 7, 8};

    printf("Test 1: Positive numbers\n");
    testMatrixAdd(A, B, 2, 2, 2, 2);

    // 測試二：正數、負數及零
    float D[] = {-1, 0, 3, -4};
    float E[] = {1, -2, 0, -5};

    printf("\nTest 2: Positive, negative and zero\n");
    testMatrixAdd(D, E, 2, 2, 2, 2);

    // 測試三：矩陣維度不同
    float F[] = {1, 2, 3, 4, 5, 6};

    printf("\nTest 3: Different dimensions\n");
    testMatrixAdd(A, F, 2, 2, 2, 3);

    return 0;
}