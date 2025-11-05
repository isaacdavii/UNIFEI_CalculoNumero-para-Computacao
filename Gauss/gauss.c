/*

Cálculo Numérico para Computação

Eliminação de Gauss COM e SEM pivotamento

Objetivo:
    1. Resolver sistemas lineares pelo método da Eliminação de Gauss, com e sem pivotamento parcial.
    2. Mostrar todas as etapas: matriz inicial, operações de linha, matriz resultante, solução e verificação.

Compilar e execução (LINUX):
    gcc -Wall gauss.c -o gauss -lm
    ./gauss

*/

#include <stdio.h>
#include <math.h>

#define N 4 // Máximo tamanho do sistema (ajuste conforme necessário)

// Função para imprimir matriz aumentada
void imprimeMatriz(double A[N][N + 1], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j <= n; j++) {
            printf("%10.4f ", A[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Função para troca de linhas (pivotamento)
void trocaLinhas(double A[N][N + 1], int n, int i, int p) {
    for (int j = 0; j <= n; j++) {
        double temp = A[i][j];
        A[i][j] = A[p][j];
        A[p][j] = temp;
    }
    printf(">>> Trocando linhas %d e %d\n", i + 1, p + 1);
}

// Função de eliminação de Gauss (sem/ com pivotamento)
void gauss(double A[N][N + 1], int n, int pivot) {
    printf("Matriz aumentada inicial:\n");
    imprimeMatriz(A, n);

    // Eliminação
    for (int i = 0; i < n - 1; i++) {
        if (pivot) {
            // Pivotamento parcial: encontra maior em |A[k][i]|
            int p = i;
            for (int k = i + 1; k < n; k++) {
                if (fabs(A[k][i]) > fabs(A[p][i])) {
                    p = k;
                }
            }
            if (p != i) {
                trocaLinhas(A, n, i, p);
                imprimeMatriz(A, n);
            }
        }

        for (int j = i + 1; j < n; j++) {
            if (fabs(A[i][i]) < 1e-12) {
                printf("Erro: pivo nulo.\n");
                return;
            }
            double m = A[j][i] / A[i][i];
            printf("m = A[%d][%d]/A[%d][%d] = %.4f/%.4f = %.4f\n",
                   j + 1, i + 1, i + 1, i + 1, A[j][i], A[i][i], m);

            for (int k = i; k <= n; k++) {
                A[j][k] -= m * A[i][k];
            }
            printf("Operacao: L%d = L%d - %.4f*L%d\n", j + 1, j + 1, m, i + 1);
            imprimeMatriz(A, n);
        }
    }

    // Substituição regressiva
    double x[N];
    for (int i = n - 1; i >= 0; i--) {
        x[i] = A[i][n];
        for (int j = i + 1; j < n; j++) {
            x[i] -= A[i][j] * x[j];
        }
        x[i] /= A[i][i];
    }

    printf("Solucao final:\n");
    for (int i = 0; i < n; i++) {
        printf("x%d = %.6f\n", i + 1, x[i]);
    }

    // Verificação: Ax
    printf("\nVerificacao Ax ≈ b:\n");
    for (int i = 0; i < n; i++) {
        double soma = 0;
        for (int j = 0; j < n; j++) {
            soma += A[i][j] * x[j];
        }
        printf("Linha %d: %.6f (lado direito = %.6f)\n", i + 1, soma, A[i][n]);
    }
}

int main() {
    int n;
    double A1[N][N + 1], A2[N][N + 1];

    printf("=== ELIMINACAO DE GAUSS - ENTRADA DE DADOS ===\n\n");
    printf("Digite o tamanho do sistema (maximo %d): ", N);
    scanf("%d", &n);

    if (n <= 0 || n > N) {
        printf("Erro: tamanho invalido!\n");
        return 1;
    }

    printf("\nDigite a matriz aumentada [A|b] (%d linhas x %d colunas):\n", n, n + 1);
    printf("Formato: cada linha deve conter %d valores separados por espaço\n\n", n + 1);

    for (int i = 0; i < n; i++) {
        printf("Linha %d: ", i + 1);
        for (int j = 0; j <= n; j++) {
            scanf("%lf", &A1[i][j]);
            A2[i][j] = A1[i][j]; // Copia para a segunda matriz
        }
    }

    printf("\n===== ELIMINACAO DE GAUSS (SEM PIVOTAMENTO) =====\n");
    gauss(A1, n, 0);

    printf("\n\n===== ELIMINACAO DE GAUSS (COM PIVOTAMENTO) =====\n");
    gauss(A2, n, 1);

    return 0;
}
