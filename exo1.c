#include <stdio.h>   // Bibliothèque standard pour les entrées/sorties
#include <omp.h>     // Bibliothèque pour la programmation parallèle avec OpenMP

int main() {
    int nb_threads = 10;       // Nombre de threads souhaité
    int nb_iterations = 1000;  // Nombre total d'itérations dans la boucle

    // Définir le nombre de threads pour les régions parallèles OpenMP
    omp_set_num_threads(nb_threads);

    // Enregistrer le temps de début d'exécution
    double start_time = omp_get_wtime();

    int sum = 0; // Variable pour stocker la somme des entiers de 0 à nb_iterations-1

    // Début d'une boucle parallèle avec OpenMP
    // La clause "schedule(dynamic, 10)" permet d'attribuer dynamiquement des blocs de 10 itérations à chaque thread
 #pragma omp parallel for schedule(dynamic, 10)
    for (int i = 0; i < nb_iterations; i++) {
        // Affiche quel thread exécute quelle itération
        printf("Thread %d sur %d - Iteration %d\n",
               omp_get_thread_num(),       // Numéro du thread courant
               omp_get_num_threads(),      // Nombre total de threads
               i);

        // Ajout à la somme (⚠️ accès concurrent non protégé, cela peut causer des erreurs de somme)
        sum += i;
    }

    // Enregistrer le temps de fin d'exécution
    double end_time = omp_get_wtime();

    // Afficher le résultat total de la somme
    printf("Somme totale: %d\n", sum);
    // Afficher le temps total d'exécution
    printf("Temps d'execution: %f secondes\n", end_time - start_time);

    return 0;
}
