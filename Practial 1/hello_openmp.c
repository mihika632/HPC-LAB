#include <stdio.h>
#include <omp.h>

int main() {
    int n;

    // Ask user for number of threads
    printf("Enter number of threads: ");
    scanf("%d", &n);

    // Sequential Hello, World
    printf("\nSequential Hello:\n");
    for (int i = 0; i < n; i++) {
        printf("Hello, World from iteration %d (Sequential)\n", i);
    }

    // Set number of threads
    omp_set_num_threads(n);

    // Parallel Hello, World
    printf("\nParallel Hello:\n");
    #pragma omp parallel
    {
        int id = omp_get_thread_num();
        printf("Hello, World from thread %d (Parallel)\n", id);
    }

    return 0;
}
