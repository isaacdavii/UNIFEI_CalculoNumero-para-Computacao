/*

Cálculo Numérico para Computação – CMAC05

Programa para ajuste de curvas pelo método dos Mínimos Quadrados Discreto

Objetivo:
  - Ajustar um conjunto de pontos (x_i, y_i) a um polinômio de grau m (0 a 3)
  - Calcular os coeficientes do polinômio ajustado
  - Analisar os resíduos e o desvio padrão do ajuste

Compilação e execução (LINUX): 
    gcc minimos_quadrados.c -o minimos_quadrados -lm
    ./minimos_quadrados

*/

#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#define MAX_N 100 // Máximo número de pontos
#define MAX_M 3 // Máximo grau do polinômio

// Função para resolver sistema linear por eliminação de Gauss
void eliminacao_gauss(double A[][MAX_M + 2], double b[], double x[], int n) {
    int i, j, k;
    double factor, sum;

    // Eliminação progressiva
    for (k = 0; k < n - 1; k++) {
        for (i = k + 1; i < n; i++) {
            factor = A[i][k] / A[k][k];
            for (j = k; j < n; j++) {
                A[i][j] -= factor * A[k][j];
            }
            b[i] -= factor * b[k];
        }
    }

    // Substituição regressiva
    for (i = n - 1; i >= 0; i--) {
        sum = 0.0;
        for (j = i + 1; j < n; j++) {
            sum += A[i][j] * x[j];
        }
        x[i] = (b[i] - sum) / A[i][i];
    }
}

// Função para calcular potências
double potencia(double base, int exp) {
    if (exp == 0)
        return 1.0;
    double result = 1.0;
    for (int i = 0; i < exp; i++) {
        result *= base;
    }
    return result;
}

// Função para calcular o valor do polinômio
double valor_polinomial(double coef[], int m, double x) {
    double result = 0.0;
    for (int i = 0; i <= m; i++) {
        result += coef[i] * potencia(x, i);
    }
    return result;
}

