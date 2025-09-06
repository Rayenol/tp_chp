#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 1024  // Taille de la matrice
#define B 64    // Taille du bloc (peut être modifiée pour tester l'effet)


// Fonction pour initialiser une matrice
void init_matrix(double mat[N][N]) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            mat[i][j] = rand() % 10;
}

// Multiplication d'un bloc A(i_block) * B(k_block) → ajout dans C(i_block, j_block)
void multiply_block(double A[N][N], double B[N][N], double C[N][N],
                    int i_block, int j_block, int k_block) {
    for (int i = i_block; i < i_block + B && i < N; i++)
        for (int j = j_block; j < j_block + B && j < N; j++)
            for (int k = k_block; k < k_block + B && k < N; k++)
                C[i][j] += A[i][k] * B[k][j];
}

int main() {
    static double A[N][N], B[N][N], C[N][N] = {0};  // Matrices statiques pour éviter dépassement de pile
    double start, end;
    double sum = 0.0;  // Somme des éléments de la matrice résultat

    omp_set_nested(1);  // Autorise les sections parallèles imbriquées

    #pragma omp parallel sections  // Trois sections parallèles
    {
        // SECTION 1 : Initialisation des matrices
        #pragma omp section
        {
            srand(42);  // Initialisation fixe pour reproductibilité
            init_matrix(A);
            init_matrix(B);
        }

        // SECTION 2 : Calcul parallèle de la multiplication par blocs
        #pragma omp section
        {
            start = omp_get_wtime();  // Début mesure du temps

            #pragma omp parallel  // Région parallèle
            {
                #pragma omp for collapse(2)  // Collapse de deux boucles pour bien répartir les blocs
                for (int i = 0; i < N; i += B) {
                    for (int j = 0; j < N; j += B) {
                        for (int k = 0; k < N; k += B) {
                            // Création d'une tâche par bloc
                            #pragma omp task firstprivate(i, j, k)
                            multiply_block(A, B, C, i, j, k);
                        }
                    }
                }
            }

            end = omp_get_wtime();  // Fin mesure du temps
        }

        // SECTION 3 : Réduction de la matrice résultat
        #pragma omp section
        {
            #pragma omp parallel for reduction(+:sum) collapse(2)
            for (int i = 0; i < N; i++)
                for (int j = 0; j < N; j++)
                    sum += C[i][j];  // Calcul de la somme totale
        }
    }

    // Affichage des résultats
    printf("Somme finale des éléments de C : %.2f\n", sum);
    printf("Temps parallèle : %.3f secondes\n", end - start);
    return 0;
}
