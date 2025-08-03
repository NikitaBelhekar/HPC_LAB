#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int cmp_asc(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

int cmp_desc(const void *a, const void *b) {
    return (*(int *)b - *(int *)a);
}

int main() {
    int n, i;

    printf("Enter size of vectors: ");
    scanf("%d", &n);

    int *A = (int *)malloc(n * sizeof(int));
    int *B = (int *)malloc(n * sizeof(int));

    printf("Enter elements of vector A:\n");
    for (i = 0; i < n; i++) scanf("%d", &A[i]);

    printf("Enter elements of vector B:\n");
    for (i = 0; i < n; i++) scanf("%d", &B[i]);

    qsort(A, n, sizeof(int), cmp_asc);
    qsort(B, n, sizeof(int), cmp_desc);

    int min_scalar_product = 0;

    #pragma omp parallel for reduction(+:min_scalar_product)
    for (i = 0; i < n; i++) {
        min_scalar_product += A[i] * B[i];
    }

    printf("Minimum Scalar Product: %d\n", min_scalar_product);

    free(A);
    free(B);
    return 0;
}
