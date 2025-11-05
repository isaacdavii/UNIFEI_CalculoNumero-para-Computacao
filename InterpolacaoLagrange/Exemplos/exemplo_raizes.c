/*
Exercício 7: Encontrar raiz da equação x - e^(-x) = 0 em [0,1]
usando a fórmula de Lagrange sobre três pontos
*/

#include <stdio.h>
#include <math.h>

int main() {
    printf("==============================================\n");
    printf("  EXERCICIO 7 - Raiz de x - e^(-x) = 0      \n");
    printf("==============================================\n\n");

    printf("Equacao: x - e^(-x) = 0\n");
    printf("Equivalente a: x = e^(-x)\n");
    printf("Intervalo: [0, 1]\n\n");

    // Primeiro, criar uma tabela de valores para f(x) = x - e^(-x)
    printf("Criando tabela de valores para f(x) = x - e^(-x):\n");
    printf("x    | e^(-x)  | f(x) = x - e^(-x)\n");
    printf("-----|---------|------------------\n");

    double x_valores[] = {0.0, 0.5, 1.0};
    double f_valores[3];
    int n = 3;

    for (int i = 0; i < n; i++) {
        double exp_negx = exp(-x_valores[i]);
        f_valores[i] = x_valores[i] - exp_negx;
        printf("%.1f  | %.6f | %.6f\n", x_valores[i], exp_negx, f_valores[i]);
    }
    printf("\n");

    printf("Observamos que:\n");
    printf("f(0) = 0 - e^0 = 0 - 1 = -1 < 0\n");
    printf("f(1) = 1 - e^(-1) = 1 - 0.368 = 0.632 > 0\n");
    printf("Como f(0) < 0 e f(1) > 0, existe raiz no intervalo [0,1]\n\n");

    // Construir polinômio de Lagrange para f(x)
    printf("Construindo polinomio de Lagrange P(x) para f(x) = x - e^(-x):\n\n");

    // Mostrar o polinômio
    printf("P(x) = f(0)L₀(x) + f(0.5)L₁(x) + f(1)L₂(x)\n");
    printf("P(x) = (-1)L₀(x) + (-0.106531)L₁(x) + (0.632121)L₂(x)\n\n");

    // Calcular os polinômios de Lagrange
    printf("Onde:\n");
    printf("L₀(x) = (x-0.5)(x-1)/((0-0.5)(0-1)) = (x-0.5)(x-1)/(0.5) = 2(x-0.5)(x-1)\n");
    printf("L₁(x) = (x-0)(x-1)/((0.5-0)(0.5-1)) = x(x-1)/(-0.25) = -4x(x-1)\n");
    printf("L₂(x) = (x-0)(x-0.5)/((1-0)(1-0.5)) = x(x-0.5)/0.5 = 2x(x-0.5)\n\n");

    printf("Substituindo:\n");
    printf("P(x) = -1 × 2(x-0.5)(x-1) + (-0.106531) × (-4x(x-1)) + 0.632121 × 2x(x-0.5)\n");
    printf("P(x) = -2(x-0.5)(x-1) + 0.426124x(x-1) + 1.264242x(x-0.5)\n\n");

    // Expandir o polinômio
    printf("Expandindo:\n");
    printf("-2(x-0.5)(x-1) = -2(x² - 1.5x + 0.5) = -2x² + 3x - 1\n");
    printf("0.426124x(x-1) = 0.426124x² - 0.426124x\n");
    printf("1.264242x(x-0.5) = 1.264242x² - 0.632121x\n\n");

    printf("P(x) = -2x² + 3x - 1 + 0.426124x² - 0.426124x + 1.264242x² - 0.632121x\n");
    printf("P(x) = (-2 + 0.426124 + 1.264242)x² + (3 - 0.426124 - 0.632121)x - 1\n");
    printf("P(x) = -0.309634x² + 1.941755x - 1\n\n");

    // Encontrar a raiz do polinômio P(x) = 0
    printf("Para encontrar a raiz, resolvemos P(x) = 0:\n");
    printf("-0.309634x² + 1.941755x - 1 = 0\n\n");

    // Usar fórmula quadrática
    double a = -0.309634;
    double b = 1.941755;
    double c = -1.0;

    double discriminante = b * b - 4 * a * c;
    double raiz1 = (-b + sqrt(discriminante)) / (2 * a);
    double raiz2 = (-b - sqrt(discriminante)) / (2 * a);

    printf("Usando a formula quadratica:\n");
    printf("x = [-b ± √(b² - 4ac)] / 2a\n");
    printf("x = [%.6f ± √(%.6f)] / %.6f\n", -b, discriminante, 2 * a);
    printf("x = [%.6f ± %.6f] / %.6f\n", -b, sqrt(discriminante), 2 * a);
    printf("\nRaizes:\n");
    printf("x₁ = %.6f\n", raiz1);
    printf("x₂ = %.6f\n", raiz2);

    // Verificar qual raiz está no intervalo [0,1]
    printf("\nVerificando qual raiz esta no intervalo [0,1]:\n");
    if (raiz1 >= 0 && raiz1 <= 1) {
        printf("x₁ = %.6f esta no intervalo [0,1] ✓\n", raiz1);
    } else {
        printf("x₁ = %.6f NAO esta no intervalo [0,1]\n", raiz1);
    }

    if (raiz2 >= 0 && raiz2 <= 1) {
        printf("x₂ = %.6f esta no intervalo [0,1] ✓\n", raiz2);
    } else {
        printf("x₂ = %.6f NAO esta no intervalo [0,1]\n", raiz2);
    }

    // Determinar a raiz correta
    double raiz_correta = (raiz1 >= 0 && raiz1 <= 1) ? raiz1 : raiz2;

    // Verificar a solução
    printf("\nVerificacao da solucao x = %.6f:\n", raiz_correta);
    double verificacao = raiz_correta - exp(-raiz_correta);
    printf("f(%.6f) = %.6f - e^(-%.6f) = %.6f - %.6f = %.8f\n",
           raiz_correta, raiz_correta, raiz_correta, raiz_correta, exp(-raiz_correta), verificacao);

    // Calcular valor real usando método iterativo para comparação
    printf("\nPara comparacao, valor real da raiz (aproximado):\n");
    printf("Usando metodo iterativo x = e^(-x):\n");
    double x_real = 0.5; // chute inicial
    for (int i = 0; i < 10; i++) {
        x_real = exp(-x_real);
        printf("Iteracao %d: x = %.6f\n", i + 1, x_real);
    }

    double erro = fabs(raiz_correta - x_real);
    printf("\nComparacao:\n");
    printf("Raiz por Lagrange: %.6f\n", raiz_correta);
    printf("Raiz real:         %.6f\n", x_real);
    printf("Erro absoluto:     %.6f\n", erro);

    printf("\n==============================================\n");
    printf("RESPOSTA:\n");
    printf("A raiz da equacao x - e^(-x) = 0 no intervalo [0,1] e:\n");
    printf("x ≈ %.6f\n", raiz_correta);
    printf("==============================================\n");

    return 0;
}