#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

// Function to compute prefix sum using OpenMP
void prefix_sum(int *arr, int *prefix, int n) {
    int i;
    prefix[0] = arr[0];

    // Parallel computation of prefix sum
    #pragma omp parallel
    {
        int id = omp_get_thread_num();
        int num_threads = omp_get_num_threads();

        // Step 1: Each thread computes local prefix sum
        int start = id * (n / num_threads);
        int end = (id == num_threads - 1) ? n : start + (n / num_threads);

        prefix[start] = arr[start];
        for (i = start + 1; i < end; i++) {
            prefix[i] = prefix[i - 1] + arr[i];
        }

        // Step 2: Wait for all threads
        #pragma omp barrier

        // Step 3: Add offset from previous threads
        int offset = 0;
        for (i = 0; i < id; i++) {
            offset += prefix[(i + 1) * (n / num_threads) - 1];
        }

        for (i = start; i < end; i++) {
            prefix[i] += offset;
        }
    }
}

int main() {
    int n, i;
    printf("Enter size of array: ");
    scanf("%d", &n);

    int *arr = (int*) malloc(n * sizeof(int));
    int *prefix = (int*) malloc(n * sizeof(int));

    printf("Enter %d elements:\n", n);
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    prefix_sum(arr, prefix, n);

    printf("Prefix Sum Array:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", prefix[i]);
    }
    printf("\n");

    free(arr);
    free(prefix);
    return 0;
}
