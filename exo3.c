%%writefile exo3.c
#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[]) {
    int rank, size;
    int valeur;

    MPI_Init(&argc, &argv);                
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);   
    MPI_Comm_size(MPI_COMM_WORLD, &size);  

    if (rank == 0) {
        valeur = 1; 
        printf("Processus %d a initialisé la valeur à %d\n", rank, valeur);
    }

    // Diffusion de la valeur à tous les processus
    MPI_Bcast(&valeur, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // Tous les processus affichent la valeur reçue
    printf("Processus %d a reçu la valeur %d\n", rank, valeur);

    MPI_Finalize(); // Terminaison de MPI
    return 0;
}
// 🔹 MPI_Bcast – Broadcast Communication Concept: Used to send the same data from one process to all other processes in a communicator.
//🔹 MPI_Send – Point-to-Point Communication
// mpi_int mpi_char etcc parcque yas plusieur type denvironemment 
// broadcast bloquante elle attend que tous les processus recoivent la valeur