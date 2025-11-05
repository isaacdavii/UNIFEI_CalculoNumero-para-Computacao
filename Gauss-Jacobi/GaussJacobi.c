/*

Cálculo Numérico para Computação

Método de Gauss-Jacobi para Sistemas Lineares

Objetivo:
    1. Resolver sistemas lineares pelo método iterativo de Gauss-Jacobi.
    2. Verificar convergência, analisar resíduo e normas, e comparar com o método de Gauss-Seidel.
    3. Mostrar todas as etapas: matriz inicial, iterações, solução e verificação.

Compilar e execução (LINUX):
    gcc -std=c99 -Wall -Wextra GaussJacobi.c -lm -o gaussjacobi
    ./gaussjacobi

*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>

#define MAX_DIM 20    // Dimensão máxima do sistema
#define MAX_ITER 1000 // Máximo de iterações padrão

// ============================================================================
// ESTRUTURAS DE DADOS
// ============================================================================

typedef struct {
    double **A; // Matriz dos coeficientes
    double *b;  // Vetor de termos independentes
    int n;      // Dimensão do sistema
} SistemaLinear;

typedef struct {
    double *x;         // Solução encontrada
    int iteracoes;     // Número de iterações
    bool convergiu;    // Flag de convergência
    double erro_final; // Erro final (norma infinito)
    double residuo;    // ||Ax - b|| (norma do resíduo)
} ResultadoIterativo;

// ============================================================================
// FUNÇÕES AUXILIARES - ALOCAÇÃO DE MEMÓRIA
// ============================================================================

double **alocar_matriz(int n) {
    double **mat = (double **)malloc(n * sizeof(double *));
    if (!mat) {
        fprintf(stderr, "Erro: falha ao alocar memoria para matriz.\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < n; i++) {
        mat[i] = (double *)calloc(n, sizeof(double));
        if (!mat[i]) {
            fprintf(stderr, "Erro: falha ao alocar memoria para linha da matriz.\n");
            exit(EXIT_FAILURE);
        }
    }
    return mat;
}

double *alocar_vetor(int n) {
    double *v = (double *)calloc(n, sizeof(double));
    if (!v) {
        fprintf(stderr, "Erro: falha ao alocar memoria para vetor.\n");
        exit(EXIT_FAILURE);
    }
    return v;
}

void liberar_matriz(double **mat, int n) {
    if (mat) {
        for (int i = 0; i < n; i++) {
            free(mat[i]);
        }
        free(mat);
    }
}

void liberar_vetor(double *v) {
    if (v) {
        free(v);
    }
}

void liberar_sistema(SistemaLinear *sistema) {
    liberar_matriz(sistema->A, sistema->n);
    liberar_vetor(sistema->b);
}

void liberar_resultado(ResultadoIterativo *resultado) {
    liberar_vetor(resultado->x);
}

// ============================================================================
// FUNÇÕES AUXILIARES - ENTRADA E VALIDAÇÃO
// ============================================================================

int ler_inteiro(const char *prompt, int min, int max) {
    int valor;
    char buffer[100];
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin)) {
            if (sscanf(buffer, "%d", &valor) == 1){
                if (valor >= min && valor <= max) {
                    return valor;
                }
                printf("⚠ Valor deve estar entre %d e %d.\n", min, max);
            } else {
                printf("⚠ Entrada invalida. Digite um numero inteiro.\n");
            }
        }
    }
}

double ler_double(const char *prompt) {
    double valor;
    char buffer[100];
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin)) {
            if (sscanf(buffer, "%lf", &valor) == 1) {
                if (isfinite(valor)) {
                    return valor;
                }
                printf("⚠ Valor invalido (NaN ou Inf).\n");
            } else {
                printf("⚠ Entrada invalida. Digite um numero.\n");
            }
        }
    }
}

void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

// ============================================================================
// FUNÇÕES AUXILIARES - NORMAS E CÁLCULOS
// ============================================================================

double norma_infinito(double *v, int n) {
    double max = 0.0;
    for (int i = 0; i < n; i++) {
        double abs_val = fabs(v[i]);
        if (abs_val > max) {
            max = abs_val;
        }
    }
    return max;
}

double calcular_residuo(SistemaLinear *sistema, double *x) {
    // Calcula ||Ax - b||_infinito
    double *r = alocar_vetor(sistema->n);

    // r = Ax - b
    for (int i = 0; i < sistema->n; i++) {
        r[i] = -sistema->b[i];
        for (int j = 0; j < sistema->n; j++) {
            r[i] += sistema->A[i][j] * x[j];
        }
    }

    double residuo = norma_infinito(r, sistema->n);
    liberar_vetor(r);
    return residuo;
}

// ============================================================================
// VERIFICAÇÃO DE CONVERGÊNCIA
// ============================================================================

bool verificar_diagonal_dominante_linhas(SistemaLinear *sistema) {
    // Critério: |a_ii| >= soma(|a_ij|) para j != i, para todo i
    // E pelo menos uma desigualdade estrita

    bool pelo_menos_uma_estrita = false;

    for (int i = 0; i < sistema->n; i++) {
        double diagonal = fabs(sistema->A[i][i]);
        double soma_fora_diagonal = 0.0;

        for (int j = 0; j < sistema->n; j++) {
            if (j != i) {
                soma_fora_diagonal += fabs(sistema->A[i][j]);
            }
        }

        if (diagonal < soma_fora_diagonal) {
            return false; // Não é diagonal dominante
        }

        if (diagonal > soma_fora_diagonal) {
            pelo_menos_uma_estrita = true;
        }
    }

    return pelo_menos_uma_estrita;
}

double *calcular_criterio_sassenfeld(SistemaLinear *sistema) {
    // Critério de Sassenfeld (mais refinado que diagonal dominante)
    // β_i = (1/|a_ii|) * [Σ(j<i)|a_ij|β_j + Σ(j>i)|a_ij|]
    // Convergência garantida se β_max < 1

    double *beta = alocar_vetor(sistema->n);

    for (int i = 0; i < sistema->n; i++) {
        double soma = 0.0;

        // Soma para j < i (usa β já calculados)
        for (int j = 0; j < i; j++) {
            soma += fabs(sistema->A[i][j]) * beta[j];
        }

        // Soma para j > i (β = 1 por convenção)
        for (int j = i + 1; j < sistema->n; j++) {
            soma += fabs(sistema->A[i][j]);
        }

        beta[i] = soma / fabs(sistema->A[i][i]);
    }

    return beta;
}

// ============================================================================
// MÉTODO DE GAUSS-JACOBI
// ============================================================================

ResultadoIterativo gauss_jacobi(SistemaLinear *sistema, double *x0, double tolerancia, int max_iter, bool verbose) {
    ResultadoIterativo resultado;
    resultado.x = alocar_vetor(sistema->n);
    resultado.convergiu = false;
    resultado.iteracoes = 0;

    double *x_atual = alocar_vetor(sistema->n);
    double *x_proximo = alocar_vetor(sistema->n);
    double *erro_vetor = alocar_vetor(sistema->n);

    // Inicializa x_atual com x0
    for (int i = 0; i < sistema->n; i++) {
        x_atual[i] = x0[i];
    }

    if (verbose) {
        printf("\n╔════════════════════════════════════════════════════════════════════╗\n");
        printf("║              METODO DE GAUSS-JACOBI - ITERACOES                    ║\n");
        printf("╠════════════════════════════════════════════════════════════════════╣\n");
        printf("║ Iter │");
        for (int i = 0; i < sistema->n && i < 5; i++) {
            printf("     x%-6d│", i + 1);
        }
        printf("  Erro (∞)   ║\n");
        printf("╠════════════════════════════════════════════════════════════════════╣\n");
    }

    for (int k = 0; k < max_iter; k++) {
        // Calcula x^(k+1) usando valores de x^(k)
        for (int i = 0; i < sistema->n; i++) {
            double soma = sistema->b[i];

            for (int j = 0; j < sistema->n; j++) {
                if (j != i) {
                    soma -= sistema->A[i][j] * x_atual[j]; // Usa valores de x^(k)
                }
            }

            x_proximo[i] = soma / sistema->A[i][i];
        }

        // Calcula erro
        for (int i = 0; i < sistema->n; i++) {
            erro_vetor[i] = x_proximo[i] - x_atual[i];
        }
        double erro = norma_infinito(erro_vetor, sistema->n);

        if (verbose && (k < 10 || k % 5 == 0 || erro < tolerancia)) {
            printf("║ %4d │", k + 1);
            for (int i = 0; i < sistema->n && i < 5; i++) {
                printf(" %10.6f │", x_proximo[i]);
            }
            printf(" %.4e ║\n", erro);
        }

        // Atualiza x_atual para próxima iteração
        for (int i = 0; i < sistema->n; i++) {
            x_atual[i] = x_proximo[i];
        }

        resultado.iteracoes = k + 1;
        resultado.erro_final = erro;

        // Verifica convergência
        if (erro < tolerancia) {
            resultado.convergiu = true;
            break;
        }
    }

    if (verbose) {
        printf("╚════════════════════════════════════════════════════════════════════╝\n");
    }

    // Copia solução final
    for (int i = 0; i < sistema->n; i++) {
        resultado.x[i] = x_atual[i];
    }

    // Calcula resíduo
    resultado.residuo = calcular_residuo(sistema, resultado.x);

    liberar_vetor(x_atual);
    liberar_vetor(x_proximo);
    liberar_vetor(erro_vetor);

    return resultado;
}

// ============================================================================
// MÉTODO DE GAUSS-SEIDEL (PARA COMPARAÇÃO)
// ============================================================================

ResultadoIterativo gauss_seidel(SistemaLinear *sistema, double *x0, double tolerancia, int max_iter, bool verbose) {
    (void)verbose; // Parâmetro reservado para expansão futura

    ResultadoIterativo resultado;
    resultado.x = alocar_vetor(sistema->n);
    resultado.convergiu = false;
    resultado.iteracoes = 0;

    double *x = alocar_vetor(sistema->n);
    double *x_anterior = alocar_vetor(sistema->n);
    double *erro_vetor = alocar_vetor(sistema->n);

    // Inicializa
    for (int i = 0; i < sistema->n; i++) {
        x[i] = x0[i];
    }

    for (int k = 0; k < max_iter; k++) {
        // Guarda valores anteriores
        for (int i = 0; i < sistema->n; i++) {
            x_anterior[i] = x[i];
        }

        // Calcula x^(k+1) usando valores já atualizados
        for (int i = 0; i < sistema->n; i++) {
            double soma = sistema->b[i];

            for (int j = 0; j < sistema->n; j++) {
                if (j != i) {
                    soma -= sistema->A[i][j] * x[j]; // Usa valores mais recentes
                }
            }

            x[i] = soma / sistema->A[i][i];
        }

        // Calcula erro
        for (int i = 0; i < sistema->n; i++) {
            erro_vetor[i] = x[i] - x_anterior[i];
        }
        double erro = norma_infinito(erro_vetor, sistema->n);

        resultado.iteracoes = k + 1;
        resultado.erro_final = erro;

        if (erro < tolerancia) {
            resultado.convergiu = true;
            break;
        }
    }

    // Copia solução
    for (int i = 0; i < sistema->n; i++) {
        resultado.x[i] = x[i];
    }

    resultado.residuo = calcular_residuo(sistema, resultado.x);

    liberar_vetor(x);
    liberar_vetor(x_anterior);
    liberar_vetor(erro_vetor);

    return resultado;
}

// ============================================================================
// SISTEMAS DE EXEMPLO
// ============================================================================

SistemaLinear criar_sistema_exemplo(int id) {
    SistemaLinear sistema;

    switch (id) {
    case 1:
    {
        // Sistema 3x3 diagonal dominante (convergência garantida)
        // 10x1 + 2x2 + x3 = 7
        // x1 + 5x2 + x3 = -8
        // 2x1 + 3x2 + 10x3 = 6
        // Solução: x1 ≈ 0, x2 ≈ -2, x3 ≈ 1
        sistema.n = 3;
        sistema.A = alocar_matriz(3);
        sistema.b = alocar_vetor(3);

        sistema.A[0][0] = 10;
        sistema.A[0][1] = 2;
        sistema.A[0][2] = 1;
        sistema.A[1][0] = 1;
        sistema.A[1][1] = 5;
        sistema.A[1][2] = 1;
        sistema.A[2][0] = 2;
        sistema.A[2][1] = 3;
        sistema.A[2][2] = 10;

        sistema.b[0] = 7;
        sistema.b[1] = -8;
        sistema.b[2] = 6;
        break;
    }

    case 2:
    {
        // Sistema 3x3 fortemente diagonal dominante (convergência rápida)
        // 20x1 + x2 + x3 = 20
        // x1 + 15x2 + 2x3 = -18
        // x1 + x2 + 12x3 = 25
        // Solução: x1 ≈ 1, x2 ≈ -1, x3 ≈ 2
        sistema.n = 3;
        sistema.A = alocar_matriz(3);
        sistema.b = alocar_vetor(3);

        sistema.A[0][0] = 20;
        sistema.A[0][1] = 1;
        sistema.A[0][2] = 1;
        sistema.A[1][0] = 1;
        sistema.A[1][1] = 15;
        sistema.A[1][2] = 2;
        sistema.A[2][0] = 1;
        sistema.A[2][1] = 1;
        sistema.A[2][2] = 12;

        sistema.b[0] = 20;
        sistema.b[1] = -18;
        sistema.b[2] = 25;
        break;
    }

    case 3:
    {
        // Sistema 4x4 diagonal dominante
        // 10x1 + x2 + x3 + x4 = 12
        // x1 + 10x2 + x3 + x4 = 12
        // x1 + x2 + 10x3 + x4 = 12
        // x1 + x2 + x3 + 10x4 = 12
        // Solução: x1 = x2 = x3 = x4 = 1
        sistema.n = 4;
        sistema.A = alocar_matriz(4);
        sistema.b = alocar_vetor(4);

        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 4; j++)
            {
                sistema.A[i][j] = (i == j) ? 10.0 : 1.0;
            }
            sistema.b[i] = 12.0;
        }
        break;
    }

    case 4:
    {
        // Sistema 3x3 - não diagonal dominante (pode não convergir)
        // 3x1 + 4x2 + 5x3 = 12
        // 2x1 + 3x2 + 4x3 = 9
        // x1 + 2x2 + 6x3 = 9
        // Solução exata: x1 = 1, x2 = 1, x3 = 1
        sistema.n = 3;
        sistema.A = alocar_matriz(3);
        sistema.b = alocar_vetor(3);

        sistema.A[0][0] = 3;
        sistema.A[0][1] = 4;
        sistema.A[0][2] = 5;
        sistema.A[1][0] = 2;
        sistema.A[1][1] = 3;
        sistema.A[1][2] = 4;
        sistema.A[2][0] = 1;
        sistema.A[2][1] = 2;
        sistema.A[2][2] = 6;

        sistema.b[0] = 12;
        sistema.b[1] = 9;
        sistema.b[2] = 9;
        break;
    }

    case 5:
    {
        // Sistema 5x5 grande
        // Matriz com diagonal = 20, elementos adjacentes = -1, resto = 0
        // Simula discretização de equação diferencial
        sistema.n = 5;
        sistema.A = alocar_matriz(5);
        sistema.b = alocar_vetor(5);

        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                if (i == j) {
                    sistema.A[i][j] = 20.0;
                } else if (abs(i - j) == 1) {
                    sistema.A[i][j] = -1.0;
                } else {
                    sistema.A[i][j] = 0.0;
                }
            }
            sistema.b[i] = 19.0; // Solução: todos xi ≈ 1
        }
        break;
    }

    default:
        fprintf(stderr, "ID de sistema invalido.\n");
        exit(EXIT_FAILURE);
    }

    return sistema;
}

void imprimir_sistema(SistemaLinear *sistema) {
    printf("\n╔═══ SISTEMA LINEAR ═══╗\n");
    for (int i = 0; i < sistema->n; i++) {
        printf("║ ");
        for (int j = 0; j < sistema->n; j++) {
            printf("%8.3f ", sistema->A[i][j]);
        }
        printf("│ %8.3f ║\n", sistema->b[i]);
    }
    printf("╚══════════════════════╝\n");
}

// ============================================================================
// FUNÇÕES DO MENU
// ============================================================================

void menu_resolver_sistema(void) {
    printf("\n╔═══════════════════════════════════════════════════════════╗\n");
    printf("║           RESOLVER SISTEMA - GAUSS-JACOBI                 ║\n");
    printf("╠═══════════════════════════════════════════════════════════╣\n");
    printf("║ Sistemas de exemplo disponiveis:                          ║\n");
    printf("║                                                           ║\n");
    printf("║  [1] 3x3 Diagonal dominante (convergencia garantida)      ║\n");
    printf("║      10x₁ + 2x₂ + x₃ = 7                                  ║\n");
    printf("║       x₁ + 5x₂ + x₃ = -8                                  ║\n");
    printf("║      2x₁ + 3x₂ + 10x₃ = 6                                 ║\n");
    printf("║                                                           ║\n");
    printf("║  [2] 3x3 Fortemente diagonal (convergencia rápida)        ║\n");
    printf("║      20x₁ + x₂ + x₃ = 20                                  ║\n");
    printf("║       x₁ + 15x₂ + 2x₃ = -18                               ║\n");
    printf("║       x₁ + x₂ + 12x₃ = 25                                 ║\n");
    printf("║                                                           ║\n");
    printf("║  [3] 4x4 Simetrica (solucao x = [1,1,1,1])                ║\n");
    printf("║                                                           ║\n");
    printf("║  [4] 3x3 NAO diagonal dominante (pode divergir)           ║\n");
    printf("║                                                           ║\n");
    printf("║  [5] 5x5 Grande (simula EDP discretizada)                 ║\n");
    printf("╚═══════════════════════════════════════════════════════════╝\n");

    int id = ler_inteiro("Escolha o sistema (1-5): ", 1, 5);

    SistemaLinear sistema = criar_sistema_exemplo(id);
    imprimir_sistema(&sistema);

    // Verificar convergência
    printf("\n═══ ANALISE DE CONVERGÊNCIA ═══\n");
    bool diag_dom = verificar_diagonal_dominante_linhas(&sistema);
    printf("• Diagonal dominante por linhas: %s\n",
           diag_dom ? "✓ SIM (convergencia garantida)" : "✗ NAO (convergencia nao garantida)");

    double *beta = calcular_criterio_sassenfeld(&sistema);
    double beta_max = norma_infinito(beta, sistema.n);
    printf("• Criterio de Sassenfeld: β_max = %.6f %s\n",
           beta_max, beta_max < 1.0 ? "(✓ convergirá)" : "(✗ pode nao convergir)");
    liberar_vetor(beta);

    // Parâmetros
    printf("\n═══ PARAMETROS ═══\n");
    printf("Aproximação inicial x⁽⁰⁾: ");
    double *x0 = alocar_vetor(sistema.n);
    for (int i = 0; i < sistema.n; i++) {
        x0[i] = 0.0; // Inicialização padrão
    }
    printf("[");
    for (int i = 0; i < sistema.n; i++) {
        printf("%.1f%s", x0[i], i < sistema.n - 1 ? ", " : "");
    }
    printf("] (vetor nulo)\n");

    double tolerancia = ler_double("Tolerância (ex: 1e-6): ");
    int max_iter = ler_inteiro("Máximo de iterações (ex: 100): ", 1, 1000);

    // Resolver
    ResultadoIterativo resultado = gauss_jacobi(&sistema, x0, tolerancia, max_iter, true);

    // Exibir resultado
    printf("\n╔═══════════════════════════════════════════╗\n");
    printf("║          RESULTADO FINAL                  ║\n");
    printf("╠═══════════════════════════════════════════╣\n");

    if (resultado.convergiu) {
        printf("║ Status: ✓ CONVERGIU                      ║\n");
    } else {
        printf("║ Status: ✗ NÃO CONVERGIU                  ║\n");
    }

    printf("║ Iteracoes: %-30d║\n", resultado.iteracoes);
    printf("║ Erro final: %-29.4e║\n", resultado.erro_final);
    printf("║ Residuo ||Ax-b||: %-22.4e║\n", resultado.residuo);
    printf("╠═══════════════════════════════════════════╣\n");
    printf("║ Solucao encontrada:                       ║\n");

    for (int i = 0; i < sistema.n; i++) {
        printf("║   x%-2d = %10.6f                      ║\n", i + 1, resultado.x[i]);
    }

    printf("╚═══════════════════════════════════════════╝\n");

    // Limpeza
    liberar_sistema(&sistema);
    liberar_vetor(x0);
    liberar_resultado(&resultado);
}

void menu_comparar_metodos(void) {
    printf("\n╔═══════════════════════════════════════════════════════════╗\n");
    printf("║        COMPARAR GAUSS-JACOBI vs GAUSS-SEIDEL              ║\n");
    printf("╚═══════════════════════════════════════════════════════════╝\n");

    int id = ler_inteiro("\nEscolha o sistema (1-5): ", 1, 5);

    SistemaLinear sistema = criar_sistema_exemplo(id);
    imprimir_sistema(&sistema);

    double *x0 = alocar_vetor(sistema.n);
    for (int i = 0; i < sistema.n; i++) {
        x0[i] = 0.0;
    }

    double tolerancia = ler_double("\nTolerancia (ex: 1e-6): ");
    int max_iter = ler_inteiro("Maximo de iteracoes (ex: 100): ", 1, 1000);

    printf("\n═══ EXECUTANDO GAUSS-JACOBI ═══\n");
    ResultadoIterativo res_jacobi = gauss_jacobi(&sistema, x0, tolerancia, max_iter, false);

    printf("\n═══ EXECUTANDO GAUSS-SEIDEL ═══\n");
    ResultadoIterativo res_seidel = gauss_seidel(&sistema, x0, tolerancia, max_iter, false);

    // Tabela comparativa
    printf("\n╔═════════════════╦═══════════════════╦═══════════╦══════════════╦═══════════╗\n");
    printf("║     Metodo      ║     Convergiu?    ║ Iteracoes ║ Erro Final   ║  Residuo  ║\n");
    printf("╠═════════════════╬═══════════════════╬═══════════╬══════════════╬═══════════╣\n");
    printf("║ Gauss-Jacobi    ║       %-3s         ║   %5d   ║  %.4e  ║ %.4e  ║\n",
           res_jacobi.convergiu ? "Sim" : "Não",
           res_jacobi.iteracoes,
           res_jacobi.erro_final,
           res_jacobi.residuo);
    printf("║ Gauss-Seidel    ║       %-3s         ║   %5d   ║  %.4e  ║ %.4e  ║\n",
           res_seidel.convergiu ? "Sim" : "Não",
           res_seidel.iteracoes,
           res_seidel.erro_final,
           res_seidel.residuo);
    printf("╚═════════════════╩═══════════════════╩═══════════╩══════════════╩═══════════╝\n");

    if (res_jacobi.convergiu && res_seidel.convergiu) {
        printf("\n═══ ANALISE ═══\n");
        printf("• Gauss-Seidel usou %.1f%% das iteracoes de Gauss-Jacobi\n",
               100.0 * res_seidel.iteracoes / res_jacobi.iteracoes);
        printf("• Ganho: %d iteracoes a menos\n",
               res_jacobi.iteracoes - res_seidel.iteracoes);
        printf("• Razao: Gauss-Seidel usa valores mais atualizados a cada passo\n");
    }

    // Limpeza
    liberar_sistema(&sistema);
    liberar_vetor(x0);
    liberar_resultado(&res_jacobi);
    liberar_resultado(&res_seidel);
}

void menu_verificar_convergencia(void) {
    printf("\n╔═══════════════════════════════════════════════════════════╗\n");
    printf("║          VERIFICAR CONVERGENCIA DO SISTEMA                ║\n");
    printf("╚═══════════════════════════════════════════════════════════╝\n");

    int id = ler_inteiro("\nEscolha o sistema (1-5): ", 1, 5);

    SistemaLinear sistema = criar_sistema_exemplo(id);
    imprimir_sistema(&sistema);

    printf("\n╔═══════════════════════════════════════════════════════════╗\n");
    printf("║             ANALISE DE CONVERGENCIA                       ║\n");
    printf("╠═══════════════════════════════════════════════════════════╣\n");

    // Critério 1: Diagonal dominante por linhas
    bool diag_dom = verificar_diagonal_dominante_linhas(&sistema);
    printf("║ 1) Diagonal dominante por linhas:                         ║\n");
    if (diag_dom) {
        printf("║    ✓ SIM                                                 ║\n");
        printf("║    → Convergencia GARANTIDA para Gauss-Jacobi            ║\n");
    } else {
        printf("║    ✗ NAO                                                 ║\n");
        printf("║    → Convergencia NAO garantida (pode convergir ou nao)   ║\n");
    }

    printf("║                                                           ║\n");

    // Detalhes do critério diagonal dominante
    printf("║ Verificacao linha a linha:                               ║\n");
    for (int i = 0; i < sistema.n; i++) {
        double diagonal = fabs(sistema.A[i][i]);
        double soma_fora = 0.0;
        for (int j = 0; j < sistema.n; j++) {
            if (j != i)
                soma_fora += fabs(sistema.A[i][j]);
        }
        printf("║   Linha %d: |a_%d%d| = %.3f %s Σ|a_%dj| = %.3f   %s ║\n",
               i + 1, i + 1, i + 1, diagonal,
               diagonal >= soma_fora ? "≥" : "<",
               i + 1, soma_fora,
               diagonal > soma_fora ? "✓" : "✗");
    }

    printf("║                                                           ║\n");

    // Critério 2: Sassenfeld
    double *beta = calcular_criterio_sassenfeld(&sistema);
    double beta_max = 0.0;
    for (int i = 0; i < sistema.n; i++) {
        if (beta[i] > beta_max)
            beta_max = beta[i];
    }

    printf("║ 2) Critério de Sassenfeld:                               ║\n");
    printf("║    β = [");
    for (int i = 0; i < sistema.n; i++) {
        printf("%.4f%s", beta[i], i < sistema.n - 1 ? ", " : "");
    }
    printf("]%-10s║\n", "");
    printf("║    β_max = %.6f                                        ║\n", beta_max);

    if (beta_max < 1.0) {
        printf("║    ✓ β_max < 1 → Convergencia GARANTIDA                  ║\n");
    } else {
        printf("║    ✗ β_max ≥ 1 → Convergencia NAO garantida              ║\n");
    }

    printf("╚═══════════════════════════════════════════════════════════╝\n");

    printf("\n💡 Dica: Use sistema 2 (fortemente diagonal) para convergencia rapida!\n");

    liberar_sistema(&sistema);
    liberar_vetor(beta);
}

void menu_entrada_customizada(void) {
    printf("\n╔═══════════════════════════════════════════════════════════╗\n");
    printf("║          RESOLVER SISTEMA CUSTOMIZADO                     ║\n");
    printf("╚═══════════════════════════════════════════════════════════╝\n");

    int n = ler_inteiro("\nDimensao do sistema (2-10): ", 2, 10);

    SistemaLinear sistema;
    sistema.n = n;
    sistema.A = alocar_matriz(n);
    sistema.b = alocar_vetor(n);

    printf("\nEntre com os coeficientes da matriz A (%dx%d):\n", n, n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            char prompt[50];
            snprintf(prompt, sizeof(prompt), "  A[%d][%d] = ", i + 1, j + 1);
            sistema.A[i][j] = ler_double(prompt);
        }
    }

    printf("\nEntre com o vetor b:\n");
    for (int i = 0; i < n; i++) {
        char prompt[50];
        snprintf(prompt, sizeof(prompt), "  b[%d] = ", i + 1);
        sistema.b[i] = ler_double(prompt);
    }

    imprimir_sistema(&sistema);

    // Verificar convergência
    printf("\n═══ ANALISE DE CONVERGENCIA ═══\n");
    bool diag_dom = verificar_diagonal_dominante_linhas(&sistema);
    printf("• Diagonal dominante: %s\n",
           diag_dom ? "✓ SIM" : "✗ NAO");

    double *beta = calcular_criterio_sassenfeld(&sistema);
    double beta_max = norma_infinito(beta, sistema.n);
    printf("• Critério de Sassenfeld: β_max = %.6f %s\n",
           beta_max, beta_max < 1.0 ? "(✓)" : "(✗)");
    liberar_vetor(beta);

    if (!diag_dom && beta_max >= 1.0) {
        printf("\n⚠ AVISO: Sistema nao satisfaz criterios de convergencia!\n");
        printf("   O metodo pode divergir. Deseja continuar? (s/n): ");
        char resp[10];
        if (fgets(resp, sizeof(resp), stdin)) {
            if (resp[0] != 's' && resp[0] != 'S') {
                liberar_sistema(&sistema);
                return;
            }
        }
    }

    // Aproximação inicial
    printf("\nAproximacao inicial:\n");
    printf("  [1] Vetor nulo (zeros)\n");
    printf("  [2] Customizada\n");
    int opcao_x0 = ler_inteiro("Opção: ", 1, 2);

    double *x0 = alocar_vetor(n);
    if (opcao_x0 == 2) {
        printf("\nEntre com x⁽⁰⁾:\n");
        for (int i = 0; i < n; i++) {
            char prompt[50];
            snprintf(prompt, sizeof(prompt), "  x[%d] = ", i + 1);
            x0[i] = ler_double(prompt);
        }
    }
    // else: já inicializado com zeros

    double tolerancia = ler_double("\nTolerancia (ex: 1e-6): ");
    int max_iter = ler_inteiro("Maximo de iteracoes: ", 1, 1000);

    // Resolver
    ResultadoIterativo resultado = gauss_jacobi(&sistema, x0, tolerancia, max_iter, true);

    // Resultado
    printf("\n╔═══════════════════════════════════════════╗\n");
    printf("║          RESULTADO FINAL                  ║\n");
    printf("╠═══════════════════════════════════════════╣\n");
    printf("║ Status: %-33s║\n", resultado.convergiu ? "✓ CONVERGIU" : "✗ NAO CONVERGIU");
    printf("║ Iteracoes: %-30d║\n", resultado.iteracoes);
    printf("║ Erro: %-35.4e║\n", resultado.erro_final);
    printf("║ Resíduo: %-32.4e║\n", resultado.residuo);
    printf("╠═══════════════════════════════════════════╣\n");
    printf("║ Solução:                                  ║\n");
    for (int i = 0; i < n; i++) {
        printf("║   x%-2d = %12.8f                   ║\n", i + 1, resultado.x[i]);
    }
    printf("╚═══════════════════════════════════════════╝\n");

    liberar_sistema(&sistema);
    liberar_vetor(x0);
    liberar_resultado(&resultado);
}

void menu_teoria_convergencia(void) {
    printf("\n╔═══════════════════════════════════════════════════════════════════╗\n");
    printf("║            TEORIA DE CONVERGENCIA - GAUSS-JACOBI                  ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    printf("║                                                                   ║\n");
    printf("║ O metodo de Gauss-Jacobi converge se a matriz satisfaz:           ║\n");
    printf("║                                                                   ║\n");
    printf("║ 1) DIAGONAL DOMINANTE POR LINHAS (condicao suficiente):           ║\n");
    printf("║                                                                   ║\n");
    printf("║    |aᵢᵢ| ≥ Σ|aᵢⱼ| para j≠i, para todo i                           ║\n");
    printf("║                                                                   ║\n");
    printf("║    E pelo menos uma desigualdade ESTRITA.                         ║\n");
    printf("║                                                                   ║\n");
    printf("║    Exemplo:  10x₁ + 2x₂ + x₃ = 7                                  ║\n");
    printf("║               x₁ + 5x₂ + x₃ = -8                                  ║\n");
    printf("║              2x₁ + 3x₂ + 10x₃ = 6                                 ║\n");
    printf("║                                                                   ║\n");
    printf("║    Linha 1: |10| > |2| + |1|  ✓                                   ║\n");
    printf("║    Linha 2: |5| > |1| + |1|   ✓                                   ║\n");
    printf("║    Linha 3: |10| > |2| + |3|  ✓                                   ║\n");
    printf("║                                                                   ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    printf("║                                                                   ║\n");
    printf("║ 2) CRITERIO DE SASSENFELD (mais refinado):                        ║\n");
    printf("║                                                                   ║\n");
    printf("║    βᵢ = (1/|aᵢᵢ|)[Σⱼ<ᵢ|aᵢⱼ|βⱼ + Σⱼ>ᵢ|aᵢⱼ|]                        ║\n");
    printf("║                                                                   ║\n");
    printf("║    Se max(βᵢ) < 1, então o metodo CONVERGE.                       ║\n");
    printf("║                                                                   ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    printf("║                                                                   ║\n");
    printf("║ CARACTERISTICAS DO METODO:                                        ║\n");
    printf("║                                                                   ║\n");
    printf("║  • Convergencia LINEAR                                            ║\n");
    printf("║  • Requer armazenamento de x⁽ᵏ⁾ e x⁽ᵏ⁺¹⁾                          ║\n");
    printf("║  • Facil paralelizacao (cada xᵢ calculado independentemente)      ║\n");
    printf("║  • Mais lento que Gauss-Seidel (em geral)                         ║\n");
    printf("║  • Estavel numericamente                                          ║\n");
    printf("║                                                                   ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    printf("║                                                                   ║\n");
    printf("║ FORMULA ITERATIVA:                                                ║\n");
    printf("║                                                                   ║\n");
    printf("║    xᵢ⁽ᵏ⁺¹⁾ = (1/aᵢᵢ)[bᵢ - Σⱼ≠ᵢ aᵢⱼxⱼ⁽ᵏ⁾]                          ║\n");
    printf("║                                                                   ║\n");
    printf("║    Todos os xⱼ⁽ᵏ⁾ são da iteracao ANTERIOR.                       ║\n");
    printf("║                                                                   ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    printf("║                                                                   ║\n");
    printf("║ QUANDO USAR:                                                      ║\n");
    printf("║                                                                   ║\n");
    printf("║  ✓ Sistemas grandes com matriz esparsa                            ║\n");
    printf("║  ✓ Diagonal dominante presente                                    ║\n");
    printf("║  ✓ Quando paralelização é importante                              ║\n");
    printf("║  ✓ Sistemas oriundos de discretizacoes de EDPs                    ║\n");
    printf("║                                                                   ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════╝\n");

    printf("\nPressione Enter para continuar...");
    getchar();
}

void menu_atalho_rapido(void) {
    printf("\n╔═══════════════════════════════════════════════════════════╗\n");
    printf("║                  ATALHO RAPIDO                            ║\n");
    printf("╚═══════════════════════════════════════════════════════════╝\n");

    int id = ler_inteiro("\nID do sistema (1-5): ", 1, 5);

    SistemaLinear sistema = criar_sistema_exemplo(id);

    double *x0 = alocar_vetor(sistema.n);
    for (int i = 0; i < sistema.n; i++) {
        x0[i] = 0.0;
    }

    double tolerancia = 1e-6;
    int max_iter = 100;

    ResultadoIterativo resultado = gauss_jacobi(&sistema, x0, tolerancia, max_iter, false);

    printf("\n═══ RESULTADO ═══\n");
    printf("Convergiu: %s\n", resultado.convergiu ? "Sim" : "Nao");
    printf("Iteracoes: %d\n", resultado.iteracoes);
    printf("Erro: %.4e\n", resultado.erro_final);
    printf("Solucao: [");
    for (int i = 0; i < sistema.n; i++) {
        printf("%.6f%s", resultado.x[i], i < sistema.n - 1 ? ", " : "");
    }
    printf("]\n");

    liberar_sistema(&sistema);
    liberar_vetor(x0);
    liberar_resultado(&resultado);
}

// ============================================================================
// MENU PRINCIPAL
// ============================================================================

void exibir_menu_principal(void) {
    printf("\n╔═══════════════════════════════════════════════════════════════════╗\n");
    printf("║              MÉTODO DE GAUSS-JACOBI - MENU PRINCIPAL              ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    printf("║                                                                   ║\n");
    printf("║  [1] Resolver sistema (com tabela de iterações)                   ║\n");
    printf("║  [2] Comparar Gauss-Jacobi vs Gauss-Seidel                        ║\n");
    printf("║  [3] Verificar convergencia de um sistema                         ║\n");
    printf("║  [4] Entrada customizada (seu próprio sistema)                    ║\n");
    printf("║  [5] Teoria de convergencia                                       ║\n");
    printf("║  [6] Atalho rapido                                                ║\n");
    printf("║  [0] Sair                                                         ║\n");
    printf("║                                                                   ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════╝\n");
}

// ============================================================================
// MAIN
// ============================================================================

int main(void) {
    printf("╔═══════════════════════════════════════════════════════════════════╗\n");
    printf("║                                                                   ║\n");
    printf("║            MÉTODO DE GAUSS-JACOBI - SISTEMAS LINEARES             ║\n");
    printf("║                                                                   ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════╝\n");

    while (1) {
        exibir_menu_principal();
        int opcao = ler_inteiro("\nSua opção: ", 0, 6);

        switch (opcao) {
        case 1:
            menu_resolver_sistema();
            break;
        case 2:
            menu_comparar_metodos();
            break;
        case 3:
            menu_verificar_convergencia();
            break;
        case 4:
            menu_entrada_customizada();
            break;
        case 5:
            menu_teoria_convergencia();
            break;
        case 6:
            menu_atalho_rapido();
            break;
        case 0:
            printf("\n👋 Encerrando programa. Ate logo!\n");
            return 0;
        default:
            printf("⚠ Opcao invalida!\n");
        }

        printf("\nPressione Enter para continuar...");
        getchar();
    }

    return 0;
}
