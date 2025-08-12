
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define TILE_SIZE 32
void tiled_matmul(int n, float A[n][n], float B[n][n], float C[n][n]) {
    for (int i0 = 0; i0 < n; i0 += TILE_SIZE) {
        for (int j0 = 0; j0 < n; j0 += TILE_SIZE) {
            for (int k0 = 0; k0 < n; k0 += TILE_SIZE) {
                for (int i = i0; i < i0 + TILE_SIZE && i < n; i++) {
                    for (int j = j0; j < j0 + TILE_SIZE && j < n; j++) {
                        if (k0 == 0) C[i][j] = 0.0f;
                        for (int k = k0; k < k0 + TILE_SIZE && k < n; k++) {
                            C[i][j] += A[i][k] * B[k][j];
                        }
                    }
                }
            }
        }
    }
}
        
int main(int argc, char *argv[]) {
    if (argc != 2) { fprintf(stderr, "Usage: %s <n>\n", argv[0]); return 1; }
    int n = atoi(argv[1]);
    float (*A)[n] = malloc(sizeof(float[n][n]));
    float (*B)[n] = malloc(sizeof(float[n][n]));
    float (*C)[n] = malloc(sizeof(float[n][n]));
    if (!A || !B || !C) { fprintf(stderr, "Memory allocation failed\n"); return 1; }
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    tiled_matmul(n, A, B, C);
    clock_gettime(CLOCK_MONOTONIC, &end);
    double time_spent = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("%.9f\n", time_spent);
    free(A); free(B); free(C);
    return 0;
}
    