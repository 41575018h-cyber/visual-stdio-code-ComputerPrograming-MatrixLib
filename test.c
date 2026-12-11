#ifndef MATRIX_H
#define MATRIX_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#ifdef __cplusplus
extern "C" {
#endif

// 定義浮點數誤差容忍值，避免除以極小值或浮點數精度問題
#define MATRIX_EPSILON 1e-9

/**
 * 動態配置 rows x cols 的二維陣列
 */
static inline double** allocateMatrix(int rows, int cols) {
    if (rows <= 0 || cols <= 0) return NULL;

    double** mat = (double**)malloc((size_t)rows * sizeof(double*));
    if (!mat) return NULL;

    for (int i = 0; i < rows; i++) {
        mat[i] = (double*)calloc((size_t)cols, sizeof(double));
        if (!mat[i]) {
            for (int j = 0; j < i; j++) {
                free(mat[j]);
            }
            free(mat);
            return NULL;
        }
    }
    return mat;
}

/**
 * 釋放二維陣列記憶體
 */
static inline void freeMatrix(double** mat, int rows) {
    if (!mat || rows <= 0) return;
    for (int i = 0; i < rows; i++) {
        free(mat[i]);
    }
    free(mat);
}

/**
 * 列印矩陣（處理 -0.0000 顯示問題）
 */
static inline void printMatrix(double** mat, int rows, int cols) {
    if (!mat || rows <= 0 || cols <= 0) return;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            double val = (fabs(mat[i][j]) < MATRIX_EPSILON) ? 0.0 : mat[i][j];
            printf("%10.4f ", val);
        }
        printf("\n");
    }
}

/**
 * 計算反矩陣 (使用 Gauss-Jordan 消去法 + 部分選主元)
 * 回傳值: true 表示成功求得反矩陣；false 表示非方陣、記憶體不足或為奇異矩陣(無反矩陣)
 */
static inline bool invertMatrix(double** A, double** inv, int rows, int cols) {
    if (!A || !inv) {
        printf("[錯誤] 矩陣指標為空。\n");
        return false;
    }

    // 1. 判斷是否為方陣
    if (rows != cols || rows <= 0) {
        printf("[錯誤] 輸入矩陣不是方陣 (%d x %d)，無法計算反矩陣。\n", rows, cols);
        return false;
    }

    int n = rows;
    // 建立增廣矩陣 [A | I]，大小為 n x 2n
    double** aug = allocateMatrix(n, 2 * n);
    if (!aug) {
        printf("[錯誤] 記憶體配置失敗。\n");
        return false;
    }

    // 初始化增廣矩陣：左半邊為 A，右半邊為單位矩陣 I
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            aug[i][j] = A[i][j];
            aug[i][j + n] = (i == j) ? 1.0 : 0.0;
        }
    }

    // 2. Gauss-Jordan 消去法
    for (int i = 0; i < n; i++) {
        // 部分選主元 (Partial Pivoting)：尋找第 i 欄中絕對值最大的列
        int pivotRow = i;
        double maxVal = fabs(aug[i][i]);
        for (int k = i + 1; k < n; k++) {
            if (fabs(aug[k][i]) > maxVal) {
                maxVal = fabs(aug[k][i]);
                pivotRow = k;
            }
        }

        // 3. 判斷主元是否趨近於 0 (奇異矩陣檢查，避免除以零)
        if (maxVal < MATRIX_EPSILON) {
            printf("[錯誤] 此矩陣為奇異矩陣 (行列式為 0)，不存在反矩陣。\n");
            freeMatrix(aug, n);
            return false;
        }

        // 若最大主元不在目前列，則交換兩列
        if (pivotRow != i) {
            double* temp = aug[i];
            aug[i] = aug[pivotRow];
            aug[pivotRow] = temp;
        }

        // 將主元列歸一化
        double pivot = aug[i][i];
        for (int j = 0; j < 2 * n; j++) {
            aug[i][j] /= pivot;
        }

        // 消去其他列在該欄的元素
        for (int k = 0; k < n; k++) {
            if (k != i) {
                double factor = aug[k][i];
                for (int j = 0; j < 2 * n; j++) {
                    aug[k][j] -= factor * aug[i][j];
                }
            }
        }
    }

    // 4. 提取右半邊結果至 inv 矩陣
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            inv[i][j] = aug[i][j + n];
        }
    }

    freeMatrix(aug, n);
    return true;
}

/**
 * 矩陣相乘 C = A * B (皆為 n x n 方陣)
 */
static inline void multiplyMatrix(double** A, double** B, double** C, int n) {
    if (!A || !B || !C || n <= 0) return;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            C[i][j] = 0.0;
            for (int k = 0; k < n; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

/**
 * 驗證矩陣是否近似於單位矩陣 I
 */
static inline bool verifyIdentity(double** mat, int n, double tolerance) {
    if (!mat || n <= 0) return false;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            double expected = (i == j) ? 1.0 : 0.0;
            if (fabs(mat[i][j] - expected) > tolerance) {
                return false;
            }
        }
    }
    return true;
}

#ifdef __cplusplus
}
#endif

#endif // MATRIX_H