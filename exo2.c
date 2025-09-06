#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    int rank, size;
    int data;

    // Initialiser MPI
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);  // Récupère le rang
    MPI_Comm_size(MPI_COMM_WORLD, &size);  // Récupère le nombre de processus

    if (size < 2) {
        if (rank == 0) {
            printf("Ce programme nécessite au moins 2 processus.\n");
        }
        MPI_Finalize();
        return 0;
    }

    if (rank == 0) {
        data = 42; // L'entier à envoyer
        MPI_Send(&data, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
        printf("Processus %d a envoyé la valeur %d au processus 1\n", rank, data);
    } else if (rank == 1) {
        MPI_Recv(&data, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("Processus %d a reçu la valeur %d depuis le processus 0\n", rank, data);
    }

    MPI_Finalize();
    return 0;
}
//// 
#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    int rank;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    if (rank == 0) {
        // Différents types à envoyer
        int int_val = 100;
        float float_val = 3.14f;
        double double_val = 2.71828;
        char char_val = 'A';
        int array_val[3] = {1, 2, 3};

        // Envois successifs
        MPI_Send(&int_val, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
        MPI_Send(&float_val, 1, MPI_FLOAT, 1, 1, MPI_COMM_WORLD);
        MPI_Send(&double_val, 1, MPI_DOUBLE, 1, 2, MPI_COMM_WORLD);
        MPI_Send(&char_val, 1, MPI_CHAR, 1, 3, MPI_COMM_WORLD);
        MPI_Send(array_val, 3, MPI_INT, 1, 4, MPI_COMM_WORLD);

        printf("Processus 0 a envoyé toutes les données.\n");
    } 
    else if (rank == 1) {
        int int_val;
        float float_val;
        double double_val;
        char char_val;
        int array_val[3];

        // Réceptions successives
        MPI_Recv(&int_val, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Recv(&float_val, 1, MPI_FLOAT, 0, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Recv(&double_val, 1, MPI_DOUBLE, 0, 2, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Recv(&char_val, 1, MPI_CHAR, 0, 3, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Recv(array_val, 3, MPI_INT, 0, 4, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        // Affichage
        printf("Processus 1 a reçu :\n");
        printf(" - int     : %d\n", int_val);
        printf(" - float   : %.2f\n", float_val);
        printf(" - double  : %.5f\n", double_val);
        printf(" - char    : %c\n", char_val);
        printf(" - tableau : [%d, %d, %d]\n", array_val[0], array_val[1], array_val[2]);
    }

    MPI_Finalize();
    return 0;
}
