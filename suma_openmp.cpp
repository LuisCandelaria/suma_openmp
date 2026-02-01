#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <omp.h>

#define N 1000

int main() {
    srand((unsigned)time(NULL));  // semilla basada en el tiempo

    omp_set_num_threads(4); // fuerza el uso de 4 threads

    int A[N], B[N], R[N];

    // Inicializar arreglos
    for (int i = 0; i < N; i++) {
        A[i] = rand() % 100;
        B[i] = rand() % 100;
    }

    printf("Max threads: %d\n", omp_get_max_threads());

    #pragma omp parallel
    {
        #pragma omp single
        printf("Running with %d threads\n", omp_get_num_threads());
    }

    // FOR PARALELO
    #pragma omp parallel for
    for (int i = 0; i < N; i++) {
        R[i] = A[i] + B[i];
        printf("Hilo %d calculó índice %d\n", omp_get_thread_num(), i);
    }

    // Imprimir primeros elementos para verificar
    printf("A\tB\tR\n");
    for (int i = 0; i < 10; i++) {
        printf("%d\t%d\t%d\n", A[i], B[i], R[i]);
    }

    return 0;
}