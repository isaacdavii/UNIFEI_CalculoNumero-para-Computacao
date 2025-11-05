/*

Cálculo Numérico para Computação

Eliminação de Gauss SEM pivotamento

Objetivo:
    1. Resolver sistemas lineares pelo método da Eliminação de Gauss, sem pivotamento.
    2. Mostrar todas as etapas: matriz inicial, operações de linha, matriz resultante, solução e verificação.

Compile e execução (LINUX):
    gcc -Wall gauss_simples.c -o gauss_simples -lm
    ./gauss_simples

Entrada:
    Numero de equacoes/variaveis (n)
    Depois a matriz aumentada n x (n+1)

*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 100 // Tamanho máximo da matriz
#define EPS 1e-12 // Tolerância para verificar pivô nulo

// Imprime matriz aumentada
void imprimeMatriz(double A[MAX][MAX+1], int n) {
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j <= n; ++j) {
            printf("%10.4f ", A[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int main(void) {
    int n;
    double A[MAX][MAX+1];
    double x[MAX];

    printf("Numero de equacoes/variaveis (n): ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        fprintf(stderr, "Valor invalido para n.\n");
        return 1;
    }

    printf("Digite a matriz aumentada (%d linhas, cada com %d valores):\n", n, n+1);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j <= n; ++j) {
            scanf("%lf", &A[i][j]);
        }
    }

    printf("\nMatriz aumentada inicial:\n");
    imprimeMatriz(A, n);

    // Etapa de eliminação (sem pivotamento)
    for (int k = 0; k < n-1; ++k) {
        if (fabs(A[k][k]) < EPS) {
            printf("Pivo nulo encontrado na linha %d. Metodo sem pivotamento falha.\n", k+1);
            return 1;
        }
        for (int i = k + 1; i < n; ++i) {
            double m = A[i][k] / A[k][k];
            printf("m = A[%d][%d] / A[%d][%d] = %.4f\n", i + 1, k + 1, k + 1, k + 1, m);
            for (int j = k; j <= n; ++j) {
                A[i][j] -= m * A[k][j];
            }
            printf("Operacao: L%d = L%d - %.4f * L%d\n", i + 1, i + 1, m, k + 1);
            imprimeMatriz(A, n);
        }
    }

    // Substituição regressiva
    for (int i = n - 1; i >= 0; --i) {
        if (fabs(A[i][i]) < EPS) {
            printf("Sistema singular ou infinitas solucoes (linha %d).\n", i + 1);
            return 1;
        }
        x[i] = A[i][n];
        for (int j = i + 1; j < n; ++j) {
            x[i] -= A[i][j] * x[j];
        }
        x[i] /= A[i][i];
    }

    // Solução
    printf("Solução:\n");
    for (int i = 0; i < n; ++i) {
        printf("x[%d] = %.6f\n", i + 1, x[i]);
    }

    return 0;
}

