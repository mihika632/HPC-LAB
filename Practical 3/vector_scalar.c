#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define SIZE 200
#define SCALAR 10

void fill_vector(int *vec, int n) {
    for (int i = 0; i < n; i++) {
        vec[i] = rand() % 100;
    }
}

void scalar_add_static(int *vec, int *res, int n, int chunk) {
    #pragma omp parallel for schedule(static, chunk)
    for (int i = 0; i < n; i++) {
        res[i] = vec[i] + SCALAR;
    }
}

void scalar_add_dynamic(int *vec, int *res, int n, int chunk) {
    #pragma omp parallel for schedule(dynamic, chunk)
    for (int i = 0; i < n; i++) {
        res[i] = vec[i] + SCALAR;
    }
}

void nowait_demo(int *vec, int *res, int n) {
    #pragma omp parallel
    {
        #pragma omp for nowait
        for (int i = 0; i < n; i++) {
            res[i] = vec[i] + SCALAR;
        }

        // This part executes without waiting for the above loop to finish
        #pragma omp single
        {
            printf("Nowait demo: Other work can start without waiting for loop completion.\n");
        }
    }
}

int main() {
    int vector[SIZE], result[SIZE];
    fill_vector(vector, SIZE);

    int chunk_sizes[] = {1, 5, 10, 50};
    int num_chunks = sizeof(chunk_sizes) / sizeof(chunk_sizes[0]);

    printf("=== STATIC Scheduling ===\n");
    for (int c = 0; c < num_chunks; c++) {
        double start = omp_get_wtime();
        scalar_add_static(vector, result, SIZE, chunk_sizes[c]);
        double end = omp_get_wtime();
        printf("Chunk=%d, Time=%f seconds\n", chunk_sizes[c], end - start);
    }

    printf("\n=== DYNAMIC Scheduling ===\n");
    for (int c = 0; c < num_chunks; c++) {
        double start = omp_get_wtime();
        scalar_add_dynamic(vector, result, SIZE, chunk_sizes[c]);
        double end = omp_get_wtime();
        printf("Chunk=%d, Time=%f seconds\n", chunk_sizes[c], end - start);
    }

    printf("\n=== NOWAIT Demo ===\n");
    nowait_demo(vector, result, SIZE);

    return 0;
}
