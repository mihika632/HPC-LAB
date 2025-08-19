#include <stdio.h>
#include <stdlib.h>

int compare_asc(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

int compare_desc(const void *a, const void *b) {
    return (*(int *)b - *(int *)a);
}

int main() {
    int n = 5;
    int A[] = {1, 3, 5, 2, 4};
    int B[] = {6, 4, 2, 5, 3};
    int result = 0;

    qsort(A, n, sizeof(int), compare_asc);
    qsort(B, n, sizeof(int), compare_desc);

    for (int i = 0; i < n; i++) {
        result += A[i] * B[i];
    }

    printf("Minimum scalar product: %d\n", result);

    return 0;
}
