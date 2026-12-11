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
    for (int i = 0; i < N; i += 3) {
        for (int j = 0; j < N; j += 4) {
            int c00 = 0, c01 = 0, c02 = 0, c03 = 0;
            int c10 = 0, c11 = 0, c12 = 0, c13 = 0;
            int c20 = 0, c21 = 0, c22 = 0, c23 = 0;

            if (N - j < 4) {
                for (int r = i; r < N && r - i < 3; ++r) {
                    for (int c = j; c < N && c - j < 4; ++c) {
                        c00 = 0;
                        for (int k = 0; k < M; ++k)
                            c00 += A[r][k] * B[k][c];
                        C[r][c] = c00;
                    }
                }
                continue;
            }

            /* Reuse each A value across four columns and each B value
               across three rows. Write C only after accumulating the tile. */
            for (int k = 0; k < M; ++k) {
                int a0 = A[i][k];
                int a1 = N - i >= 2 ? A[i + 1][k] : 0;
                int a2 = N - i >= 3 ? A[i + 2][k] : 0;
                int value = B[k][j];
                c00 += a0 * value; c10 += a1 * value; c20 += a2 * value;
                value = B[k][j + 1];
                c01 += a0 * value; c11 += a1 * value; c21 += a2 * value;
                value = B[k][j + 2];
                c02 += a0 * value; c12 += a1 * value; c22 += a2 * value;
                value = B[k][j + 3];
                c03 += a0 * value; c13 += a1 * value; c23 += a2 * value;
            }

            C[i][j]     = c00; C[i][j + 1]     = c01;
            C[i][j + 2] = c02; C[i][j + 3]     = c03;
            if (N - i >= 2) {
                C[i + 1][j]     = c10; C[i + 1][j + 1] = c11;
                C[i + 1][j + 2] = c12; C[i + 1][j + 3] = c13;
            }
            if (N - i >= 3) {
                C[i + 2][j]     = c20; C[i + 2][j + 1] = c21;
                C[i + 2][j + 2] = c22; C[i + 2][j + 3] = c23;
            }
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
