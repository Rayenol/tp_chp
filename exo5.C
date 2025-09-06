!apt-get update
!apt-get install -y openmpi-bin libopenmpi-dev
!mpirun --version
%%writefile hello_mpi.c
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    int rank, size;
    const int N = 16;  // Taille totale du tableau 
    int *T = NULL;     // Tableau principal, seulement alloué par le maître
    int local_sum = 0;
    int total_sum = 0;
    int *local_array = NULL;
    int *partial_sums = NULL;

    MPI_Init(&argc, &argv);             // Initialisation de MPI
    MPI_Comm_rank(MPI_COMM_WORLD, &rank); // Récupère le rang du processus
    MPI_Comm_size(MPI_COMM_WORLD, &size); // Récupère le nombre total de processus

    if (N % size != 0) {
        if (rank == 0)
            printf("Erreur : N doit être divisible par le nombre de processus.\n");
        MPI_Finalize();
        return EXIT_FAILURE;
    }

    int local_n = N / size;  // Taille du sous-tableau pour chaque processus
    local_array = (int *)malloc(local_n * sizeof(int));

    if (rank == 0) {
        T = (int *)malloc(N * sizeof(int));
        for (int i = 0; i < N; i++) {
            T[i] = i + 1;  // Remplissage du tableau avec des valeurs (ex: 1, 2, ..., N)
        }
    }

    // Distribution du tableau T en sous-tableaux
    MPI_Scatter(T, local_n, MPI_INT, local_array, local_n, MPI_INT, 0, MPI_COMM_WORLD);

    // Chaque processus calcule la somme de sa portion
    for (int i = 0; i < local_n; i++) {
        local_sum += local_array[i];
    }

    // Le maître reçoit toutes les sommes locales
    if (rank == 0) {
        partial_sums = (int *)malloc(size * sizeof(int));
    }

    MPI_Gather(&local_sum, 1, MPI_INT, partial_sums, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // Le processus maître calcule la somme totale
    if (rank == 0) {
        for (int i = 0; i < size; i++) {
            total_sum += partial_sums[i];
        }
        printf("Somme totale des éléments du tableau = %d\n", total_sum);
    }

    // Libération mémoire
    free(local_array);
    if (rank == 0) {
        free(T);
        free(partial_sums);
    }

    MPI_Finalize();  // Finalisation de MPI
    return 0;
}
!mpicc hello_mpi.c -o hello_mpi
!mpirun --oversubscribe --allow-run-as-root -n 4 ./hello_mpi