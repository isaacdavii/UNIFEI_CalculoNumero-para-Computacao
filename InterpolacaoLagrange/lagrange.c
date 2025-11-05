/*

Cálculo Numérico para Computação - CMAC05

Método dos Polinômios de Lagrange para Interpolação

Objetivo:
    1. Calcular os coeficientes de um polinômio interpolador pelo método dos polinômios de Lagrange, considerando no máximo 10 pontos.
    2. Permitir a entrada dos pontos manualmente ou via arquivo.
    3. Calcular o valor do polinômio interpolador em um ponto específico, verificando se está dentro do intervalo dos dados.

Compilar e execução (LINUX):
    gcc -Wall lagrange.c -o lagrange -lm
    ./lagrange

*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_PONTOS 10 // Máximo de pontos para interpolação

typedef struct {
    double x[MAX_PONTOS];
    double fx[MAX_PONTOS];
    int n;
} Pontos;

double lagrange_interpolacao(Pontos *pontos, double valor) {
    double resultado = 0.0;
    int i, j;

    printf("\nCalculo da interpolacao de Lagrange para x = %.4f:\n", valor);
    printf("-----------------------------------------------\n");

    for (i = 0; i < pontos->n; i++) {
        double produto = pontos->fx[i];
        printf("L_%d(x) = %.4f", i, pontos->fx[i]);

        for (j = 0; j < pontos->n; j++) {
            if (i != j) {
                produto *= (valor - pontos->x[j]) / (pontos->x[i] - pontos->x[j]);
                printf(" * (%.4f - %.4f)/(%.4f - %.4f)",
                       valor, pontos->x[j], pontos->x[i], pontos->x[j]);
            }
        }

        printf(" = %.6f\n", produto);
        resultado += produto;
    }

    printf("-----------------------------------------------\n");
    printf("P(%.4f) = %.6f\n", valor, resultado);

    return resultado;
}

void mostrar_polinomio_lagrange(Pontos *pontos) {
    int i, j;

    printf("\nPolinomio interpolador de Lagrange:\n");
    printf("P(x) = ");
    
    for (i = 0; i < pontos->n; i++) {
        if (i > 0)
            printf(" + ");
        printf("(%.4f)", pontos->fx[i]);

        for (j = 0; j < pontos->n; j++) {
            if (i != j) {
                printf(" * (x - %.4f)/(%.4f - %.4f)",
                       pontos->x[j], pontos->x[i], pontos->x[j]);
            }
        }
    }
    printf("\n\n");
}

// Função para verificar se valor está no intervalo
int verificar_intervalo(Pontos *pontos, double valor) {
    double min = pontos->x[0], max = pontos->x[0];
    int i;

    for (i = 1; i < pontos->n; i++) {
        if (pontos->x[i] < min)
            min = pontos->x[i];
        if (pontos->x[i] > max)
            max = pontos->x[i];
    }

    printf("Intervalo dos dados: [%.4f, %.4f]\n", min, max);

    if (valor < min || valor > max) {
        printf("AVISO: O valor %.4f esta fora do intervalo de interpolacao!\n", valor);
        printf("A interpolacao pode ser imprecisa.\n");
        return 0;
    }

    return 1;
}

// Função para entrada manual de dados 
void entrada_manual(Pontos *pontos) {
    int i;

    printf("Digite o numero de pontos (máximo %d): ", MAX_PONTOS);
    scanf("%d", &pontos->n);

    if (pontos->n > MAX_PONTOS) {
        printf("Numero de pontos excede o maximo permitido. Limitando a %d.\n", MAX_PONTOS);
        pontos->n = MAX_PONTOS;
    }

    printf("\nDigite os pontos (x, f(x)):\n");
    for (i = 0; i < pontos->n; i++) {
        printf("Ponto %d - x[%d]: ", i + 1, i);
        scanf("%lf", &pontos->x[i]);
        printf("Ponto %d - f(x[%d]): ", i + 1, i);
        scanf("%lf", &pontos->fx[i]);
    }
}

// Função para entrada por arquivo 
void entrada_arquivo(Pontos *pontos, char *nome_arquivo) {
    FILE *arquivo = fopen(nome_arquivo, "r");
    int i;

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo %s\n", nome_arquivo);
        return;
    }

    fscanf(arquivo, "%d", &pontos->n);

    printf("Lendo %d pontos do arquivo %s:\n", pontos->n, nome_arquivo);
    for (i = 0; i < pontos->n; i++) {
        fscanf(arquivo, "%lf %lf", &pontos->x[i], &pontos->fx[i]);
        printf("Ponto %d: (%.4f, %.4f)\n", i + 1, pontos->x[i], pontos->fx[i]);
    }

    fclose(arquivo);
}

int main() {
    Pontos pontos;
    double valor_interpolacao;
    int opcao;
    char nome_arquivo[100];

    printf("==============================================\n");
    printf("       PROGRAMA DE INTERPOLACAO    \n");
    printf("==============================================\n\n");

    printf("Escolha a forma de entrada dos dados:\n");
    printf("1 - Entrada manual\n");
    printf("2 - Leitura de arquivo\n");
    printf("Opção: ");
    scanf("%d", &opcao);

    switch (opcao) {
    case 1:
        entrada_manual(&pontos);
        break;
    case 2:
        printf("Digite o nome do arquivo: ");
        scanf("%s", nome_arquivo);
        entrada_arquivo(&pontos, nome_arquivo);
        break;
    default:
        printf("Opcao invalida. Usando entrada manual.\n");
        entrada_manual(&pontos);
    }

    printf("\nDigite o valor de x para interpolacao: ");
    scanf("%lf", &valor_interpolacao);

    verificar_intervalo(&pontos, valor_interpolacao);

    mostrar_polinomio_lagrange(&pontos);

    double resultado = lagrange_interpolacao(&pontos, valor_interpolacao);

    printf("\n==============================================\n");
    printf("RESULTADO FINAL: P(%.4f) = %.6f\n", valor_interpolacao, resultado);
    printf("==============================================\n");

    return 0;
}