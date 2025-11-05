/*
Exercício 6: Calcular e^3.1 usando interpolação polinomial
Tabela: x = [2.4, 2.6, 2.8, 3.0, 3.2, 3.4, 3.6, 3.8]
        f(x) = [11.02, 13.46, 16.44, 20.08, 24.53, 29.96, 36.59, 44.70]
Escolher 3 pontos que contêm o valor a ser interpolado (3.1)
*/

#include <stdio.h>
#include <math.h>

int main() {
    printf("==============================================\n");
    printf("    EXERCICIO 6 - Calcular e^3.1             \n");
    printf("==============================================\n\n");

    // Dados da tabela completa
    double x_completo[] = {2.4, 2.6, 2.8, 3.0, 3.2, 3.4, 3.6, 3.8};
    double fx_completo[] = {11.02, 13.46, 16.44, 20.08, 24.53, 29.96, 36.59, 44.70};
    int n_completo = 8;
    double valor = 3.1;

    printf("Tabela completa:\n");
    printf("x   | f(x)\n");
    printf("----|------\n");
    for (int i = 0; i < n_completo; i++) {
        printf("%.1f | %.2f\n", x_completo[i], fx_completo[i]);
    }
    printf("\n");

    // Escolher 3 pontos que contêm o valor 3.1
    // Pontos: x = 3.0, 3.2, 3.4 (o valor 3.1 está entre 3.0 e 3.2)
    double x[] = {3.0, 3.2, 3.4};
    double fx[] = {20.08, 24.53, 29.96};
    int n = 3;

    printf("Pontos escolhidos para interpolacao (contem x = 3.1):\n");
    printf("x   | f(x)\n");
    printf("----|------\n");
    for (int i = 0; i < n; i++) {
        printf("%.1f | %.2f\n", x[i], fx[i]);
    }
    printf("\n");

    // Calcular interpolação de Lagrange
    printf("Calculando e^3.1 usando interpolacao de Lagrange:\n\n");

    double resultado = 0.0;

    for (int i = 0; i < n; i++) {
        double produto = fx[i];
        printf("L_%d(3.1) = %.2f", i, fx[i]);

        double denominador = 1.0;
        double numerador = 1.0;

        for (int j = 0; j < n; j++) {
            if (i != j) {
                numerador *= (valor - x[j]);
                denominador *= (x[i] - x[j]);
                printf(" × (3.1 - %.1f)/(%.1f - %.1f)", x[j], x[i], x[j]);
            }
        }

        produto = fx[i] * numerador / denominador;
        printf(" = %.6f\n", produto);
        resultado += produto;
    }

    printf("\nP(3.1) = %.6f\n\n", resultado);

    // Calcular valor real de e^3.1
    double valor_real = exp(3.1);
    printf("Valor real de e^3.1 = %.6f\n", valor_real);

    // Calcular erro
    double erro_absoluto = fabs(resultado - valor_real);
    double erro_relativo = (erro_absoluto / valor_real) * 100;

    printf("\nComparação dos resultados:\n");
    printf("Valor interpolado: %.6f\n", resultado);
    printf("Valor real:        %.6f\n", valor_real);
    printf("Erro absoluto:     %.6f\n", erro_absoluto);
    printf("Erro relativo:     %.6f%%\n", erro_relativo);

    // Mostrar o polinômio de Lagrange
    printf("\nPolinomio de Lagrange P(x):\n");
    printf("P(x) = 20.08 × (x-3.2)(x-3.4)/((3.0-3.2)(3.0-3.4))\n");
    printf("     + 24.53 × (x-3.0)(x-3.4)/((3.2-3.0)(3.2-3.4))\n");
    printf("     + 29.96 × (x-3.0)(x-3.2)/((3.4-3.0)(3.4-3.2))\n\n");

    printf("Simplificando:\n");
    printf("P(x) = 20.08 × (x-3.2)(x-3.4)/((-0.2)(-0.4))\n");
    printf("     + 24.53 × (x-3.0)(x-3.4)/((0.2)(-0.2))\n");
    printf("     + 29.96 × (x-3.0)(x-3.2)/((0.4)(0.2))\n\n");

    printf("P(x) = 251(x-3.2)(x-3.4) - 613.25(x-3.0)(x-3.4) + 374.5(x-3.0)(x-3.2)\n");

    // Verificação detalhada dos cálculos
    printf("\nVerificacao detalhada para x = 3.1:\n");

    // Termo 1
    double t1_num = (3.1 - 3.2) * (3.1 - 3.4);
    double t1_den = (3.0 - 3.2) * (3.0 - 3.4);
    double t1 = 20.08 * t1_num / t1_den;
    printf("Termo 1: 20.08 × (3.1-3.2)(3.1-3.4)/(3.0-3.2)(3.0-3.4)\n");
    printf("       = 20.08 × (-0.1)(-0.3)/((-0.2)(-0.4))\n");
    printf("       = 20.08 × 0.03/0.08 = 20.08 × 0.375 = %.6f\n\n", t1);

    // Termo 2
    double t2_num = (3.1 - 3.0) * (3.1 - 3.4);
    double t2_den = (3.2 - 3.0) * (3.2 - 3.4);
    double t2 = 24.53 * t2_num / t2_den;
    printf("Termo 2: 24.53 × (3.1-3.0)(3.1-3.4)/(3.2-3.0)(3.2-3.4)\n");
    printf("       = 24.53 × (0.1)(-0.3)/((0.2)(-0.2))\n");
    printf("       = 24.53 × (-0.03)/(-0.04) = 24.53 × 0.75 = %.6f\n\n", t2);

    // Termo 3
    double t3_num = (3.1 - 3.0) * (3.1 - 3.2);
    double t3_den = (3.4 - 3.0) * (3.4 - 3.2);
    double t3 = 29.96 * t3_num / t3_den;
    printf("Termo 3: 29.96 × (3.1-3.0)(3.1-3.2)/(3.4-3.0)(3.4-3.2)\n");
    printf("       = 29.96 × (0.1)(-0.1)/((0.4)(0.2))\n");
    printf("       = 29.96 × (-0.01)/0.08 = 29.96 × (-0.125) = %.6f\n\n", t3);

    double soma_verificacao = t1 + t2 + t3;
    printf("Soma: %.6f + %.6f + %.6f = %.6f\n", t1, t2, t3, soma_verificacao);

    printf("\n==============================================\n");
    printf("RESPOSTA:\n");
    printf("e^3.1 ≈ %.6f (interpolacao)\n", resultado);
    printf("e^3.1 = %.6f (valor real)\n", valor_real);
    printf("Erro relativo: %.6f%%\n", erro_relativo);
    printf("==============================================\n");

    return 0;
}