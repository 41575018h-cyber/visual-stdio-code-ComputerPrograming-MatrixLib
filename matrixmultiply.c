#include "matrix.h"
#include <stdio.h>
#include <stdlib.h>

float* matrixMultiply3x3(float* A, float* B, int rowsA, int colsA, int colsB)
{
    
    //   配置結果矩陣 C 的記憶體。
    //   C 的大小為 rowsA × colsB，
    //   每個元素是 float，所以要乘上 sizeof(float)。
    //   先將 rowsA 轉成 size_t，避免整數乘法在配置前就發生溢位。
     
    float* C = (float*)malloc((size_t)rowsA * (size_t)colsB * sizeof(float));

    // 記憶體不足或配置失敗時，直接回傳 NULL
    if (C == NULL) {
        return NULL;
    }

    // 逐一計算 C 的每一個元素
    for (int i = 0; i < rowsA; i++)
    {
        // j 代表 C 的行，也代表 B 的行
        for (int j = 0; j < colsB; j++)
        {
            
            //先把 C[i][j] 初始化為 0，
            //後面才能用 += 累加每個乘積。

            C[i * colsB + j] = 0.0f;

            
            //   k 代表 A 的行，也代表 B 的列。
            //   A[i][k]：A 的第 i 列、第 k 行
            //   B[k][j]：B 的第 k 列、第 j 行
            //  
            //   將這兩個元素相乘後，累加到 C[i][j]。
            //  
            for (int k = 0; k < colsA; k++)
            {
                C[i * colsB + j] += A[i * colsA + k] * B[k * colsB + j];
            }
        }
    }

    // 回傳結果矩陣，呼叫端負責釋放
    return C;
}