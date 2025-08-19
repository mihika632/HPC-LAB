#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main() {
    int n = 10000000; // data size
    float scalar = 5.0;
    float *a = (float *)malloc(n * sizeof(float));

    // Initialize vector
    for (int i = 0; i < n; i++)
        a[i] = i;

    double start = omp_get_wtime();

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        a[i] += scalar;
    }

    double end = omp_get_wtime();

    printf("Time taken: %f seconds\n", end - start);

    free(a);
    return 0;
}
