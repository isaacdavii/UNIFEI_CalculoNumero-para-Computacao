/*

Cálculo Numérico para Computação - CMAC05

Método de Gauss-Seidel para Resolução de Sistemas Lineares

Objetivo:
    1. Resolver sistemas lineares pelo método iterativo de Gauss-Seidel
    2. Verificar critério de convergência (diagonal dominante)
    3. Mostrar todas as iterações até atingir a precisão desejada
    4. Comparar com a solução esperada (se fornecida)

Compilar e execução (LINUX):
    gcc -Wall gauss_seidel.c -o gauss_seidel -lm
    ./gauss_seidel

*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 10 // Tamanho máximo da matriz
#define MAX_ITER 1000 // Número máximo de iterações padrão

// Função para imprimir matriz aumentada
void imprimeMatriz(double A[MAX_SIZE][MAX_SIZE], double b[MAX_SIZE], int n) {
    printf("\nMatriz do sistema [A|b]:\n");
    for (int i = 0; i < n; i++) {
        printf("[ ");
        for (int j = 0; j < n; j++) {
            printf("%8.4f ", A[i][j]);
        }
        printf("| %8.4f ]\n", b[i]);
    }
    printf("\n");
}

// Função para imprimir vetor solução
void imprimeVetor(double x[MAX_SIZE], int n, int iter) {
    printf("Iteracao %3d: [ ", iter);
    for (int i = 0; i < n; i++) {
        printf("x%d = %10.6f ", i + 1, x[i]);
    }
    printf("]\n");
}

// Verifica se a matriz é diagonalmente dominante
int verificaDiagonalDominante(double A[MAX_SIZE][MAX_SIZE], int n) {
    for (int i = 0; i < n; i++) {
        double soma = 0.0;
        for (int j = 0; j < n; j++) {
            if (i != j) {
                soma += fabs(A[i][j]);
            }
        }
        if (fabs(A[i][i]) <= soma) {
            return 0; // Não é diagonalmente dominante
        }
    }
    return 1; // É diagonalmente dominante
}

// Calcula a norma infinito do vetor (maior valor absoluto)
double normaInfinito(double v[MAX_SIZE], int n) {
    double max = fabs(v[0]);
    for (int i = 1; i < n; i++) {
        if (fabs(v[i]) > max) {
            max = fabs(v[i]);
        }
    }
    return max;
}

// Calcula o erro relativo máximo
double erroRelativo(double x_novo[MAX_SIZE], double x_velho[MAX_SIZE], int n) {
    double max_erro = 0.0;
    for (int i = 0; i < n; i++) {
        double erro;
        if (fabs(x_novo[i]) > 1e-10) {
            erro = fabs(x_novo[i] - x_velho[i]) / fabs(x_novo[i]);
        } else {
            erro = fabs(x_novo[i] - x_velho[i]);
        }
        if (erro > max_erro) {
            max_erro = erro;
        }
    }
    return max_erro;
}

// Método de Gauss-Seidel
int gaussSeidel(double A[MAX_SIZE][MAX_SIZE], double b[MAX_SIZE], 
                double x[MAX_SIZE], int n, double tolerancia, int max_iter) {
    
    double x_velho[MAX_SIZE];
    int iter = 0;
    double erro;

    // Chute inicial (pode ser modificado)
    printf("Aproximacao inicial: [ ");
    for (int i = 0; i < n; i++) {
        x[i] = 0.0;  // Chute inicial zero
        printf("x%d = %.2f ", i + 1, x[i]);
    }
    printf("]\n\n");

    printf("=== ITERACOES DO METODO DE GAUSS-SEIDEL ===\n\n");

    do {
        // Salva valores anteriores
        for (int i = 0; i < n; i++) {
            x_velho[i] = x[i];
        }

        // Atualiza cada variável usando Gauss-Seidel
        for (int i = 0; i < n; i++) {
            double soma = b[i];
            
            // Usa valores já atualizados (característica do Gauss-Seidel)
            for (int j = 0; j < n; j++) {
                if (i != j) {
                    soma -= A[i][j] * x[j];
                }
            }
            
            x[i] = soma / A[i][i];
        }

        iter++;
        
        // Calcula o erro relativo
        erro = erroRelativo(x, x_velho, n);
        
        // Imprime iteração atual
        imprimeVetor(x, n, iter);

        // Verifica convergência
        if (erro < tolerancia) {
            printf("\n>>> Convergencia atingida! Erro relativo: %.10f\n", erro);
            return iter;
        }

        // Verifica número máximo de iterações
        if (iter >= max_iter) {
            printf("\n>>> Numero maximo de iteracoes atingido!\n");
            printf(">>> Erro relativo final: %.10f\n", erro);
            return -iter; // Retorna negativo para indicar não convergência
        }

    } while (1);

    return iter;
}

// Verifica a solução calculando o resíduo
void verificaSolucao(double A[MAX_SIZE][MAX_SIZE], double b[MAX_SIZE], 
                     double x[MAX_SIZE], int n) {
    printf("\n=== VERIFICACAO DA SOLUCAO ===\n\n");
    printf("Residuo (Ax - b):\n");
    
    double max_residuo = 0.0;
    for (int i = 0; i < n; i++) {
        double soma = 0.0;
        for (int j = 0; j < n; j++) {
            soma += A[i][j] * x[j];
        }
        double residuo = soma - b[i];
        printf("Equacao %d: %.10f\n", i + 1, residuo);
        
        if (fabs(residuo) > max_residuo) {
            max_residuo = fabs(residuo);
        }
    }
    printf("\nResiduo maximo: %.10f\n", max_residuo);
}

int main() {
    int n;
    double A[MAX_SIZE][MAX_SIZE];
    double b[MAX_SIZE];
    double x[MAX_SIZE];
    double tolerancia;
    int max_iter;
    int opcao;

    printf("╔══════════════════════════════════════════════════════╗\n");
    printf("║     METODO DE GAUSS-SEIDEL - SISTEMAS LINEARES       ║\n");
    printf("╚══════════════════════════════════════════════════════╝\n\n");

    printf("Digite o tamanho do sistema (maximo %d): ", MAX_SIZE);
    scanf("%d", &n);

    if (n <= 0 || n > MAX_SIZE) {
        printf("Erro: tamanho invalido!\n");
        return 1;
    }

    printf("\n=== ENTRADA DE DADOS ===\n\n");
    printf("Digite a tolerancia (ex: 0.0001): ");
    scanf("%lf", &tolerancia);

    printf("Digite o numero maximo de iteracoes (ex: 100): ");
    scanf("%d", &max_iter);

    printf("\nDigite a matriz A (coeficientes) - %d x %d:\n", n, n);
    for (int i = 0; i < n; i++) {
        printf("Linha %d: ", i + 1);
        for (int j = 0; j < n; j++) {
            scanf("%lf", &A[i][j]);
        }
    }

    printf("\nDigite o vetor b (termos independentes) - %d valores:\n", n);
    for (int i = 0; i < n; i++) {
        printf("b[%d]: ", i+1);
        scanf("%lf", &b[i]);
    }

    // Imprime o sistema
    imprimeMatriz(A, b, n);

    // Verifica diagonal dominante
    printf("=== VERIFICAÇÃO DE CONVERGÊNCIA ===\n\n");
    if (verificaDiagonalDominante(A, n)) {
        printf("✓ A matriz e DIAGONALMENTE DOMINANTE\n");
        printf("✓ O metodo de Gauss-Seidel CONVERGE para este sistema!\n\n");
    } else {
        printf("⚠ AVISO: A matriz NAO e diagonalmente dominante\n");
        printf("⚠ A convergência NAO esta garantida!\n");
        printf("\nDeseja continuar mesmo assim? (1-Sim, 0-Nao): ");
        scanf("%d", &opcao);
        if (opcao != 1) {
            printf("Programa encerrado.\n");
            return 0;
        }
        printf("\n");
    }

    // Aplica o método de Gauss-Seidel
    int iteracoes = gaussSeidel(A, b, x, n, tolerancia, max_iter);

    // Resultado final
    printf("\n");
    printf("╔══════════════════════════════════════════════════════╗\n");
    printf("║                   SOLUÇÃO FINAL                      ║\n");
    printf("╚══════════════════════════════════════════════════════╝\n\n");

    for (int i = 0; i < n; i++) {
        printf("x%d = %.10f\n", i + 1, x[i]);
    }

    if (iteracoes > 0) {
        printf("\nNumero de iteracoes: %d\n", iteracoes);
    } else {
        printf("\nNao convergiu em %d iteracoes\n", max_iter);
    }

    // Verifica a solução
    verificaSolucao(A, b, x, n);

    return 0;
}
