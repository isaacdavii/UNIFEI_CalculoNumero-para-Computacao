/*

Cálculo Numérico para Computação – CMAC05

Interpolação de Newton

Objetivo:
    1. Implementar o método de interpolação de Newton para um conjunto de pontos dados.
    2. Calcular o valor interpolado em um ponto específico.
    3. Exibir o polinômio interpolador na forma de Newton.

Compilar e execução (LINUX):
    gcc -Wall main_exe07.c -o exe07 -lm
    ./exe07

*/

#include <stdio.h>
#include <stdlib.h>

#define MAX 10 // Máximo número de pontos

void interpolacao_newton(float x[], float fx[], int n, float value) {
    float diff[MAX][MAX];
    int i, j;
    float product, sum;

    // Calcula as diferenças divididas
    for (i = 0; i < n; i++) {
        diff[i][0] = fx[i];
    }

    for (i = 1; i < n; i++) {
        for (j = 0; j < n - i; j++) {
            diff[j][i] = (diff[j + 1][i - 1] - diff[j][i - 1]) / (x[i + j] - x[j]);
        }
    }

    // Calcula o valor interpolado
    sum = diff[0][0];
    for (i = 1; i < n; i++) {
        product = 1;
        for (j = 0; j < i; j++) {
            product *= (value - x[j]);
        }
        product *= diff[0][i];
        sum += product;
    }

    printf("O valor interpolado de f(%.3f) é: %.3f\n", value, sum);
}

void print_newton_polinomial(float x[], float fx[], int n) {
    float diff[MAX][MAX];
    int i, j;

    // Calcula as diferenças divididas
    for (i = 0; i < n; i++) {
        diff[i][0] = fx[i];
    }

    for (i = 1; i < n; i++) {
        for (j = 0; j < n - i; j++) {
            diff[j][i] = (diff[j + 1][i - 1] - diff[j][i - 1]) / (x[i + j] - x[j]);
        }
    }

    // Imprime o polinômio no formato especificado
    printf("Pn(x) = ");
    for (i = 0; i < n; i++) {
        printf("%.3f", diff[0][i]);
        for (j = 0; j < i; j++) {
            printf("(x - %.3f)", x[j]);
        }
        if (i != n - 1)
            printf(" + ");
    }
    printf("\n");
}

int main() {
    float x[MAX], fx[MAX], value;
    int n, degree, i;

    printf("Digite a quantidade de pontos: ");
    scanf("%d", &n);

    printf("Digite os pontos (x e f(x)):\n");
    for (i = 0; i < n; i++) {
        scanf("%f %f", &x[i], &fx[i]);
    }

    printf("Digite o grau do polinomio desejado: ");
    scanf("%d", &degree);

    if (degree >= n) {
        printf("O grau do polinomio deve ser menor que a quantidade de pontos.\n");
        return 1;
    }

    printf("Digite o valor de x para interpolacao: ");
    scanf("%f", &value);

    print_newton_polinomial(x, fx, degree + 1);

    interpolacao_newton(x, fx, degree + 1, value);

    return 0;
}