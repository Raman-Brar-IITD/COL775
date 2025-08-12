
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
void transpose(int n, float M[n][n], float T[n][n]) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            T[j][i] = M[i][j];
        }
    }
}
void matmul_transposed(int n, float A[n][n], float B_T[n][n], float C[n][n]) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            float sum = 0.0f;
            for (int k = 0; k < n; k++) {
                sum += A[i][k] * B_T[j][k];
            }
            C[i][j] = sum;
        }
    }
}
        
int main(int argc, char *argv[]) {
    if (argc != 2) { fprintf(stderr, "Usage: %s <n>\n", argv[0]); return 1; }
    int n = atoi(argv[1]);
    float (*A)[n] = malloc(sizeof(float[n][n]));
    float (*B)[n] = malloc(sizeof(float[n][n]));
    float (*B_T)[n] = malloc(sizeof(float[n][n]));
    float (*C)[n] = malloc(sizeof(float[n][n]));
    if (!A || !B || !B_T || !C) { fprintf(stderr, "Memory allocation failed\n"); return 1; }
    transpose(n, B, B_T);
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    matmul_transposed(n, A, B_T, C);
    clock_gettime(CLOCK_MONOTONIC, &end);
    double time_spent = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("%.9f\n", time_spent);
    free(A); free(B); free(B_T); free(C);
    return 0;
}
    