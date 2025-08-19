#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

void fill_matrix(int **mat, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            mat[i][j] = rand() % 100;
}

void matrix_addition(int **A, int **B, int **C, int n) {
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] + B[i][j];
}

int** allocate_matrix(int n) {
    int **mat = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++)
        mat[i] = (int *)malloc(n * sizeof(int));
    return mat;
}

void free_matrix(int **mat, int n) {
    for (int i = 0; i < n; i++)
        free(mat[i]);
    free(mat);
}

int main() {
    int sizes[] = {250, 500, 750, 1000, 2000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);

    for (int s = 0; s < num_sizes; s++) {
        int n = sizes[s];
        printf("Matrix size: %d x %d\n", n, n);

        int **A = allocate_matrix(n);
        int **B = allocate_matrix(n);
        int **C = allocate_matrix(n);

        fill_matrix(A, n);
        fill_matrix(B, n);

        for (int threads = 1; threads <= 8; threads *= 2) {
            omp_set_num_threads(threads);
            double start = omp_get_wtime();

            matrix_addition(A, B, C, n);

            double end = omp_get_wtime();
            printf("Threads: %d, Time taken: %f seconds\n", threads, end - start);
        }

        free_matrix(A, n);
        free_matrix(B, n);
        free_matrix(C, n);
        printf("\n");
    }

    return 0;
}
