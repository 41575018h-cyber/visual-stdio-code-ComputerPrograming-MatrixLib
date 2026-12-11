
#include <stdlib.h>
#include "matrix.h"

// 矩陣逐元素相乘
// 呼叫前須確認 A 和 B 的維度相同
float* elementWiseMultiply(float* A, float* B, int rows, int cols)
{
    // 檢查指標及矩陣維度是否合法
    if (A == NULL || B == NULL || rows <= 0 || cols <= 0)
        return NULL;

    // 動態配置結果矩陣的記憶體
    float* C = malloc(rows * cols * sizeof(float));

    // 檢查記憶體是否配置成功
    if (C == NULL)
        return NULL;

    // 將兩個矩陣相同位置的元素相乘
    for (int i = 0; i < rows * cols; i++)
    {
        C[i] = A[i] * B[i];
    }

    // 回傳結果矩陣
    return C;
}
