#include <stdio.h>      // Pour les entrées/sorties
#include <stdlib.h>     // Pour malloc, rand, free
#include <omp.h>        // Pour la parallélisation avec OpenMP

int main() {
    int nb_threads = 10;  // Nombre de threads
    int N = 3;            // Taille de la matrice (NxN)

    // 1. Allocation dynamique de la matrice NxN
    int** matrix = (int**)malloc(N * sizeof(int*));
    for (int i = 0; i < N; i++) {
        matrix[i] = (int*)malloc(N * sizeof(int));
    }

    // 2. Initialisation de la matrice avec des valeurs aléatoires entre 0 et 9
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            matrix[i][j] = rand() % 10;
        }
    }

    long long sum = 0;  // Variable pour stocker la somme totale

    // 4. Activer l’imbrication des régions parallèles (utile pour des cas plus complexes)
    omp_set_nested(1);

    // 3. Parallélisation des deux boucles imbriquées avec collapse(2)
    // Cela permet de répartir les paires (i, j) sur les threads de manière plus fine
    #pragma omp parallel for collapse(2) num_threads(nb_threads)
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            // 5. Accès atomique pour éviter les conflits lors de la mise à jour de sum
            #pragma omp atomic
            sum += matrix[i][j];
        }
    }

    // Affichage de la somme totale des éléments de la matrice
    printf("Somme totale de la matrice: %lld\n", sum);

    // Libération de la mémoire allouée pour la matrice
    for (int i = 0; i < N; i++) {
        free(matrix[i]);
    }
    free(matrix);

    return 0;
}
