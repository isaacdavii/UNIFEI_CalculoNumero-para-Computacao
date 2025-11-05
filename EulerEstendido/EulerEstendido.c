/*

Cálculo Numérico para Computação

Método de Euler Modificado (Euler Estendido) para EDOs

Objetivo:
    - Resolver Problemas de Valor Inicial (PVI) dy/dx = f(x,y)
    - Utilizar método preditor-corretor de 2ª ordem
    - Comparar com Euler simples e solução exata quando disponível
    - Analisar convergência e erro para diferentes tamanhos de passo

Fundamento Teórico:
    O Método de Euler Modificado (Heun) é um método de 2ª ordem que
    melhora a precisão do Euler simples usando a média das inclinações
    no início e no fim do intervalo.

Algoritmo:
    1. Preditor: calcular k₁ = f(xₙ, yₙ)
    2. Estimar: y* = yₙ + h·k₁
    3. Corretor: calcular k₂ = f(xₙ₊₁, y*)
    4. Solução: yₙ₊₁ = yₙ + (h/2)·(k₁ + k₂)
    5. Repetir até atingir xf

Características:
    - Erro de truncamento global: O(h²)
    - 2 avaliações de f por passo
    - Convergência quadrática
    - 6 EDOs de exemplo pré-programadas

Compilação e execução (LINUX):
    gcc -std=c99 -Wall -Wextra EulerModificado.c -o eulermod -lm
    ./eulermod

*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>

#define MAX_PASSOS 10000 // Máximo de passos permitidos
#define MAX_NOME 100 // Tamanho máximo para nome de arquivo

// ============================================================================
// ESTRUTURAS DE DADOS
// ============================================================================

typedef struct {
    double x;
    double y_euler_simples;
    double y_euler_modificado;
    double y_exato;
    double erro_modificado;
    double erro_simples;
} PontoSolucao;

typedef struct {
    PontoSolucao *pontos;
    int n_pontos;
    double x0, y0;
    double xf;
    double h;
    bool tem_solucao_exata;
    double erro_max_modificado;
    double erro_medio_modificado;
    double erro_max_simples;
    double erro_medio_simples;
} ResultadoEuler;

// ============================================================================
// FUNÇÕES EXEMPLO - EDOs
// ============================================================================

// Função 1: dy/dx = y (crescimento exponencial)
// Solução exata: y = y0 * e^(x-x0)
double f1(double x, double y) {
    (void)x;
    return y;
}

double solucao_exata_f1(double x, double x0, double y0) {
    return y0 * exp(x - x0);
}

// Função 2: dy/dx = x + y
// Solução exata: y = -1 - x + (y0 + 1 + x0) * e^(x-x0)
double f2(double x, double y) {
    return x + y;
}

double solucao_exata_f2(double x, double x0, double y0) {
    return -1.0 - x + (y0 + 1.0 + x0) * exp(x - x0);
}

// Função 3: dy/dx = x² + y²
// Não tem solução analítica simples
double f3(double x, double y) {
    return x * x + y * y;
}

// Função 4: dy/dx = -2xy (família de gaussianas)
// Solução exata: y = y0 * e^(-(x²-x0²))
double f4(double x, double y) {
    return -2.0 * x * y;
}

double solucao_exata_f4(double x, double x0, double y0) {
    return y0 * exp(-(x * x - x0 * x0));
}

// Função 5: dy/dx = x - y
// Solução exata: y = x - 1 + (y0 - x0 + 1)*e^(-(x-x0))
double f5(double x, double y) {
    return x - y;
}

double solucao_exata_f5(double x, double x0, double y0) {
    return x - 1.0 + (y0 - x0 + 1.0) * exp(-(x - x0));
}

// Função 6: dy/dx = sin(x) + cos(y)
// Não tem solução analítica simples
double f6(double x, double y) {
    return sin(x) + cos(y);
}

// ============================================================================
// PONTEIROS PARA FUNÇÕES
// ============================================================================

typedef double (*FuncaoEDO)(double x, double y);
typedef double (*SolucaoExata)(double x, double x0, double y0);

typedef struct {
    int id;
    const char *descricao;
    const char *formula;
    FuncaoEDO funcao;
    SolucaoExata solucao;
    bool tem_solucao;
} EDOExemplo;

EDOExemplo exemplos[] = {
    {1, "Crescimento exponencial", "dy/dx = y", f1, solucao_exata_f1, true},
    {2, "Linear nao-homogenea", "dy/dx = x + y", f2, solucao_exata_f2, true},
    {3, "Nao-linear (Riccati)", "dy/dx = x² + y²", f3, NULL, false},
    {4, "Decaimento gaussiano", "dy/dx = -2xy", f4, solucao_exata_f4, true},
    {5, "Decaimento exponencial", "dy/dx = x - y", f5, solucao_exata_f5, true},
    {6, "Trigonometrica", "dy/dx = sin(x) + cos(y)", f6, NULL, false}
};

const int NUM_EXEMPLOS = 6;

// ============================================================================
// FUNÇÕES AUXILIARES - ENTRADA E VALIDAÇÃO
// ============================================================================

int ler_inteiro(const char *prompt, int min, int max) {
    int valor;
    char buffer[100];
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin)) {
            if (sscanf(buffer, "%d", &valor) == 1) {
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

// ============================================================================
// MÉTODO DE EULER MODIFICADO (HEUN)
// ============================================================================

ResultadoEuler metodo_euler_modificado(FuncaoEDO f, SolucaoExata sol_exata,
                                       double x0, double y0, double xf, double h,
                                       bool calcular_simples) {
    ResultadoEuler resultado;
    
    // Calcular número de passos
    int n = (int)((xf - x0) / h) + 1;
    if (n > MAX_PASSOS) {
        printf("⚠ Numero de passos muito grande! Limitando a %d.\n", MAX_PASSOS);
        n = MAX_PASSOS;
    }
    
    // Alocar memória
    resultado.pontos = (PontoSolucao *)malloc(n * sizeof(PontoSolucao));
    if (!resultado.pontos) {
        fprintf(stderr, "Erro ao alocar memoria!\n");
        exit(EXIT_FAILURE);
    }
    
    resultado.n_pontos = n;
    resultado.x0 = x0;
    resultado.y0 = y0;
    resultado.xf = xf;
    resultado.h = h;
    resultado.tem_solucao_exata = (sol_exata != NULL);
    resultado.erro_max_modificado = 0.0;
    resultado.erro_medio_modificado = 0.0;
    resultado.erro_max_simples = 0.0;
    resultado.erro_medio_simples = 0.0;
    
    // Inicializar
    double x = x0;
    double y_mod = y0;    // Euler modificado
    double y_simp = y0;   // Euler simples (para comparação)
    
    // Iterações
    for (int i = 0; i < n; i++) {
        // Armazenar ponto atual
        resultado.pontos[i].x = x;
        resultado.pontos[i].y_euler_modificado = y_mod;
        
        if (calcular_simples) {
            resultado.pontos[i].y_euler_simples = y_simp;
        } else {
            resultado.pontos[i].y_euler_simples = 0.0;
        }
        
        // Calcular solução exata se disponível
        if (sol_exata) {
            resultado.pontos[i].y_exato = sol_exata(x, x0, y0);
            resultado.pontos[i].erro_modificado = fabs(resultado.pontos[i].y_exato - y_mod);
            
            if (calcular_simples) {
                resultado.pontos[i].erro_simples = fabs(resultado.pontos[i].y_exato - y_simp);
                
                if (resultado.pontos[i].erro_simples > resultado.erro_max_simples) {
                    resultado.erro_max_simples = resultado.pontos[i].erro_simples;
                }
                resultado.erro_medio_simples += resultado.pontos[i].erro_simples;
            } else {
                resultado.pontos[i].erro_simples = 0.0;
            }
            
            if (resultado.pontos[i].erro_modificado > resultado.erro_max_modificado) {
                resultado.erro_max_modificado = resultado.pontos[i].erro_modificado;
            }
            resultado.erro_medio_modificado += resultado.pontos[i].erro_modificado;
        } else {
            resultado.pontos[i].y_exato = 0.0;
            resultado.pontos[i].erro_modificado = 0.0;
            resultado.pontos[i].erro_simples = 0.0;
        }
        
        // Próximo passo
        if (i < n - 1) {
            // EULER MODIFICADO (Heun)
            // k₁ = f(xₙ, yₙ)
            double k1 = f(x, y_mod);
            // k₂ = f(xₙ + h, yₙ + h·k₁)
            double k2 = f(x + h, y_mod + h * k1);
            // yₙ₊₁ = yₙ + (h/2)·(k₁ + k₂)
            y_mod = y_mod + (h / 2.0) * (k1 + k2);
            
            // EULER SIMPLES (para comparação)
            if (calcular_simples) {
                y_simp = y_simp + h * f(x, y_simp);
            }
            
            x = x0 + (i + 1) * h;
        }
    }
    
    if (sol_exata) {
        resultado.erro_medio_modificado /= n;
        if (calcular_simples) {
            resultado.erro_medio_simples /= n;
        }
    }
    
    return resultado;
}

// ============================================================================
// FUNÇÕES DE EXIBIÇÃO
// ============================================================================

void exibir_cabecalho(void) {
    printf("\n");
    printf("╔═══════════════════════════════════════════════════════════════════╗\n");
    printf("║                                                                   ║\n");
    printf("║         METODO DE EULER MODIFICADO (HEUN) PARA EDOs               ║\n");
    printf("║            Resolução de dy/dx = f(x,y), y(x₀) = y₀                ║\n");
    printf("║                   Metodo de 2ª Ordem - O(h²)                      ║\n");
    printf("║                                                                   ║\n");
    printf("║                                                                   ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════╝\n");
}

void exibir_tabela_comparativa(ResultadoEuler *res, bool completa) {
    printf("\n╔═══════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║              RESULTADO - METODO DE EULER MODIFICADO                           ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════════════╣\n");
    
    if (res -> tem_solucao_exata) {
        printf("║   n   │      x      │ y(Modificado) │  y(Exato)   │ Erro(Mod)  │ Ganho   ║\n");
    } else {
        printf("║   n   │      x      │ y(Modificado) │                                    ║\n");
    }
    printf("╠═══════════════════════════════════════════════════════════════════════════════╣\n");
    
    int passo_exibicao = 1;
    if (!completa && res -> n_pontos > 20) {
        passo_exibicao = res -> n_pontos / 15;
    }
    
    for (int i = 0; i < res -> n_pontos; i++) {
        if (completa || i == 0 || i == res -> n_pontos - 1 || i % passo_exibicao == 0) {
            if (res -> tem_solucao_exata) {
                double ganho = 0.0;
                if (res -> pontos[i].erro_simples > 0) {
                    ganho = res -> pontos[i].erro_simples / res -> pontos[i].erro_modificado;
                }
                
                printf("║ %5d │ %11.6f │  %12.6f │ %11.6f │ %9.3e │ %5.1fx ║\n",
                       i, res -> pontos[i].x, res -> pontos[i].y_euler_modificado,
                       res -> pontos[i].y_exato, res -> pontos[i].erro_modificado, ganho);
            } else {
                printf("║ %5d │ %11.6f │  %12.6f │                                    ║\n",
                       i, res -> pontos[i].x, res -> pontos[i].y_euler_modificado);
            }
        } else if (i == 1 && passo_exibicao > 1) {
            printf("║  ...  │     ...     │      ...      │     ...     │    ...     │  ...   ║\n");
        }
    }
    
    printf("╚═══════════════════════════════════════════════════════════════════════════════╝\n");
    
    if (res -> tem_solucao_exata) {
        printf("\n═══ ANALISE DE ERRO - EULER MODIFICADO ═══\n");
        printf("• Erro maximo:  %.6e\n", res -> erro_max_modificado);
        printf("• Erro medio:   %.6e\n", res -> erro_medio_modificado);
        
        if (res -> erro_max_simples > 0) {
            printf("\n═══ COMPARACAO COM EULER SIMPLES ═══\n");
            printf("• Erro maximo Euler simples:  %.6e\n", res -> erro_max_simples);
            printf("• Melhoria no erro maximo:    %.2fx\n", 
                   res -> erro_max_simples / res -> erro_max_modificado);
            printf("• Melhoria no erro medio:     %.2fx\n",
                   res -> erro_medio_simples / res -> erro_medio_modificado);
        }
        
        printf("\n• Tamanho do passo (h): %.6f\n", res -> h);
        printf("• Numero de passos: %d\n", res -> n_pontos);
    }
}

void liberar_resultado(ResultadoEuler *res) {
    if (res -> pontos) {
        free(res -> pontos);
        res -> pontos = NULL;
    }
}

// ============================================================================
// FUNÇÕES DO MENU
// ============================================================================

void menu_resolver_edo(void) {
    printf("\n╔═══════════════════════════════════════════════════════════════════╗\n");
    printf("║            RESOLVER EDO - METODO DE EULER MODIFICADO              ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    printf("║ EDOs de exemplo disponiveis:                                      ║\n");
    printf("║                                                                   ║\n");
    
    for (int i = 0; i < NUM_EXEMPLOS; i++) {
        printf("║  [%d] %-60s║\n", exemplos[i].id, exemplos[i].descricao);
        printf("║      %-60s║\n", exemplos[i].formula);
        if (exemplos[i].tem_solucao) {
            printf("║      ✓ Solução analitica disponiveis (comparacao possivel)     ║\n");
        }
        if (i < NUM_EXEMPLOS - 1) {
            printf("║                                                                   ║\n");
        }
    }
    
    printf("╚═══════════════════════════════════════════════════════════════════╝\n");
    
    int id = ler_inteiro("\nEscolha a EDO (1-6): ", 1, NUM_EXEMPLOS);
    EDOExemplo *edo = &exemplos[id - 1];
    
    printf("\n═══ EDO SELECIONADA ═══\n");
    printf("• %s\n", edo -> descricao);
    printf("• Equação: %s\n", edo -> formula);
    
    printf("\n═══ CONDICAO INICIAL ═══\n");
    double x0 = ler_double("x₀ = ");
    double y0 = ler_double("y₀ = ");
    
    printf("\n═══ PARÂMETROS ═══\n");
    double xf = ler_double("Valor final de x (xf): ");
    
    if (xf <= x0) {
        printf("⚠ Erro: xf deve ser maior que x₀!\n");
        return;
    }
    
    double h = ler_double("Tamanho do passo (h, ex: 0.1): ");
    
    if (h <= 0 || h > (xf - x0)) {
        printf("⚠ Erro: h deve estar no intervalo (0, %.6f]!\n", xf - x0);
        return;
    }
    
    printf("\nComparar com Euler simples? (1-Sim, 0-Não): ");
    char buffer[10];
    int comparar = 0;
    if (fgets(buffer, sizeof(buffer), stdin)) {
        sscanf(buffer, "%d", &comparar);
    }
    
    // Resolver
    printf("\n⚙ Resolvendo...\n");
    ResultadoEuler resultado = metodo_euler_modificado(edo -> funcao, edo -> solucao, 
                                                       x0, y0, xf, h, comparar == 1);
    
    // Exibir resultado
    int opcao_tabela = ler_inteiro("\nMostrar tabela: [1] Resumida  [2] Completa: ", 1, 2);
    exibir_tabela_comparativa(&resultado, opcao_tabela == 2);
    
    // Valor final
    printf("\n╔═══════════════════════════════════════════════════════════════════╗\n");
    printf("║                  SOLUCAO NO PONTO FINAL                           ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    printf("║ x = %-61.6f║\n", resultado.pontos[resultado.n_pontos - 1].x);
    printf("║ y(Euler Modificado) = %-43.8f║\n", 
           resultado.pontos[resultado.n_pontos - 1].y_euler_modificado);
    
    if (resultado.tem_solucao_exata) {
        printf("║ y(Exato) = %-54.8f║\n", 
               resultado.pontos[resultado.n_pontos - 1].y_exato);
        printf("║ Erro = %-58.6e║\n", 
               resultado.pontos[resultado.n_pontos - 1].erro_modificado);
        
        if (comparar) {
            printf("║                                                                   ║\n");
            printf("║ y(Euler Simples) = %-46.8f║\n",
                   resultado.pontos[resultado.n_pontos - 1].y_euler_simples);
            printf("║ Erro (Simples) = %-48.6e║\n",
                   resultado.pontos[resultado.n_pontos - 1].erro_simples);
        }
    }
    
    printf("╚═══════════════════════════════════════════════════════════════════╝\n");
    
    // Opção de salvar
    printf("\nDeseja salvar resultados em arquivo? (1-Sim, 0-Não): ");
    int salvar;
    if (fgets(buffer, sizeof(buffer), stdin)) {
        sscanf(buffer, "%d", &salvar);
        
        if (salvar == 1) {
            char nome_arquivo[MAX_NOME];
            printf("Nome do arquivo (ex: resultado.txt): ");
            if (fgets(nome_arquivo, sizeof(nome_arquivo), stdin)) {
                nome_arquivo[strcspn(nome_arquivo, "\n")] = 0;
                
                FILE *arquivo = fopen(nome_arquivo, "w");
                if (arquivo) {
                    fprintf(arquivo, "# Metodo de Euler Modificado - Resultados\n");
                    fprintf(arquivo, "# EDO: %s\n", edo -> formula);
                    fprintf(arquivo, "# Condicao inicial: y(%.6f) = %.6f\n", x0, y0);
                    fprintf(arquivo, "# Passo: h = %.6f\n", h);
                    fprintf(arquivo, "# Numero de pontos: %d\n\n", resultado.n_pontos);
                    
                    if (resultado.tem_solucao_exata) {
                        fprintf(arquivo, "n\tx\ty_modificado\ty_exato\terro_mod\n");
                        for (int i = 0; i < resultado.n_pontos; i++) {
                            fprintf(arquivo, "%d\t%.8f\t%.10f\t%.10f\t%.6e\n",
                                    i, resultado.pontos[i].x, 
                                    resultado.pontos[i].y_euler_modificado,
                                    resultado.pontos[i].y_exato, 
                                    resultado.pontos[i].erro_modificado);
                        }
                    } else {
                        fprintf(arquivo, "n\tx\ty_modificado\n");
                        for (int i = 0; i < resultado.n_pontos; i++) {
                            fprintf(arquivo, "%d\t%.8f\t%.10f\n",
                                    i, resultado.pontos[i].x, 
                                    resultado.pontos[i].y_euler_modificado);
                        }
                    }
                    
                    fclose(arquivo);
                    printf("✓ Resultados salvos em '%s'\n", nome_arquivo);
                } else {
                    printf("⚠ Erro ao criar arquivo!\n");
                }
            }
        }
    }
    
    liberar_resultado(&resultado);
}

void menu_comparar_euler_simples(void) {
    printf("\n╔═══════════════════════════════════════════════════════════════════╗\n");
    printf("║        COMPARAR EULER MODIFICADO vs EULER SIMPLES                 ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════╝\n");
    
    int id = ler_inteiro("\nEscolha a EDO (1-6): ", 1, NUM_EXEMPLOS);
    EDOExemplo *edo = &exemplos[id - 1];
    
    if (!edo -> tem_solucao) {
        printf("\n⚠ Esta EDO nao tem solucao analitica disponivel.\n");
        printf("   Comparacao de erro nao sera precisa.\n");
    }
    
    printf("\n═══ CONDICAO INICIAL ═══\n");
    double x0 = ler_double("x₀ = ");
    double y0 = ler_double("y₀ = ");
    double xf = ler_double("Valor final xf: ");
    double h = ler_double("Tamanho do passo h: ");
    
    if (xf <= x0 || h <= 0) {
        printf("⚠ Parametros invalidos!\n");
        return;
    }
    
    printf("\n⚙ Executando comparacao...\n");
    
    ResultadoEuler resultado = metodo_euler_modificado(edo -> funcao, edo -> solucao, 
                                                       x0, y0, xf, h, true);
    
    // Tabela comparativa resumida
    printf("\n╔═════════════════════════════════════════════════════════════════════════╗\n");
    printf("║              COMPARACAO: EULER MODIFICADO vs EULER SIMPLES              ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════════╣\n");
    
    if (resultado.tem_solucao_exata) {
        printf("║   n   │      x      │    Modificado   │    Simples    │ Erro(Mod) │ Erro(Simp) ║\n");
        printf("╠═════════════════════════════════════════════════════════════════════════╣\n");
        
        int passo = resultado.n_pontos > 15 ? resultado.n_pontos / 10 : 1;
        
        for (int i = 0; i < resultado.n_pontos; i += passo) {
            printf("║ %5d │ %11.6f │  %13.8f │ %13.8f │ %8.2e │ %8.2e ║\n",
                   i, resultado.pontos[i].x,
                   resultado.pontos[i].y_euler_modificado,
                   resultado.pontos[i].y_euler_simples,
                   resultado.pontos[i].erro_modificado,
                   resultado.pontos[i].erro_simples);
        }
        
        // Última linha
        int idx_final = resultado.n_pontos - 1;
        if ((idx_final % passo) != 0) {
            printf("║ %5d │ %11.6f │  %13.8f │ %13.8f │ %8.2e │ %8.2e ║\n",
                   idx_final, resultado.pontos[idx_final].x,
                   resultado.pontos[idx_final].y_euler_modificado,
                   resultado.pontos[idx_final].y_euler_simples,
                   resultado.pontos[idx_final].erro_modificado,
                   resultado.pontos[idx_final].erro_simples);
        }
        
        printf("╚═════════════════════════════════════════════════════════════════════════╝\n");
        
        printf("\n═══ ESTATISTICAS ═══\n");
        printf("║                        │ Euler Modificado │ Euler Simples │    Ganho    ║\n");
        printf("╠════════════════════════╬══════════════════╬═══════════════╬═════════════╣\n");
        printf("║ Erro máximo            │   %.6e   │  %.6e │    %.2fx    ║\n",
               resultado.erro_max_modificado, resultado.erro_max_simples,
               resultado.erro_max_simples / resultado.erro_max_modificado);
        printf("║ Erro médio             │   %.6e   │  %.6e │    %.2fx    ║\n",
               resultado.erro_medio_modificado, resultado.erro_medio_simples,
               resultado.erro_medio_simples / resultado.erro_medio_modificado);
        
        printf("\n💡 O Euler Modificado e ~%.0fx mais preciso com o mesmo h!\n",
               resultado.erro_medio_simples / resultado.erro_medio_modificado);
    }
    
    liberar_resultado(&resultado);
}

void menu_comparar_passos(void) {
    printf("\n╔═══════════════════════════════════════════════════════════════════╗\n");
    printf("║          COMPARAR DIFERENTES TAMANHOS DE PASSO                    ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════╝\n");
    
    int id = ler_inteiro("\nEscolha a EDO (1-6): ", 1, NUM_EXEMPLOS);
    EDOExemplo *edo = &exemplos[id - 1];
    
    printf("\n═══ CONDICAO INICIAL ═══\n");
    double x0 = ler_double("x₀ = ");
    double y0 = ler_double("y₀ = ");
    double xf = ler_double("Valor final xf: ");
    
    if (xf <= x0) {
        printf("⚠ Erro: xf deve ser maior que x₀!\n");
        return;
    }
    
    printf("\n═══ TAMANHOS DE PASSO A COMPARAR ═══\n");
    int n_passos = ler_inteiro("Quantos tamanhos testar (ex: 4)? ", 2, 5);
    
    double passos[5];
    for (int i = 0; i < n_passos; i++) {
        char prompt[50];
        snprintf(prompt, sizeof(prompt), "h[%d] = ", i + 1);
        passos[i] = ler_double(prompt);
    }
    
    printf("\n⚙ Executando comparacoes...\n");
    
    ResultadoEuler resultados[5];
    for (int i = 0; i < n_passos; i++) {
        resultados[i] = metodo_euler_modificado(edo -> funcao, edo -> solucao, 
                                                x0, y0, xf, passos[i], false);
    }
    
    printf("\n╔═════════════════════════════════════════════════════════════════════╗\n");
    printf("║              COMPARACAO DE TAMANHOS DE PASSO                        ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════╣\n");
    
    if (edo -> tem_solucao) {
        printf("║   h      │  Passos  │   y(xf)     │  y_exato(xf) │  Erro Final   ║\n");
        printf("╠═════════════════════════════════════════════════════════════════════╣\n");
        
        for (int i = 0; i < n_passos; i++) {
            int idx_final = resultados[i].n_pontos - 1;
            printf("║ %.6f │  %6d  │ %11.6f │  %11.6f  │  %11.4e ║\n",
                   passos[i], resultados[i].n_pontos,
                   resultados[i].pontos[idx_final].y_euler_modificado,
                   resultados[i].pontos[idx_final].y_exato,
                   resultados[i].pontos[idx_final].erro_modificado);
        }
    } else {
        printf("║   h      │  Passos  │   y(xf)     │                              ║\n");
        printf("╠═════════════════════════════════════════════════════════════════════╣\n");
        
        for (int i = 0; i < n_passos; i++) {
            int idx_final = resultados[i].n_pontos - 1;
            printf("║ %.6f │  %6d  │ %11.6f │                              ║\n",
                   passos[i], resultados[i].n_pontos,
                   resultados[i].pontos[idx_final].y_euler_modificado);
        }
    }
    
    printf("╚═════════════════════════════════════════════════════════════════════╝\n");
    
    if (edo -> tem_solucao && n_passos >= 2) {
        printf("\n═══ ANALISE DE CONVERGENCIA ═══\n");
        printf("• Euler Modificado tem erro de ordem O(h²)\n");
        printf("• Reduzindo h pela metade, erro reduz ~4x\n\n");
        
        for (int i = 1; i < n_passos; i++) {
            int idx1 = resultados[i-1].n_pontos - 1;
            int idx2 = resultados[i].n_pontos - 1;
            double razao_h = passos[i-1] / passos[i];
            double razao_erro = resultados[i-1].pontos[idx1].erro_modificado /
                               resultados[i].pontos[idx2].erro_modificado;
            
            printf("  h=%.4f → h=%.4f: erro reduz %.2fx (esperado: %.2fx para O(h²))\n",
                   passos[i-1], passos[i], razao_erro, razao_h * razao_h);
        }
    }
    
    for (int i = 0; i < n_passos; i++) {
        liberar_resultado(&resultados[i]);
    }
}

void menu_teoria(void) {
    printf("\n╔═══════════════════════════════════════════════════════════════════╗\n");
    printf("║            TEORIA - METODO DE EULER MODIFICADO                    ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    printf("║                                                                   ║\n");
    printf("║ PROBLEMA DE VALOR INICIAL (PVI):                                  ║\n");
    printf("║                                                                   ║\n");
    printf("║   dy/dx = f(x, y)                                                 ║\n");
    printf("║   y(x₀) = y₀                                                      ║\n");
    printf("║                                                                   ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    printf("║                                                                   ║\n");
    printf("║ METODO DE EULER MODIFICADO (Heun / Euler-Cauchy):                 ║\n");
    printf("║                                                                   ║\n");
    printf("║ E um metodo PREDITOR-CORRETOR:                                    ║\n");
    printf("║                                                                   ║\n");
    printf("║   1. PREDITOR: y*ₙ₊₁ = yₙ + h·f(xₙ, yₙ)     (Euler simples)        ║\n");
    printf("║                                                                   ║\n");
    printf("║   2. CORRETOR: yₙ₊₁ = yₙ + (h/2)·[f(xₙ, yₙ) + f(xₙ₊₁, y*ₙ₊₁)]        ║\n");
    printf("║                                                                   ║\n");
    printf("║ Formula equivalente (metodo do trapezio):                         ║\n");
    printf("║                                                                   ║\n");
    printf("║   k₁ = f(xₙ, yₙ)                                                   ║\n");
    printf("║   k₂ = f(xₙ + h, yₙ + h·k₁)                                        ║\n");
    printf("║   yₙ₊₁ = yₙ + (h/2)·(k₁ + k₂)                                      ║\n");
    printf("║                                                                   ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    printf("║                                                                   ║\n");
    printf("║ INTERPRETACAO GEOMETRICA:                                         ║\n");
    printf("║                                                                   ║\n");
    printf("║   • Calcula inclinacao no INICIO: k₁ = f(xₙ, yₙ)                   ║\n");
    printf("║   • Estima ponto no FIM usando k₁                                 ║\n");
    printf("║   • Calcula inclinacao no FIM: k₂ = f(xₙ₊₁, y*ₙ₊₁)                 ║\n");
    printf("║   • Usa MEDIA das inclinações: (k₁ + k₂)/2                        ║\n");
    printf("║                                                                   ║\n");
    printf("║   → Aproxima curva por trapezios em vez de retangulos!            ║\n");
    printf("║                                                                   ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    printf("║                                                                   ║\n");
    printf("║ ANALISE DE ERRO:                                                  ║\n");
    printf("║                                                                   ║\n");
    printf("║   • Erro de truncamento local:  τₙ = O(h³)                        ║\n");
    printf("║   • Erro global acumulado:      Eₙ = O(h²)                        ║\n");
    printf("║                                                                   ║\n");
    printf("║   Reduzindo h pela metade → erro reduz ~4x (quadratico!)          ║\n");
    printf("║                                                                   ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    printf("║                                                                   ║\n");
    printf("║ COMPARACAO COM EULER SIMPLES:                                     ║\n");
    printf("║                                                                   ║\n");
    printf("║                    │  Euler Simples  │ Euler Modificado           ║\n");
    printf("║ ───────────────────┼─────────────────┼──────────────────          ║\n");
    printf("║ Ordem              │      O(h)       │      O(h²)                 ║\n");
    printf("║ Avaliacoes de f    │        1        │        2                   ║\n");
    printf("║ Precisao (h=0.1)   │    ~10⁻²        │    ~10⁻⁴                   ║\n");
    printf("║ Custo/precisao     │     Ruim        │     Bom                    ║\n");
    printf("║                                                                   ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    printf("║                                                                   ║\n");
    printf("║ VANTAGENS:                                                        ║\n");
    printf("║   ✓ Muito mais preciso que Euler simples (mesma h)                ║\n");
    printf("║   ✓ Ordem 2 (vs ordem 1 do Euler)                                 ║\n");
    printf("║   ✓ Ainda relativamente simples                                   ║\n");
    printf("║   ✓ Apenas 2 avaliacoes de f por passo                            ║\n");
    printf("║                                                                   ║\n");
    printf("║ LIMITACOES:                                                       ║\n");
    printf("║   ⚠ 2x mais caro que Euler simples                               ║\n");
    printf("║   ⚠ Ainda pode falhar em problemas stiff                         ║\n");
    printf("║   ⚠ RK4 é mais preciso (ordem 4)                                 ║\n");
    printf("║                                                                   ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    printf("║                                                                   ║\n");
    printf("║ QUANDO USAR:                                                      ║\n");
    printf("║   • Quando Euler simples nao e preciso o suficiente               ║\n");
    printf("║   • Quando RK4 e \"demais\" (4 avaliacoes)                        ║\n");
    printf("║   • Bom compromisso entre precisao e custo                        ║\n");
    printf("║   • Problemas nao-stiff de precisao moderada                      ║\n");
    printf("║                                                                   ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════╝\n");
    
    printf("\nPressione Enter para continuar...");
    getchar();
}

void menu_atalho_rapido(void) {
    printf("\n╔═══════════════════════════════════════════════════════════════════╗\n");
    printf("║                       ATALHO RAPIDO                               ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════╝\n");
    
    int id = ler_inteiro("\nID da EDO (1-6): ", 1, NUM_EXEMPLOS);
    EDOExemplo *edo = &exemplos[id - 1];
    
    double x0 = ler_double("x₀: ");
    double y0 = ler_double("y₀: ");
    double xf = ler_double("xf: ");
    double h = ler_double("h: ");
    
    if (xf <= x0 || h <= 0) {
        printf("⚠ Parametros invalidos!\n");
        return;
    }
    
    ResultadoEuler resultado = metodo_euler_modificado(edo -> funcao, edo -> solucao, 
                                                       x0, y0, xf, h, false);
    
    int idx_final = resultado.n_pontos - 1;
    
    printf("\n═══ RESULTADO ═══\n");
    printf("EDO: %s\n", edo -> formula);
    printf("y(%.6f) = %.10f\n", resultado.pontos[idx_final].x,
           resultado.pontos[idx_final].y_euler_modificado);
    
    if (resultado.tem_solucao_exata) {
        printf("y_exato = %.10f\n", resultado.pontos[idx_final].y_exato);
        printf("Erro = %.6e\n", resultado.pontos[idx_final].erro_modificado);
    }
    
    liberar_resultado(&resultado);
}

// ============================================================================
// MENU PRINCIPAL
// ============================================================================

void exibir_menu_principal(void) {
    printf("\n╔═══════════════════════════════════════════════════════════════════╗\n");
    printf("║          METODO DE EULER MODIFICADO - MENU PRINCIPAL              ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    printf("║                                                                   ║\n");
    printf("║  [1] Resolver EDO (Euler Modificado)                              ║\n");
    printf("║  [2] Comparar Euler Modificado vs Euler Simples                   ║\n");
    printf("║  [3] Comparar diferentes tamanhos de passo                        ║\n");
    printf("║  [4] Teoria do metodo                                             ║\n");
    printf("║  [5] Atalho rapido                                                ║\n");
    printf("║  [0] Sair                                                         ║\n");
    printf("║                                                                   ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════╝\n");
}

// ============================================================================
// MAIN
// ============================================================================

int main(void) {
    exibir_cabecalho();
    
    while (1) {
        exibir_menu_principal();
        int opcao = ler_inteiro("\nSua opcao: ", 0, 5);
        
        switch (opcao) {
            case 1:
                menu_resolver_edo();
                break;
            case 2:
                menu_comparar_euler_simples();
                break;
            case 3:
                menu_comparar_passos();
                break;
            case 4:
                menu_teoria();
                break;
            case 5:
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
