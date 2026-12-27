#ifndef MATRIX_H
#define MATRIX_H
/* Row-major storage. Each function owns its result until its next call.
   Copy before reuse. Never free a result. Determinants return one float.
   Use separate input arrays. NULL indicates invalid input or no inverse. */

float* matrixAdd(float* A, float* B, int rows, int cols);
float*elementWiseMultiply(float* A, float* B, int rows, int cols);
float*transpose(float* A, int rows, int cols);
float* matrixMultiply3x3(float* A, float* B, int rowsA, int colsA, int colsB);
float*determinant2x2(float* A);
float*determinant3x3(float* A);
float*adjoint(float* A, int rows, int cols);
float*invMatrix3x3(float* A, int rows, int cols);
float*pseudoInverse(float* A, int rows, int cols);

#endif // MATRIX_H