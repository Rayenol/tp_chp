#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NB_READERS 3
#define NB_WRITERS 2

omp_lock_t write_lock;
int turn = 0; // 0 = lecteurs, 1 = écrivains

int read_file(int id) {
    printf("Lecteur %d lit le fichier...\n", id);
    sleep(1); // simulation lecture
    return 0; // succès
}

int write_file(int id) {
    printf("Écrivain %d écrit dans le fichier...\n", id);
    sleep(2); // simulation écriture
    return 0; // succès
}

int main() {
    omp_init_lock(&write_lock);

    #pragma omp parallel num_threads(NB_READERS + NB_WRITERS)
    {
        int id = omp_get_thread_num();

        if (id < NB_READERS) {
            // Lecteurs
            for (int i = 0; i < 2; i++) {
                while (turn != 0); // attendre le tour des lecteurs
                read_file(id);     // appel avec retour int
            }
        } else {
            // Écrivains
            for (int i = 0; i < 2; i++) {
                while (turn != 1); // attendre le tour des écrivains
                omp_set_lock(&write_lock);
                write_file(id);    // appel avec retour int
                omp_unset_lock(&write_lock);
            }
        }

        #pragma omp single
        {
            for (int cycle = 0; cycle < 2; cycle++) {
                // Phase lecture
                turn = 0;
                sleep(2); // temps pour les lecteurs
                // Phase écriture
                turn = 1;
                sleep(2); // temps pour un écrivain
            }
        }
    }

    omp_destroy_lock(&write_lock);
    return 0;
}
