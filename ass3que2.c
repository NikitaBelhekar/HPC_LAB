#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>

#define MAX 2000

int A[MAX][MAX], B[MAX][MAX], C[MAX][MAX];

void fill_matrices(int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            A[i][j] = rand() % 100;
            B[i][j] = rand() % 100;
        }
}

void add_matrices(int n, int threads) {
    omp_set_num_threads(threads);

    #pragma omp parallel for collapse(2)
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] + B[i][j];
}

double get_time(void (*func)(int, int), int n, int threads) {
    double start = omp_get_wtime();
    func(n, threads);
    double end = omp_get_wtime();
    return end - start;
}

int main() {
    int sizes[] = {250, 500, 750, 1000, 2000};
    int thread_counts[] = {1, 2, 4, 8};

    printf("MatrixSize\tThreads\tTime(s)\n");
    for (int s = 0; s < 5; s++) {
        int size = sizes[s];
        fill_matrices(size);
        for (int t = 0; t < 4; t++) {
            int threads = thread_counts[t];
            double time = get_time(add_matrices, size, threads);
            printf("%d\t\t%d\t%.6f\n", size, threads, time);
        }
    }
    return 0;
}
