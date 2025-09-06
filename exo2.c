#include <stdio.h>      // Pour printf
#include <stdlib.h>     // Pour malloc et rand
#include <omp.h>        // Pour OpenMP

#define ARRAY_SIZE 1000000  // Taille du tableau
#define NUM_THREADS 10      // Nombre de threads utilisés

int main() {
    // Allocation dynamique d'un tableau de ARRAY_SIZE entiers
    int* array = (int*)malloc(ARRAY_SIZE * sizeof(int));

    // Variable globale pour stocker la somme totale
    long long sum = 0;

    // Définir le nombre de threads pour OpenMP
    omp_set_num_threads(NUM_THREADS);

    // Première région parallèle : initialisation du tableau
    #pragma omp parallel
    {
        // La section suivante ne sera exécutée que par un seul thread
        #pragma omp single
        {
            printf("Initialisation du tableau par le thread %d\n", omp_get_thread_num());
            for(int i = 0; i < ARRAY_SIZE; i++) {
                array[i] = rand() % 100;  // Valeurs aléatoires entre 0 et 99
            }
            printf("Initialisation terminée\n");
        }
    }

    // Deuxième région parallèle : calcul de la somme des éléments du tableau
    #pragma omp parallel
    {
        long long local_sum = 0;  // Somme locale pour chaque thread
        int thread_id = omp_get_thread_num();

        // Répartition des itérations de la boucle entre les threads
        #pragma omp for
        for(int i = 0; i < ARRAY_SIZE; i++) {
            local_sum += array[i];  // Chaque thread calcule sa somme locale
        }

        // Ajout atomique de la somme locale à la somme globale
        #pragma omp atomic
        sum += local_sum;

        // Section critique pour afficher les résultats partiels sans interférence
        #pragma omp critical
        {
            printf("Thread %d sur %d a calculé une somme partielle de %lld\n", 
                   thread_id, NUM_THREADS, local_sum);
        }

        // Synchronisation de tous les threads avant de passer à la suite
        #pragma omp barrier

        // La section suivante est exécutée uniquement par le thread maître (thread 0)
        #pragma omp master
        {
            printf("\nTous les threads ont terminé leur calcul\n");
            printf("Somme finale calculée par %d threads: %lld\n", NUM_THREADS, sum);
        }
    }

    // Libération de la mémoire allouée dynamiquement
    free(array);
    return 0;
}
