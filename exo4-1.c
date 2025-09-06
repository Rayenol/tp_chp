#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1024  // Taille des matrices carrées

// Fonction pour initialiser une matrice avec des valeurs aléatoires
void init_matrix(double mat[N][N]) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            mat[i][j] = rand() % 10;  // Valeurs entre 0 et 9
}

// Fonction de multiplication de matrices en version séquentielle
void multiply_sequential(double A[N][N], double B[N][N], double C[N][N]) {
    for (int i = 0; i < N; i++)            // Parcours des lignes
        for (int j = 0; j < N; j++) {      // Parcours des colonnes
            C[i][j] = 0;
            for (int k = 0; k < N; k++)    // Somme des produits
                C[i][j] += A[i][k] * B[k][j];
        }
}

int main() {
    static double A[N][N], B[N][N], C[N][N];  // Déclaration des matrices
    srand(time(NULL));  // Initialisation du générateur aléatoire
    init_matrix(A);
    init_matrix(B);

    double start = clock();  // Démarrage du chronomètre
    multiply_sequential(A, B, C);  // Appel de la fonction séquentielle
    double end = clock();  // Fin du chronomètre

    printf("Temps séquentiel : %.3f secondes\n", (end - start) / CLOCKS_PER_SEC);
    return 0;
}
