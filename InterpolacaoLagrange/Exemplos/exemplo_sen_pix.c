/*
Exercício 5: Construir polinômio de interpolação de Lagrange
Função: y = sen(πx)
Pontos: x₀ = 0, x₁ = 1/6, x₂ = 1/2
*/

#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    printf("==============================================\n");
    printf("    EXERCICIO 5 - y = sen(πx)                \n");
    printf("==============================================\n\n");

    // Pontos dados
    double x[] = {0.0, 1.0 / 6.0, 1.0 / 2.0};
    double y[3];
    int n = 3;

    // Calcular os valores de y = sen(πx) para cada ponto
    for (int i = 0; i < n; i++) {
        y[i] = sin(PI * x[i]);
    }

    printf("Pontos para interpolacao:\n");
    printf("x₀ = 0     → y₀ = sen(π×0) = sen(0) = %.6f\n", y[0]);
    printf("x₁ = 1/6   → y₁ = sen(π×1/6) = sen(π/6) = %.6f\n", y[1]);
    printf("x₂ = 1/2   → y₂ = sen(π×1/2) = sen(π/2) = %.6f\n", y[2]);
    printf("\n");

    printf("Tabela de dados:\n");
    printf("x     | y = sen(πx)\n");
    printf("------|------------\n");
    printf("0     | %.6f\n", y[0]);
    printf("1/6   | %.6f\n", y[1]);
    printf("1/2   | %.6f\n", y[2]);
    printf("\n");

    // Construir o polinômio de Lagrange
    printf("Construindo o polinomio de interpolacao de Lagrange:\n\n");
    printf("P(x) = y₀L₀(x) + y₁L₁(x) + y₂L₂(x)\n\n");

    // Calcular cada termo de Lagrange
    printf("Onde:\n");
    printf("L₀(x) = (x - x₁)(x - x₂) / ((x₀ - x₁)(x₀ - x₂))\n");
    printf("L₁(x) = (x - x₀)(x - x₂) / ((x₁ - x₀)(x₁ - x₂))\n");
    printf("L₂(x) = (x - x₀)(x - x₁) / ((x₂ - x₀)(x₂ - x₁))\n\n");

    // Substituindo os valores
    printf("Substituindo os valores:\n");
    printf("L₀(x) = (x - 1/6)(x - 1/2) / ((0 - 1/6)(0 - 1/2))\n");
    printf("      = (x - 1/6)(x - 1/2) / ((-1/6)(-1/2))\n");
    printf("      = (x - 1/6)(x - 1/2) / (1/12)\n");
    printf("      = 12(x - 1/6)(x - 1/2)\n\n");

    printf("L₁(x) = (x - 0)(x - 1/2) / ((1/6 - 0)(1/6 - 1/2))\n");
    printf("      = x(x - 1/2) / ((1/6)(-1/3))\n");
    printf("      = x(x - 1/2) / (-1/18)\n");
    printf("      = -18x(x - 1/2)\n\n");

    printf("L₂(x) = (x - 0)(x - 1/6) / ((1/2 - 0)(1/2 - 1/6))\n");
    printf("      = x(x - 1/6) / ((1/2)(1/3))\n");
    printf("      = x(x - 1/6) / (1/6)\n");
    printf("      = 6x(x - 1/6)\n\n");

    // Construir o polinômio final
    printf("Portanto:\n");
    printf("P(x) = %.6f × 12(x - 1/6)(x - 1/2) + %.6f × (-18x(x - 1/2)) + %.6f × 6x(x - 1/6)\n\n",
           y[0], y[1], y[2]);

    printf("P(x) = 0 × 12(x - 1/6)(x - 1/2) + 0.5 × (-18x(x - 1/2)) + 1 × 6x(x - 1/6)\n");
    printf("P(x) = 0 - 9x(x - 1/2) + 6x(x - 1/6)\n");
    printf("P(x) = -9x(x - 1/2) + 6x(x - 1/6)\n");
    printf("P(x) = -9x² + 4.5x + 6x² - x\n");
    printf("P(x) = -3x² + 3.5x\n");
    printf("P(x) = x(-3x + 3.5)\n\n");

    // Verificar alguns pontos
    printf("Verificacao do polinomio:\n");
    printf("P(0) = 0(-3×0 + 3.5) = 0 ✓\n");
    printf("P(1/6) = (1/6)(-3×1/6 + 3.5) = (1/6)(-0.5 + 3.5) = (1/6)(3) = 0.5 ✓\n");
    printf("P(1/2) = (1/2)(-3×1/2 + 3.5) = (1/2)(-1.5 + 3.5) = (1/2)(2) = 1 ✓\n\n");

    // Teste com outros valores
    printf("Testando o polinomio em outros pontos:\n");
    double teste_x[] = {1.0 / 12.0, 1.0 / 4.0, 1.0 / 3.0};
    int n_teste = 3;

    for (int i = 0; i < n_teste; i++) {
        double x_val = teste_x[i];
        double p_val = x_val * (-3 * x_val + 3.5);
        double real_val = sin(PI * x_val);
        double erro = fabs(p_val - real_val);

        printf("x = %.4f: P(x) = %.6f, sen(πx) = %.6f, erro = %.6f\n",
               x_val, p_val, real_val, erro);
    }

    printf("\n==============================================\n");
    printf("RESPOSTA:\n");
    printf("P(x) = -3x² + 3.5x = x(-3x + 3.5)\n");
    printf("Este e o polinomio de Lagrange que interpola\n");
    printf("a funcao y = sen(πx) nos pontos dados.\n");
    printf("==============================================\n");

    return 0;
}