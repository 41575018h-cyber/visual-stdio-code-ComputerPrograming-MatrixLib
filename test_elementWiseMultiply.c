
#include <stdio.h>
#include <stdlib.h>
#include "matrix.h"

// 測試矩陣逐元素相乘及維度檢查
void testElementWiseMultiply(float* A, float* B,
                             int rowsA, int colsA,
                             int rowsB, int colsB)
{
    // 判斷兩個矩陣的維度是否相同
    if (rowsA != rowsB || colsA != colsB)
    {
        printf("Error: Matrix dimensions do not match.\n");
        return;
    }

    // 呼叫逐元素相乘函式
    float* C = elementWiseMultiply(A, B, rowsA, colsA);

    // 檢查運算是否成功
    if (C == NULL)
    {
        printf("Element-wise multiplication failed.\n");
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

int test_elementWiseMultiply(void)
{
    // 測試一：正數矩陣
    float A[] = {1, 2, 3, 4};
    float B[] = {5, 6, 7, 8};

    printf("Test 1: Positive numbers\n");
    testElementWiseMultiply(A, B, 2, 2, 2, 2);

    // 測試二：正數、負數及零
    float D[] = {-1, 0, 3, -4};
    float E[] = {2, 5, -2, -3};

    printf("\nTest 2: Positive, negative and zero\n");
    testElementWiseMultiply(D, E, 2, 2, 2, 2);

    // 測試三：2x3 矩陣
    float F[] = {1, 2, 3, 4, 5, 6};
    float G[] = {2, 3, 4, 5, 6, 7};

    printf("\nTest 3: 2x3 matrices\n");
    testElementWiseMultiply(F, G, 2, 3, 2, 3);

    // 測試四：維度不同的矩陣
    printf("\nTest 4: Different dimensions\n");
    testElementWiseMultiply(A, F, 2, 2, 2, 3);

    return 0;
}
