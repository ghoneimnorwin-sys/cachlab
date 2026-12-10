/*
 * mul.c - Matrix multiply C = A * B
 *
 * Each multiply function must have a prototype of the form:
 * void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);
 *
 * A multiply function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

/*
 * mul_submit - This is the solution multiply function that you will be
 *     graded on for Part C of the assignment. Do not change the
 *     description string "Multiply submission", as the driver searches
 *     for that string to identify the multiply function to be graded.
 *     C starts out holding garbage, so every element of C must be written.
 */
char mul_submit_desc[] = "Multiply submission";
void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k;
    int a0, a1, a2, v;
    int c00, c01, c02, c03, c10, c11, c12, c13, c20, c21, c22, c23;
    /* A 3-by-4 register tile: 12 sums + 3 A values + 1 B value. */
    for (i = 0; i + 2 < N; i += 3) {
        for (j = 0; j + 3 < N; j += 4) {
            c00 = c01 = c02 = c03 = c10 = c11 = c12 = c13 = c20 = c21 = c22 = c23 = 0;
            for (k = 0; k < M; ++k) {
                a0 = A[i][k]; a1 = A[i+1][k]; a2 = A[i+2][k];
                v = B[k][j+0];
                c00 += a0 * v; c10 += a1 * v; c20 += a2 * v;
                v = B[k][j+1];
                c01 += a0 * v; c11 += a1 * v; c21 += a2 * v;
                v = B[k][j+2];
                c02 += a0 * v; c12 += a1 * v; c22 += a2 * v;
                v = B[k][j+3];
                c03 += a0 * v; c13 += a1 * v; c23 += a2 * v;
            }
            C[i+0][j+0] = c00; C[i+0][j+1] = c01; C[i+0][j+2] = c02; C[i+0][j+3] = c03;
            C[i+1][j+0] = c10; C[i+1][j+1] = c11; C[i+1][j+2] = c12; C[i+1][j+3] = c13;
            C[i+2][j+0] = c20; C[i+2][j+1] = c21; C[i+2][j+2] = c22; C[i+2][j+3] = c23;
        }
        for (; j < N; ++j) {
            c00 = c10 = c20 = 0;
            for (k = 0; k < M; ++k) {
                v = B[k][j];
                c00 += A[i][k] * v;
                c10 += A[i+1][k] * v;
                c20 += A[i+2][k] * v;
            }
            C[i][j] = c00; C[i+1][j] = c10; C[i+2][j] = c20;
        }
    }
    /* Reuse each B value across the final pair of rows as well. */
    for (; i + 1 < N; i += 2) {
        for (j = 0; j + 3 < N; j += 4) {
            c00 = c01 = c02 = c03 = c10 = c11 = c12 = c13 = 0;
            for (k = 0; k < M; ++k) {
                a0 = A[i][k]; a1 = A[i+1][k];
                v = B[k][j]; c00 += a0*v; c10 += a1*v;
                v = B[k][j+1]; c01 += a0*v; c11 += a1*v;
                v = B[k][j+2]; c02 += a0*v; c12 += a1*v;
                v = B[k][j+3]; c03 += a0*v; c13 += a1*v;
            }
            C[i][j] = c00; C[i][j+1] = c01;
            C[i][j+2] = c02; C[i][j+3] = c03;
            C[i+1][j] = c10; C[i+1][j+1] = c11;
            C[i+1][j+2] = c12; C[i+1][j+3] = c13;
        }
        for (; j < N; ++j) {
            c00 = c10 = 0;
            for (k = 0; k < M; ++k) {
                v = B[k][j];
                c00 += A[i][k]*v; c10 += A[i+1][k]*v;
            }
            C[i][j] = c00; C[i+1][j] = c10;
        }
    }
    for (; i < N; ++i) {
        for (j = 0; j + 3 < N; j += 4) {
            c00 = c01 = c02 = c03 = 0;
            for (k = 0; k < M; ++k) {
                a0 = A[i][k];
                c00 += a0 * B[k][j]; c01 += a0 * B[k][j+1];
                c02 += a0 * B[k][j+2]; c03 += a0 * B[k][j+3];
            }
            C[i][j] = c00; C[i][j+1] = c01;
            C[i][j+2] = c02; C[i][j+3] = c03;
        }
        for (; j < N; ++j) {
            c00 = 0;
            for (k = 0; k < M; ++k) c00 += A[i][k] * B[k][j];
            C[i][j] = c00;
        }
    }
}

/*
 * mul - A simple baseline multiply function, not optimized for the cache.
 */
char mul_desc[] = "Simple i-j-k multiply";
void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            tmp = 0;
            for (k = 0; k < M; k++)
                tmp += A[i][k] * B[k][j];
            C[i][j] = tmp;
        }
    }
}

/*
 * registerFunctions - This function registers your multiply functions
 *     with the driver. At runtime, the driver will evaluate each of the
 *     registered functions and summarize their performance. This is a
 *     handy way to experiment with different multiply strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerMulFunction(mul_submit, mul_submit_desc);

    /* Register any additional multiply functions */
    registerMulFunction(mul, mul_desc);
}

/*
 * is_mul - This helper function checks if C is the product of A and B.
 *     You can check the correctness of your multiply by calling it
 *     before returning from the multiply function.
 */
int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            num = 0;
            for (k = 0; k < M; k++)
                num += A[i][k] * B[k][j];
            if (num != C[i][j])
                return 0;
        }
    }
    return 1;
}
