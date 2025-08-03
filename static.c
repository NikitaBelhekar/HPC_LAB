#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define SIZE 200
#define SCALAR 5

void fill_vector(int *vec, int size) {
    for (int i = 0; i < size; i++)
        vec[i] = rand() % 100;
}

void scalar_add_static(int *vec, int *result, int size, int chunk) {
    #pragma omp parallel for schedule(static, chunk)
    for (int i = 0; i < size; i++)
        result[i] = vec[i] + SCALAR;
}

void scalar_add_dynamic(int *vec, int *result, int size, int chunk) {
    #pragma omp parallel for schedule(dynamic, chunk)
    for (int i = 0; i < size; i++)
        result[i] = vec[i] + SCALAR;
}

void demonstrate_nowait(int *vec, int *result, int size) {
    #pragma omp parallel
    {
        #pragma omp for nowait
        for (int i = 0; i < size / 2; i++)
            result[i] = vec[i] + SCALAR;

        #pragma omp for
        for (int i = size / 2; i < size; i++)
            result[i] = vec[i] + SCALAR;

        // nowait: allows threads to move on without waiting
        #pragma omp single
        {
            printf("This executes while others may still be working\n");
        }
    }
}
