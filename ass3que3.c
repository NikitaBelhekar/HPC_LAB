#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define SIZE 2000000       // Increased size for measurable time
#define SCALAR 5
#define RUNS 10            // Number of repetitions for averaging

// Fill the vector with random values
void fill_vector(int *vec, int size) {
    for (int i = 0; i < size; i++)
        vec[i] = rand() % 100;
}

// Scalar addition with static scheduling
void scalar_add_static(int *vec, int *result, int size, int chunk) {
    #pragma omp parallel for schedule(static, chunk)
    for (int i = 0; i < size; i++)
        result[i] = vec[i] + SCALAR;
}

// Scalar addition with dynamic scheduling
void scalar_add_dynamic(int *vec, int *result, int size, int chunk) {
    #pragma omp parallel for schedule(dynamic, chunk)
    for (int i = 0; i < size; i++)
        result[i] = vec[i] + SCALAR;
}

// Measure average execution time for given function
double measure_time(void (*func)(int*, int*, int, int), int *vec, int *res, int size, int chunk) {
    double total_time = 0.0;
    for (int i = 0; i < RUNS; i++) {
        double start = omp_get_wtime();
        func(vec, res, size, chunk);
        double end = omp_get_wtime();
        total_time += (end - start);
    }
    return total_time / RUNS;
}

// Demonstrates nowait clause in OpenMP
void demonstrate_nowait(int *vec, int *result, int size) {
    #pragma omp parallel
    {
        // First loop with nowait
        #pragma omp for nowait
        for (int i = 0; i < size / 2; i++)
            result[i] = vec[i] + SCALAR;

        // Second loop without nowait
        #pragma omp for
        for (int i = size / 2; i < size; i++)
            result[i] = vec[i] + SCALAR;

        #pragma omp single
        {
            printf("This executes while others may still be working\n");
        }
    }
}

int main() {
    int *vector = malloc(SIZE * sizeof(int));
    int *result = malloc(SIZE * sizeof(int));
    int chunks[] = {1, 10, 100, 1000, 10000};

    fill_vector(vector, SIZE);

    printf("Vector Size: %d, Averaged over %d runs\n", SIZE, RUNS);
    printf("ChunkSize\tStaticTime(s)\tDynamicTime(s)\n");

    for (int i = 0; i < 5; i++) {
        int ch = chunks[i];

        double t_static = measure_time(scalar_add_static, vector, result, SIZE, ch);
        double t_dynamic = measure_time(scalar_add_dynamic, vector, result, SIZE, ch);

        printf("%d\t\t%.9f\t%.9f\n", ch, t_static, t_dynamic);
    }

    printf("\nDemonstrating nowait clause:\n");
    demonstrate_nowait(vector, result, SIZE);

    free(vector);
    free(result);
    return 0;
}
