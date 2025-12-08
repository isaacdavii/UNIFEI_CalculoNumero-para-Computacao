/*

Cálculo Numérico para Computação - CMAC05

Programa para encontrar raízes de funções usando o Método de Newton-Raphson

Objetivo:
    1. Localizar raízes com tabela de sinais (intervalos de 0.5).
    2. Calcular nº de iterações da bisseção com precisão 1e-2.
    3. Encontrar a menor raiz em módulo com bisseção e posição falsa.

Para compilar e rodar o programa (LINUX):
    gcc -Wall -O2 exe02.c -lm -o exe02
    ./exe02

*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Modificar essa parte para alterar a função
double funcao(double x) {
    return pow(2, x) - 2 * x * x + 1;
}

// Modificar essa parte para alterar a derivada da função
double derivada(double x) {
    return pow(2, x) * log(2) - 4 * x;
}

int main() {
    double x, x1, precisao1, precisao2;
    int c = 0; // Contador de iterações
    int iteracoes; // Quantidade de iterações digitadas pelo usuário

    printf("Entre com a aproximacao inicial: ");
    scanf("%lf", &x);
    printf("Entre com a primeira precisao: ");
    scanf("%lf", &precisao1);
    printf("Entre com a segunda precisao: ");
    scanf("%lf", &precisao2);
    printf("Digite a quantidade de iteracoes: ");
    scanf("%d", &iteracoes);
    printf("\n\n");
    
    // Critério de parada com número máximo de iterações
    while (c < iteracoes) {
        double d = derivada(x);
        if (fabs(d) < 1e-9) { // Verifica se a derivada é próxima de zero
            printf("ERRO: Derivada proxima de zero em x = %lf. O metodo de Newton-Raphson falhou.\n", x);
            return 1; // Encerra o programa com um código de erro
        }
        x1 = x - (funcao(x) / d); // Fórmula do Método de Newton-Raphson

        if (fabs(x1 - x) < precisao2 || fabs(funcao(x)) < precisao1 || fabs(funcao(x1)) < precisao1)
            break;

        x = x1;

        c++;
    }

    printf("Raiz encontrada em: %lf\nQuantidade de Iteracoes: %d\n", x1, c);
    return 0;
}
