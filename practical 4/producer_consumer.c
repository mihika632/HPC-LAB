#include <stdio.h>
#include <omp.h>

#define SIZE 5
int buffer[SIZE];
int count = 0;

void produce(int item) {
    buffer[count++] = item;
}

int consume() {
    return buffer[--count];
}

int main() {
    #pragma omp parallel sections
    {
        #pragma omp section // Producer
        {
            for (int i = 1; i <= 10; i++) {
                #pragma omp critical
                {
                    if (count < SIZE) {
                        produce(i);
                        printf("Produced: %d\n", i);
                    }
                }
                #pragma omp barrier
            }
        }

        #pragma omp section // Consumer
        {
            for (int i = 1; i <= 10; i++) {
                #pragma omp critical
                {
                    if (count > 0) {
                        int item = consume();
                        printf("Consumed: %d\n", item);
                    }
                }
                #pragma omp barrier
            }
        }
    }
    return 0;
}
