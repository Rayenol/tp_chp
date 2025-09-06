#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
    // Initialisation de l'environnement MPI
    MPI_Init(&argc, &argv);
    
    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank); // Obtenir le rang du processus courant

    // ----------------------------
    // Processus J1 (P1, rank 1)
    // ----------------------------
    if (rank == 1) {
        int values[] = {3, 2, 5};           // Pij envoyés vers M1, M2, M3
        int machines[] = {4, 5, 6};         // M1 (P4), M2 (P5), M3 (P6)

        for (int i = 0; i < 3; i++) {
            // Envoi de chaque valeur vers la machine correspondante
            MPI_Send(&values[i], 1, MPI_INT, machines[i], 0, MPI_COMM_WORLD);
        }
    }

    // ----------------------------
    // Processus J2 (P2, rank 2)
    // ----------------------------
    else if (rank == 2) {
        int values[] = {4, 2};              // Pij envoyés vers M2, M1
        int machines[] = {5, 4};            // M2 (P5), M1 (P4)

        for (int i = 0; i < 2; i++) {
            MPI_Send(&values[i], 1, MPI_INT, machines[i], 0, MPI_COMM_WORLD);
        }
    }

    // ----------------------------
    // Processus J3 (P3, rank 3)
    // ----------------------------
    else if (rank == 3) {
        int values[] = {2, 3};              // Pij envoyés vers M3, M2
        int machines[] = {6, 5};            // M3 (P6), M2 (P5)

        for (int i = 0; i < 2; i++) {
            MPI_Send(&values[i], 1, MPI_INT, machines[i], 0, MPI_COMM_WORLD);
        }
    }

    // ----------------------------
    // Machine M1 (P4, rank 4)
    // ----------------------------
    else if (rank == 4) {
        int val1, val2;

        // M1 reçoit les messages de J1 (P1) et J2 (P2)
        MPI_Recv(&val1, 1, MPI_INT, 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Recv(&val2, 1, MPI_INT, 2, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        int sum = val1 + val2; // Somme des données reçues

        // M1 envoie le résultat à M2 (P5)
        MPI_Send(&sum, 1, MPI_INT, 5, 0, MPI_COMM_WORLD);
    }

    // ----------------------------
    // Machine M2 (P5, rank 5)
    // ----------------------------
    else if (rank == 5) {
        int val1, val2, val3;

        // M2 reçoit les valeurs de J1, J3, et M1
        MPI_Recv(&val1, 1, MPI_INT, 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Recv(&val2, 1, MPI_INT, 3, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Recv(&val3, 1, MPI_INT, 4, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        int sum = val1 + val2 + val3;

        // M2 envoie la somme à M3 (P6)
        MPI_Send(&sum, 1, MPI_INT, 6, 0, MPI_COMM_WORLD);
    }

    // ----------------------------
    // Machine M3 (P6, rank 6)
    // ----------------------------
    else if (rank == 6) {
        int val1, val2;

        // M3 reçoit les valeurs de J1 (direct) et M2
        MPI_Recv(&val1, 1, MPI_INT, 1, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Recv(&val2, 1, MPI_INT, 5, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        int sum = val1 + val2;

        // Envoi final vers root (P0)
        MPI_Send(&sum, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
    }

    // ----------------------------
    // Processus Root (P0, rank 0)
    // ----------------------------
    else if (rank == 0) {
        int final_sum;

        // Réception de la somme finale depuis M3
        MPI_Recv(&final_sum, 1, MPI_INT, 6, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        // Affichage du résultat final
        printf("Résultat final (somme totale) : %d\n", final_sum);
    }

    // Finalisation de MPI
    MPI_Finalize();
    return 0;
}
