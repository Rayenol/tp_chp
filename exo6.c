%%writefile hello_mpi1.c
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    int rank, size;
    const int N = 16;  // Taille totale des tableaux (doit être divisible par le nombre de processus)
    int *A = NULL, *B = NULL;
    int *local_A = NULL, *local_B = NULL;
    int local_dot = 0;
    int global_dot = 0;

    MPI_Init(&argc, &argv);             // Initialisation MPI
    MPI_Comm_rank(MPI_COMM_WORLD, &rank); // Rang du processus
    MPI_Comm_size(MPI_COMM_WORLD, &size); // Nombre total de processus

    if (N % size != 0) {
        if (rank == 0)
            printf("Erreur : N doit être divisible par le nombre de processus.\n");
        MPI_Finalize();
        return EXIT_FAILURE;
    }

    int local_n = N / size;  // Nombre d'éléments par processus

    // Allocation mémoire pour les parties locales
    local_A = (int *)malloc(local_n * sizeof(int));
    local_B = (int *)malloc(local_n * sizeof(int));

    // Initialisation des tableaux sur le processus maître
    if (rank == 0) {
        A = (int *)malloc(N * sizeof(int));
        B = (int *)malloc(N * sizeof(int));
        for (int i = 0; i < N; i++) {
            A[i] = i + 1;       // Exemple : A = [1, 2, ..., N]
            B[i] = N - i;       // Exemple : B = [N, N-1, ..., 1]
        }
    }

    // Distribution des données
    MPI_Scatter(A, local_n, MPI_INT, local_A, local_n, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Scatter(B, local_n, MPI_INT, local_B, local_n, MPI_INT, 0, MPI_COMM_WORLD);

    // Calcul du produit scalaire local
    for (int i = 0; i < local_n; i++) {
        local_dot += local_A[i] * local_B[i];
    }

    // Réduction pour obtenir le produit scalaire global
    MPI_Reduce(&local_dot, &global_dot, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    // Affichage du résultat par le maître
    if (rank == 0) {
        printf("Produit scalaire total : %d\n", global_dot);
    }

    // Libération mémoire
    free(local_A);
    free(local_B);
    if (rank == 0) {
        free(A);
        free(B);
    }

    MPI_Finalize();  // Fin du programme MPI
    return 0;
}
!mpicc hello_mpi1.c -o hello_mpi1
!mpirun --oversubscribe --allow-run-as-root -n 4 ./hello_mpi1