int main() {
    double x[MAX_N], y[MAX_N];
    double A[MAX_M + 2][MAX_M + 2], b[MAX_M + 2], coef[MAX_M + 2];
    double sum[2 * MAX_M + 2];
    double SUMres, res, y_estimate;
    int n, m, i, j;
    char input_mode;
    char filename[100];
    FILE *file;

    printf("========================================\n");
    printf("   METODO DOS MINIMOS QUADRADOS\n");
    printf("   Ajuste Polinomial (grau 0 a 3)\n");
    printf("========================================\n\n");

    // Verificar modo de entrada
    printf("Deseja ler os dados de arquivo? (s/n): ");
    scanf(" %c", &input_mode);

    // Ler número de pontos
    printf("Digite o numero de pontos (n <= %d): ", MAX_N);
    scanf("%d", &n);

    if (n <= 0 || n > MAX_N) {
        printf("ERRO: Numero de pontos invalido! Deve estar entre 1 e %d.\n", MAX_N);
        return 1;
    }

    // Ler grau do polinômio
    printf("Digite o grau do polinomio (m <= %d): ", MAX_M);
    scanf("%d", &m);

    if (m < 0 || m > MAX_M) {
        printf("ERRO: Grau do polinomio invalido! Deve estar entre 0 e %d.\n", MAX_M);
        return 1;
    }

    if (m >= n) {
        printf("AVISO: O grau do polinomio deve ser menor que o numero de pontos!\n");
        printf("       Recomenda-se m < n para um ajuste adequado.\n");
    }

    // Ler pontos
    if (input_mode == 's' || input_mode == 'S') {
        printf("Digite o nome do arquivo: ");
        scanf("%s", filename);
        file = fopen(filename, "r");
        if (file == NULL) {
            printf("ERRO: Nao foi possivel abrir o arquivo!\n");
            return 1;
        }
        printf("\nLendo pontos do arquivo...\n");
        for (i = 0; i < n; i++) {
            if (fscanf(file, "%lf %lf", &x[i], &y[i]) != 2) {
                printf("ERRO: Formato invalido no arquivo!\n");
                fclose(file);
                return 1;
            }
        }
        fclose(file);
    } else {
        printf("\nDigite os %d pontos (x y):\n", n);
        for (i = 0; i < n; i++) {
            printf("Ponto %d: ", i + 1);
            scanf("%lf %lf", &x[i], &y[i]);
        }
    }

    // Inicializar somas
    for (i = 0; i <= 2 * m; i++) {
        sum[i] = 0.0;
    }

    // Calcular somas das potências de x
    for (i = 0; i < n; i++) {
        for (j = 0; j <= 2 * m; j++) {
            sum[j] += potencia(x[i], j);
        }
    }

    // Montar matriz A do sistema normal
    for (i = 0; i <= m; i++) {
        for (j = 0; j <= m; j++) {
            A[i][j] = sum[i + j];
        }
    }

    // Calcular vetor b
    for (i = 0; i <= m; i++) {
        b[i] = 0.0;
        for (j = 0; j < n; j++) {
            b[i] += y[j] * potencia(x[j], i);
        }
    }

    // Resolver sistema linear
    eliminacao_gauss(A, b, coef, m + 1);

    // Exibir resultados
    printf("\n========================================\n");
    printf("      POLINOMIO AJUSTADO (grau %d):\n", m);
    printf("========================================\n");
    printf("h(x) = ");
    for (i = 0; i <= m; i++) {
        if (i == 0) {
            printf("%.4lf", coef[i]);
        } else if (i == 1) {
            printf(" %+.4lf*x", coef[i]);
        } else {
            printf(" %+.4lf*x^%d", coef[i], i);
        }
    }
    printf("\n\n");

    printf("Coeficientes:\n");
    for (i = 0; i <= m; i++) {
        printf("  a%d = %.4lf\n", i + 1, coef[i]);
    }

    // Calcular resíduos e soma residual
    printf("\n========================================\n");
    printf("         ANALISE DE RESIDUOS:\n");
    printf("========================================\n");
    printf("%-8s %-10s %-12s %-12s %-12s\n", "i", "x", "y (real)", "y (ajust)", "Residuo");
    printf("--------------------------------------------------------\n");

    SUMres = 0;
    for (i = 0; i < n; i++) {
        y_estimate = valor_polinomial(coef, m, x[i]);
        res = y[i] - y_estimate;
        SUMres += res * res;
        printf("%-8d %-10.4lf %-12.4lf %-12.4lf %+.4lf\n",
               i + 1, x[i], y[i], y_estimate, res);
    }

    printf("--------------------------------------------------------\n");
    printf("Soma dos quadrados dos residuos: %.4lf\n", SUMres);
    printf("Desvio padrao: %.4lf\n", sqrt(SUMres / (n - m - 1)));
    printf("\n========================================\n");

    // Salvar resultados em arquivo
    file = fopen("resultado_minimos_quadrados.txt", "w");
    if (file != NULL) {
        fprintf(file, "METODO DOS MINIMOS QUADRADOS\n");
        fprintf(file, "Numero de pontos: %d\n", n);
        fprintf(file, "Grau do polinomio: %d\n\n", m);

        fprintf(file, "Polinomio ajustado:\nh(x) = ");
        for (i = 0; i <= m; i++) {
            if (i == 0) {
                fprintf(file, "%.4lf", coef[i]);
            } else if (i == 1) {
                fprintf(file, " %+.4lf*x", coef[i]);
            } else {
                fprintf(file, " %+.4lf*x^%d", coef[i], i);
            }
        }
        fprintf(file, "\n\nCoeficientes:\n");
        for (i = 0; i <= m; i++) {
            fprintf(file, "a%d = %.4lf\n", i + 1, coef[i]);
        }

        fprintf(file, "\nSoma dos quadrados dos residuos: %.4lf\n", SUMres);
        fclose(file);
        printf("Resultados salvos em 'resultado_minimos_quadrados.txt'\n\n");
    }

    return 0;
}
