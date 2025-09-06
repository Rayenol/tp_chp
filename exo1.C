#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    int rank, size;

    // Initialisation de l'environnement MPI
    MPI_Init(&argc, &argv);

    // Récupération du nombre total de processus
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Récupération du rang du processus courant
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    // Affichage
    printf("Bonjour depuis le processus %d parmi %d processus\n", rank, size);

    // Finalisation de l'environnement MPI
    MPI_Finalize();

    return 0;
}
