/*
Exercício 4: Interpolação de Lagrange
Tabela: x = [1, 3, 4, 5], f(x) = [0, 6, 24, 60]
a) Determinar o polinômio de interpolação na forma de Lagrange sobre todos os pontos
b) Calcular f(3.5)
*/

#include <stdio.h>
#include <math.h>

int main() {
    printf("==============================================\n");
    printf("         EXERCICIO 4 - LAGRANGE              \n");
    printf("==============================================\n\n");

    // Dados da tabela
    double x[] = {1, 3, 4, 5};
    double fx[] = {0, 6, 24, 60};
    int n = 4;
    double valor = 3.5; // Calcular f(3.5)

    printf("Tabela de dados:\n");
    printf("x | f(x)\n");
    printf("--|----\n");
    for (int i = 0; i < n; i++) {
        printf("%.0f | %.0f\n", x[i], fx[i]);
    }
    printf("\n");

    // a) Mostrar o polinômio de Lagrange
    printf("a) Polinomio interpolador de Lagrange sobre todos os pontos:\n\n");
    printf("P(x) = ");

    for (int i = 0; i < n; i++) {
        if (i > 0)
            printf(" + ");
        printf("(%.0f)", fx[i]);

        for (int j = 0; j < n; j++) {
            if (i != j) {
                printf(" × (x - %.0f)/(%.0f - %.0f)", x[j], x[i], x[j]);
            }
        }
    }
    printf("\n\n");

    // Simplificando cada termo
    printf("Simplificando cada termo:\n\n");

    // L₀(x)
    printf("L₀(x) = 0 × (x-3)(x-4)(x-5)/((1-3)(1-4)(1-5)) = 0\n");
    printf("       = 0 (este termo e zero)\n\n");

    // L₁(x)
    printf("L₁(x) = 6 × (x-1)(x-4)(x-5)/((3-1)(3-4)(3-5))\n");
    printf("       = 6 × (x-1)(x-4)(x-5)/((2)(-1)(-2))\n");
    printf("       = 6 × (x-1)(x-4)(x-5)/4\n");
    printf("       = 1.5(x-1)(x-4)(x-5)\n\n");

    // L₂(x)
    printf("L₂(x) = 24 × (x-1)(x-3)(x-5)/((4-1)(4-3)(4-5))\n");
    printf("       = 24 × (x-1)(x-3)(x-5)/((3)(1)(-1))\n");
    printf("       = 24 × (x-1)(x-3)(x-5)/(-3)\n");
    printf("       = -8(x-1)(x-3)(x-5)\n\n");

    // L₃(x)
    printf("L₃(x) = 60 × (x-1)(x-3)(x-4)/((5-1)(5-3)(5-4))\n");
    printf("       = 60 × (x-1)(x-3)(x-4)/((4)(2)(1))\n");
    printf("       = 60 × (x-1)(x-3)(x-4)/8\n");
    printf("       = 7.5(x-1)(x-3)(x-4)\n\n");

    printf("Portanto:\n");
    printf("P(x) = 1.5(x-1)(x-4)(x-5) - 8(x-1)(x-3)(x-5) + 7.5(x-1)(x-3)(x-4)\n");
    printf("P(x) = (x-1)[1.5(x-4)(x-5) - 8(x-3)(x-5) + 7.5(x-3)(x-4)]\n\n");

    // Expandindo para verificar se é um polinômio conhecido
    printf("Expandindo completamente:\n");
    printf("1.5(x-4)(x-5) = 1.5(x² - 9x + 20) = 1.5x² - 13.5x + 30\n");
    printf("-8(x-3)(x-5) = -8(x² - 8x + 15) = -8x² + 64x - 120\n");
    printf("7.5(x-3)(x-4) = 7.5(x² - 7x + 12) = 7.5x² - 52.5x + 90\n\n");

    printf("Somando: (1.5 - 8 + 7.5)x² + (-13.5 + 64 - 52.5)x + (30 - 120 + 90)\n");
    printf("= x² - 2x + 0 = x² - 2x = x(x - 2)\n\n");

    printf("Multiplicando por (x-1): P(x) = (x-1)x(x-2) = x(x-1)(x-2)\n");
    printf("Expandindo: P(x) = x(x² - 3x + 2) = x³ - 3x² + 2x\n\n");

    // b) Calcular f(3.5)
    printf("b) Calculando f(3.5) usando interpolacao de Lagrange:\n\n");

    double resultado = 0.0;

    for (int i = 0; i < n; i++) {
        double produto = fx[i];
        printf("L_%d(3.5) = %.0f", i, fx[i]);

        for (int j = 0; j < n; j++) {
            if (i != j) {
                double fator = (valor - x[j]) / (x[i] - x[j]);
                produto *= fator;
                printf(" × (3.5 - %.0f)/(%.0f - %.0f)", x[j], x[i], x[j]);
            }
        }

        printf(" = %.6f\n", produto);
        resultado += produto;
    }

    printf("\nP(3.5) = %.6f\n", resultado);

    // Verificação usando o polinômio expandido P(x) = x³ - 3x² + 2x
    double verificacao = pow(valor, 3) - 3 * pow(valor, 2) + 2 * valor;
    printf("\nVerificacao usando P(x) = x³ - 3x² + 2x:\n");
    printf("P(3.5) = (3.5)³ - 3(3.5)² + 2(3.5)\n");
    printf("P(3.5) = 42.875 - 36.75 + 7 = 13.125\n");

    // Observação sobre o padrão dos dados
    printf("\nObservacao interessante:\n");
    printf("Analisando os dados: f(1)=0, f(3)=6, f(4)=24, f(5)=60\n");
    printf("Nota-se que f(x) = x(x-1)(x-2), que e exatamente nosso polinomio!\n");
    printf("Verificando: f(1)=1×0×(-1)=0 ✓\n");
    printf("            f(3)=3×2×1=6 ✓\n");
    printf("            f(4)=4×3×2=24 ✓\n");
    printf("            f(5)=5×4×3=60 ✓\n");

    printf("\n==============================================\n");
    printf("RESPOSTA:\n");
    printf("a) P(x) = x(x-1)(x-2) = x³ - 3x² + 2x\n");
    printf("b) f(3.5) = %.3f\n", resultado);
    printf("==============================================\n");

    return 0;
}