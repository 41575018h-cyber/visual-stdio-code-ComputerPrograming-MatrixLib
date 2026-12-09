#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define EPS 1e-9 /* 浮點數精度與主元為零判斷門檻 */

/* 計算 n x n 矩陣 A 的反矩陣存入 inv；成功回傳 true，不可逆或非方陣回傳 false */
bool matrix_inverse(const double *A, int rows, int cols, double *inv) {
    /* 1. 必須是正維度方陣 */
    if (A == NULL || inv == NULL || rows <= 0 || rows != cols) {
        return false;
    }

    int n = rows;
    /* 建立增廣矩陣 [A | I]，大小為 n x (2n) */
    double *aug = (double *)malloc((size_t)n * (size_t)(2 * n) * sizeof(double));
    if (aug == NULL) {
        return false;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            aug[i * 2 * n + j] = A[i * n + j];
            aug[i * 2 * n + (n + j)] = (i == j) ? 1.0 : 0.0; /* 右側放單位矩陣 I */
        }
    }

    /* 2. Gauss-Jordan 消去法（搭配選最大主元，避免除以接近 0 的數） */
    for (int col = 0; col < n; col++) {
        /* 找目前欄位中絕對值最大的列當主元 */
        int pivot = col;
        for (int row = col + 1; row < n; row++) {
            if (fabs(aug[row * 2 * n + col]) > fabs(aug[pivot * 2 * n + col])) {
                pivot = row;
            }
        }

        /* 主元太小代表矩陣奇異（行列式趨近 0），不存在反矩陣 */
        if (fabs(aug[pivot * 2 * n + col]) < EPS) {
            free(aug);
            return false;
        }

        /* 交換列 */
        if (pivot != col) {
            for (int j = 0; j < 2 * n; j++) {
                double tmp = aug[col * 2 * n + j];
                aug[col * 2 * n + j] = aug[pivot * 2 * n + j];
                aug[pivot * 2 * n + j] = tmp;
            }
        }

        /* 主元列除以主元，讓主元變成 1 */
        double div = aug[col * 2 * n + col];
        for (int j = 0; j < 2 * n; j++) {
            aug[col * 2 * n + j] /= div;
        }

        /* 把其他列在同一欄的元素消成 0 */
        for (int row = 0; row < n; row++) {
            if (row == col) continue;
            double factor = aug[row * 2 * n + col];
            for (int j = 0; j < 2 * n; j++) {
                aug[row * 2 * n + j] -= factor * aug[col * 2 * n + j];
            }
        }
    }

    /* 取出右側的反矩陣 */
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            inv[i * n + j] = aug[i * 2 * n + (n + j)];
        }
    }

    free(aug);
    return true;
}

/* 3. 驗證 A * inv 是否近似單位矩陣 I */
bool verify_inverse(const double *A, const double *inv, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            double sum = 0.0;
            for (int k = 0; k < n; k++) {
                sum += A[i * n + k] * inv[k * n + j];
            }
            double expected = (i == j) ? 1.0 : 0.0;
            if (fabs(sum - expected) > 1e-6) {
                return false;
            }
        }
    }
    return true;
}

int main(void) {
    /* 可逆 2x2 矩陣測試 */
    double A[4] = {4, 7, 2, 6};
    double inv[4] = {0};

    if (matrix_inverse(A, 2, 2, inv)) {
        printf("反矩陣:\n[ %.4f, %.4f ]\n[ %.4f, %.4f ]\n", inv[0], inv[1], inv[2], inv[3]);
        printf("A * inv ≈ I 驗證：%s\n", verify_inverse(A, inv, 2) ? "通過" : "未通過");
    } else {
        printf("不存在反矩陣\n");
    }

    /* 不可逆（奇異）矩陣測試 */
    double singular[4] = {1, 2, 2, 4};
    double inv_s[4] = {0};
    if (!matrix_inverse(singular, 2, 2, inv_s)) {
        printf("奇異矩陣正確判斷：不存在反矩陣\n");
    }

    return 0;
}