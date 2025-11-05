/*
Exercício 2: Interpolação de Lagrange
Tabela: x = [-1, 0, 3], f(x) = [15, 8, -1]
a) Determinar o polinômio de interpolação usando a fórmula de Lagrange
b) Calcular uma aproximação para f(1)
*/

#include <stdio.h>
#include <math.h>

int main() {
    printf("==============================================\n");
    printf("         EXERCICIO 2 - LAGRANGE              \n");
    printf("==============================================\n\n");

    // Dados da tabela
    double x[] = {-1, 0, 3};
    double fx[] = {15, 8, -1};
    int n = 3;
    double valor = 1.0; // Calcular f(1)

    printf("Tabela de dados:\n");
    printf("x  | f(x)\n");
    printf("---|-----\n");
    for (int i = 0; i < n; i++) {
        printf("%-2.0f | %-2.0f\n", x[i], fx[i]);
    }
    printf("\n");

    // a) Mostrar o polinômio de Lagrange
    printf("a) Polinomio interpolador de Lagrange:\n\n");
    printf("P(x) = ");

    for (int i = 0; i < n; i++) {
        if (i > 0)
            printf(" + ");
        printf("(%.0f)", fx[i]);

        for (int j = 0; j < n; j++) {
            if (i != j) {
                printf(" * (x - %.0f)/(%.0f - %.0f)", x[j], x[i], x[j]);
            }
        }
    }
    printf("\n\n");

    // Simplificando cada termo
    printf("Simplificando:\n");
    printf("L₀(x) = 15 * (x - 0)(x - 3) / ((-1) - 0)((-1) - 3) = 15 * x(x - 3) / ((-1)(-4)) = 15 * x(x - 3) / 4\n");
    printf("L₁(x) = 8 * (x - (-1))(x - 3) / (0 - (-1))(0 - 3) = 8 * (x + 1)(x - 3) / (1)(-3) = -8 * (x + 1)(x - 3) / 3\n");
    printf("L₂(x) = (-1) * (x - (-1))(x - 0) / (3 - (-1))(3 - 0) = -1 * (x + 1)x / (4)(3) = -(x + 1)x / 12\n\n");

    printf("P(x) = 15x(x-3)/4 - 8(x+1)(x-3)/3 - x(x+1)/12\n\n");

    // Expandindo para forma padrão
    printf("Expandindo para a forma ax² + bx + c:\n");
    printf("P(x) = 15(x² - 3x)/4 - 8(x² - 2x - 3)/3 - (x² + x)/12\n");
    printf("P(x) = (15x² - 45x)/4 - (8x² - 16x - 24)/3 - (x² + x)/12\n");
    printf("P(x) = (45x² - 135x)/12 - (32x² - 64x - 96)/12 - (x² + x)/12\n");
    printf("P(x) = (45x² - 135x - 32x² + 64x + 96 - x² - x)/12\n");
    printf("P(x) = (12x² - 72x + 96)/12\n");
    printf("P(x) = x² - 6x + 8\n\n");

    // b) Calcular f(1)
    printf("b) Calculando f(1) usando interpolacao de Lagrange:\n\n");

    double resultado = 0.0;

    for (int i = 0; i < n; i++) {
        double produto = fx[i];
        printf("L_%d(1) = %.0f", i, fx[i]);

        for (int j = 0; j < n; j++) {
            if (i != j) {
                double fator = (valor - x[j]) / (x[i] - x[j]);
                produto *= fator;
                printf(" × (1 - %.0f)/(%.0f - %.0f)", x[j], x[i], x[j]);
                printf(" × %.3f", fator);
            }
        }

        printf(" = %.6f\n", produto);
        resultado += produto;
    }

    printf("\nP(1) = %.6f\n", resultado);

    // Verificação usando o polinômio expandido
    double verificacao = 1 * 1 - 6 * 1 + 8;
    printf("\nVerificacao usando P(x) = x² - 6x + 8:\n");
    printf("P(1) = 1² - 6(1) + 8 = 1 - 6 + 8 = 3\n");

    printf("\n==============================================\n");
    printf("RESPOSTA:\n");
    printf("a) P(x) = x² - 6x + 8\n");
    printf("b) f(1) ≈ %.0f\n", resultado);
    printf("==============================================\n");

    return 0;
}