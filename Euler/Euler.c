/*

Cálculo Numérico para Computação

Método de Euler para Equações Diferenciais Ordinárias

Objetivo:
    - Resolver numericamente EDOs de primeira ordem dy/dx = f(x,y)
    - Implementar o método de Euler explícito
    - Comparar soluções numéricas com analíticas (quando disponível)
    - Analisar convergência e erro do método
    - Fornecer interface interativa com múltiplas funcionalidades

Fundamento Teórico:
    Problema de Valor Inicial (PVI): dy/dx = f(x,y), y(x₀) = y₀
    
    Método de Euler: yₙ₊₁ = yₙ + h·f(xₙ, yₙ)
    onde xₙ = x₀ + n·h e h é o tamanho do passo
    
    Interpretação geométrica: aproxima a solução seguindo retas tangentes
    Erro de truncamento local: O(h²)
    Erro global acumulado: O(h)

Algoritmo:
    1. Definir condição inicial (x₀, y₀)
    2. Escolher passo h e valor final xf
    3. Para cada iteração:
         - Calcular f(xₙ, yₙ)
         - Avançar: yₙ₊₁ = yₙ + h·f(xₙ, yₙ)
         - Atualizar: xₙ₊₁ = xₙ + h
    4. Repetir até xₙ ≥ xf
    5. Calcular erro (se solução analítica disponível)

Funcionalidades:
    - 6 EDOs de exemplo pré-implementadas
    - Tabelas detalhadas ou resumidas
    - Comparação de diferentes tamanhos de passo
    - Estimativa teórica de erro
    - Exportação de resultados para arquivo
    - Documentação completa da teoria

Compilação e execução (LINUX):
    gcc -std=c99 -Wall -Wextra Euler.c -o euler -lm
    ./euler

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
    double y_euler;
    double y_exato;    // Se disponível
    double erro;       // |y_exato - y_euler|
} PontoSolucao;

typedef struct {
    PontoSolucao *pontos;
    int n_pontos;
    double x0, y0;      // Condição inicial
    double xf;          // Valor final de x
    double h;           // Tamanho do passo
    bool tem_solucao_exata;
    double erro_max;
    double erro_medio;
} ResultadoEuler;

// ============================================================================
// FUNÇÕES EXEMPLO - EDOs
// ============================================================================

// Função 1: dy/dx = y (crescimento exponencial)
// Solução exata: y = y0 * e^(x-x0)
double f1(double x, double y) {
    (void)x;  // Não usa x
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

// Função 5: dy/dx = (x² + y²)/(2xy) (quando y ≠ 0)
// Solução implícita: x² - y² = constante
double f5(double x, double y) {
    if (fabs(y) < 1e-10) return 0.0;  // Evita divisão por zero
    return (x * x + y * y) / (2.0 * x * y);
}

// Função 6: dy/dx = cos(x) + sin(y)
// Não tem solução analítica simples
double f6(double x, double y) {
    return cos(x) + sin(y);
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
    {5, "Implicita", "dy/dx = (x²+y²)/(2xy)", f5, NULL, false},
    {6, "Trigonometrica", "dy/dx = cos(x) + sin(y)", f6, NULL, false}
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
// MÉTODO DE EULER
// ============================================================================

ResultadoEuler metodo_euler(FuncaoEDO f, SolucaoExata sol_exata, 
                            double x0, double y0, double xf, double h) {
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
    resultado.erro_max = 0.0;
    resultado.erro_medio = 0.0;
    
    // Condição inicial
    double x = x0;
    double y = y0;
    
    // Iterações do método de Euler
    for (int i = 0; i < n; i++) {
        // Armazenar ponto atual
        resultado.pontos[i].x = x;
        resultado.pontos[i].y_euler = y;
        
        // Calcular solução exata se disponível
        if (sol_exata) {
            resultado.pontos[i].y_exato = sol_exata(x, x0, y0);
            resultado.pontos[i].erro = fabs(resultado.pontos[i].y_exato - y);
            
            // Atualizar erro máximo e médio
            if (resultado.pontos[i].erro > resultado.erro_max) {
                resultado.erro_max = resultado.pontos[i].erro;
            }
            resultado.erro_medio += resultado.pontos[i].erro;
        } else {
            resultado.pontos[i].y_exato = 0.0;
            resultado.pontos[i].erro = 0.0;
        }
        
        // Próximo passo (fórmula de Euler): y_{n+1} = y_n + h * f(x_n, y_n)
        if (i < n - 1) {
            y = y + h * f(x, y);
            x = x0 + (i + 1) * h;  // Evita acúmulo de erro
        }
    }
    
    if (sol_exata) {
        resultado.erro_medio /= n;
    }
    
    return resultado;
}

// ============================================================================
// FUNÇÕES DE EXIBIÇÃO
// ============================================================================

void exibir_cabecalho(void) {
    printf("\n");
    printf("╔═════════════════════════════════════════════════════════════════════╗\n");
    printf("║                                                                   ║\n");
    printf("║                   METODO DE EULER PARA EDOs                       ║\n");
    printf("║            Resolucao de dy/dx = f(x,y), y(x₀) = y₀                ║\n");
    printf("║                                                                   ║\n");
    printf("╚═══════════════════════════════════════════════════════════════════╝\n");
}

void exibir_tabela_resultado(ResultadoEuler *res, bool completa) {
    printf("\n╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("║                    RESULTADO - METODO DE EULER                       ║\n");
    printf("╠══════════════════════════════════════════════════════════════════════╣\n");
    
    if (res -> tem_solucao_exata) {
        printf("║   n   │      x      │   y(Euler)  │  y(Exato)   │    Erro        ║\n");
    } else {
        printf("║   n   │      x      │   y(Euler)  │                              ║\n");
    }
    printf("╠════════════════════════════════════════════════════════════════════╣\n");
    
    int passo_exibicao = 1;
    if (!completa && res -> n_pontos > 20) {
        passo_exibicao = res -> n_pontos / 15;  // Mostrar ~15 linhas
    }
    
    for (int i = 0; i < res -> n_pontos; i++) {
        if (completa || i == 0 || i == res -> n_pontos - 1 || i % passo_exibicao == 0) {
            if (res -> tem_solucao_exata) {
                printf("║ %5d │ %11.6f │ %11.6f │ %11.6f │ %11.4e ║\n",
                       i, res -> pontos[i].x, res -> pontos[i].y_euler,
                       res -> pontos[i].y_exato, res -> pontos[i].erro);
            } else {
                printf("║ %5d │ %11.6f │ %11.6f │                            ║\n",
                       i, res -> pontos[i].x, res -> pontos[i].y_euler);
            }
        } else if (i == 1 && passo_exibicao > 1) {
            printf("║  ...  │     ...     │     ...     │     ...     │     ...      ║\n");
        }
    }
    
    printf("╚════════════════════════════════════════════════════════════════════╝\n");
    
    if (res -> tem_solucao_exata) {
        printf("\n═══ ANALISE DE ERRO ═══\n");
        printf("• Erro maximo:  %.6e\n", res -> erro_max);
        printf("• Erro medio:   %.6e\n", res -> erro_medio);
        printf("• Tamanho do passo (h): %.6f\n", res -> h);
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
    printf("\n╔═════════════════════════════════════════════════════════════════════╗\n");
    printf("║                  RESOLVER EDO - METODO DE EULER                     ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════╣\n");
    printf("║ EDOs de exemplo disponiveis:                                        ║\n");
    printf("║                                                                     ║\n");
    
    for (int i = 0; i < NUM_EXEMPLOS; i++) {
        printf("║  [%d] %-60s║\n", exemplos[i].id, exemplos[i].descricao);
        printf("║      %-60s║\n", exemplos[i].formula);
        if (exemplos[i].tem_solucao) {
            printf("║      ✓ Solucao analitica disponivel                           ║\n");
        }
        if (i < NUM_EXEMPLOS - 1) {
            printf("║                                                                   ║\n");
        }
    }
    
    printf("╚═════════════════════════════════════════════════════════════════════╝\n");
    
    int id = ler_inteiro("\nEscolha a EDO (1-6): ", 1, NUM_EXEMPLOS);
    EDOExemplo *edo = &exemplos[id - 1];
    
    printf("\n═══ EDO SELECIONADA ═══\n");
    printf("• %s\n", edo -> descricao);
    printf("• Equacao: %s\n", edo -> formula);
    
    printf("\n═══ CONDICAO INICIAL ═══\n");
    double x0 = ler_double("x₀ = ");
    double y0 = ler_double("y₀ = ");
    
    printf("\n═══ PARAMETROS ═══\n");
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
    
    // Resolver
    printf("\n⚙ Resolvendo...\n");
    ResultadoEuler resultado = metodo_euler(edo -> funcao, edo -> solucao, x0, y0, xf, h);
    
    // Exibir resultado
    int opcao_tabela = ler_inteiro("\nMostrar tabela: [1] Resumida  [2] Completa: ", 1, 2);
    exibir_tabela_resultado(&resultado, opcao_tabela == 2);
    
    // Valor final
    printf("\n╔═════════════════════════════════════════════╗\n");
    printf("║          SOLUCAO NO PONTO FINAL             ║\n");
    printf("╠═════════════════════════════════════════════╣\n");
    printf("║ x = %-37.6f║\n", resultado.pontos[resultado.n_pontos - 1].x);
    printf("║ y(Euler) = %-30.8f║\n", resultado.pontos[resultado.n_pontos - 1].y_euler);
    
    if (resultado.tem_solucao_exata) {
        printf("║ y(Exato) = %-30.8f║\n", resultado.pontos[resultado.n_pontos - 1].y_exato);
        printf("║ Erro = %-34.6e║\n", resultado.pontos[resultado.n_pontos - 1].erro);
    }
    
    printf("╚═════════════════════════════════════════════╝\n");
    
    // Opção de salvar
    printf("\nDeseja salvar resultados em arquivo? (1-Sim, 0-Não): ");
    int salvar;
    char buffer[10];
    if (fgets(buffer, sizeof(buffer), stdin)) {
        sscanf(buffer, "%d", &salvar);
        
        if (salvar == 1) {
            char nome_arquivo[MAX_NOME];
            printf("Nome do arquivo (ex: resultado.txt): ");
            if (fgets(nome_arquivo, sizeof(nome_arquivo), stdin)) {
                nome_arquivo[strcspn(nome_arquivo, "\n")] = 0;  // Remove \n
                
                FILE *arquivo = fopen(nome_arquivo, "w");
                if (arquivo) {
                    fprintf(arquivo, "# Metodo de Euler - Resultados\n");
                    fprintf(arquivo, "# EDO: %s\n", edo->formula);
                    fprintf(arquivo, "# Condicao inicial: y(%.6f) = %.6f\n", x0, y0);
                    fprintf(arquivo, "# Passo: h = %.6f\n", h);
                    fprintf(arquivo, "# Numero de pontos: %d\n\n", resultado.n_pontos);
                    
                    if (resultado.tem_solucao_exata) {
                        fprintf(arquivo, "n\tx\ty_euler\ty_exato\terro\n");
                        for (int i = 0; i < resultado.n_pontos; i++) {
                            fprintf(arquivo, "%d\t%.8f\t%.10f\t%.10f\t%.6e\n",
                                    i, resultado.pontos[i].x, resultado.pontos[i].y_euler,
                                    resultado.pontos[i].y_exato, resultado.pontos[i].erro);
                        }
                    } else {
                        fprintf(arquivo, "n\tx\ty_euler\n");
                        for (int i = 0; i < resultado.n_pontos; i++) {
                            fprintf(arquivo, "%d\t%.8f\t%.10f\n",
                                    i, resultado.pontos[i].x, resultado.pontos[i].y_euler);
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

void menu_comparar_passos(void) {
    printf("\n╔═════════════════════════════════════════════════════════════════════╗\n");
    printf("║              COMPARAR DIFERENTES TAMANHOS DE PASSO                  ║\n");
    printf("╚═════════════════════════════════════════════════════════════════════╝\n");
    
    int id = ler_inteiro("\nEscolha a EDO (1-6): ", 1, NUM_EXEMPLOS);
    EDOExemplo *edo = &exemplos[id - 1];
    
    if (!edo->tem_solucao) {
        printf("\n⚠ Esta EDO nao tem solução analitica disponivel.\n");
        printf("   Comparacao de erro nao sera possivel.\n");
    }
    
    printf("\n═══ CONDIÇÃO INICIAL ═══\n");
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
    
    // Executar e armazenar resultados
    ResultadoEuler resultados[5];
    for (int i = 0; i < n_passos; i++) {
        resultados[i] = metodo_euler(edo -> funcao, edo -> solucao, x0, y0, xf, passos[i]);
    }
    
    // Exibir tabela comparativa
    printf("\n╔═══════════════════════════════════════════════════════════════════════╗\n");
    printf("║                    COMPARACAO DE TAMANHOS DE PASSO                    ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════════╣\n");
    
    if (edo->tem_solucao) {
        printf("║   h      │  Passos  │   y(xf)     │  y_exato(xf) │  Erro Final      ║\n");
        printf("╠═══════════════════════════════════════════════════════════════════════╣\n");
        
        for (int i = 0; i < n_passos; i++) {
            int idx_final = resultados[i].n_pontos - 1;
            printf("║ %.6f │  %6d  │ %11.6f │  %11.6f  │  %11.4e ║\n",
                   passos[i], resultados[i].n_pontos,
                   resultados[i].pontos[idx_final].y_euler,
                   resultados[i].pontos[idx_final].y_exato,
                   resultados[i].pontos[idx_final].erro);
        }
    } else {
        printf("║   h      │  Passos  │   y(xf)     │                              ║\n");
        printf("╠═══════════════════════════════════════════════════════════════════════╣\n");
        
        for (int i = 0; i < n_passos; i++) {
            int idx_final = resultados[i].n_pontos - 1;
            printf("║ %.6f │  %6d  │ %11.6f │                              ║\n",
                   passos[i], resultados[i].n_pontos,
                   resultados[i].pontos[idx_final].y_euler);
        }
    }
    
    printf("╚═══════════════════════════════════════════════════════════════════════╝\n");
    
    if (edo->tem_solucao) {
        printf("\n═══ ANÁLISE ═══\n");
        printf("• O erro diminui quando h diminui (convergencia de ordem O(h))\n");
        printf("• Metodo de Euler tem erro de truncamento local O(h²)\n");
        printf("• Erro global acumulado é O(h)\n");
    }
    
    // Liberar memória
    for (int i = 0; i < n_passos; i++) {
        liberar_resultado(&resultados[i]);
    }
}

void menu_estimar_erro(void) {
    printf("\n╔═════════════════════════════════════════════════════════════════════╗\n");
    printf("║                    ESTIMATIVA DE ERRO DO METODO                     ║\n");
    printf("╚═════════════════════════════════════════════════════════════════════╝\n");
    
    printf("\n");
    printf("O Metodo de Euler tem:\n");
    printf("  • Erro de truncamento LOCAL:  τₙ = O(h²)\n");
    printf("  • Erro de truncamento GLOBAL: Eₙ = O(h)\n\n");
    printf("Para uma EDO dy/dx = f(x,y) bem-comportada no intervalo [x₀, xf]:\n\n");
    printf("  |y(xₙ) - yₙ| ≤ (h·M/2L) · (e^(L(xₙ-x₀)) - 1)\n\n");
    printf("onde:\n");
    printf("  M = max|f''(x)| no intervalo\n");
    printf("  L = max|∂f/∂y| (constante de Lipschitz)\n\n");
    
    printf("═══ CALCULO PRÁTICO ═══\n");
    double h = ler_double("Tamanho do passo h: ");
    double M = ler_double("Estimativa de M (max|f''|): ");
    double L = ler_double("Estimativa de L (max|∂f/∂y|): ");
    double x0 = ler_double("x₀: ");
    double xf = ler_double("xf: ");
    
    double erro_estimado = (h * M / (2.0 * L)) * (exp(L * (xf - x0)) - 1.0);
    
    printf("\n╔═══════════════════════════════════════════╗\n");
    printf("║        ERRO GLOBAL ESTIMADO               ║\n");
    printf("╠═══════════════════════════════════════════╣\n");
    printf("║ E(xf) ≤ %.6e                      ║\n", erro_estimado);
    printf("╚═══════════════════════════════════════════╝\n");
    
    printf("\n💡 Dica: Para reduzir o erro pela metade, use h/2.\n");
}

void menu_teoria(void) {
    printf("\n╔═════════════════════════════════════════════════════════════════════╗\n");
    printf("║                  TEORIA - METODO DE EULER                           ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════╣\n");
    printf("║                                                                     ║\n");
    printf("║ PROBLEMA DE VALOR INICIAL (PVI):                                    ║\n");
    printf("║                                                                     ║\n");
    printf("║   dy/dx = f(x, y)                                                   ║\n");
    printf("║   y(x₀) = y₀                                                        ║\n");
    printf("║                                                                     ║\n");
    printf("║ METODO DE EULER (formula recursiva):                                ║\n");
    printf("║                                                                     ║\n");
    printf("║   yₙ₊₁ = yₙ + h·f(xₙ, yₙ)                                             ║\n");
    printf("║                                                                     ║\n");
    printf("║   onde: xₙ = x₀ + n·h                                               ║\n");
    printf("║         h = tamanho do passo                                        ║\n");
    printf("║                                                                     ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════╣\n");
    printf("║                                                                     ║\n");
    printf("║ INTERPRETACAO GEOMETRICA:                                           ║\n");
    printf("║                                                                     ║\n");
    printf("║   Em cada ponto (xₙ, yₙ):                                            ║\n");
    printf("║     • Calcula-se a derivada: dy/dx = f(xₙ, yₙ)                       ║\n");
    printf("║     • Traça-se reta tangente com inclinacao f(xₙ, yₙ)                ║\n");
    printf("║     • Segue-se a reta por distancia h                               ║\n");
    printf("║     • Novo ponto: (xₙ₊₁, yₙ₊₁)                                       ║\n");
    printf("║                                                                     ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════╣\n");
    printf("║                                                                     ║\n");
    printf("║ ANÁLISE DE ERRO:                                                    ║\n");
    printf("║                                                                     ║\n");
    printf("║   • Erro de truncamento local:  τₙ = O(h²)                          ║\n");
    printf("║   • Erro global acumulado:      Eₙ = O(h)                           ║\n");
    printf("║                                                                     ║\n");
    printf("║   Reduzindo h pela metade → erro reduz pela metade                  ║\n");
    printf("║                                                                     ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════╣\n");
    printf("║                                                                     ║\n");
    printf("║ VANTAGENS:                                                          ║\n");
    printf("║   ✓ Simples de implementar                                          ║\n");
    printf("║   ✓ Requer apenas avaliacao de f(x,y)                               ║\n");
    printf("║   ✓ Baixo custo computacional por passo                             ║\n");
    printf("║   ✓ Intuitivo geometricamente                                       ║\n");
    printf("║                                                                     ║\n");
    printf("║ LIMITACOES:                                                         ║\n");
    printf("║   ⚠ Convergencia lenta (ordem 1)                                    ║\n");
    printf("║   ⚠ Erro cresce com distância de x₀                                 ║\n");
    printf("║   ⚠ Requer h pequeno para boa precisao                              ║\n");
    printf("║   ⚠ Problemas stiff requerem h muito pequeno                        ║\n");
    printf("║                                                                     ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════╣\n");
    printf("║                                                                     ║\n");
    printf("║ QUANDO USAR:                                                        ║\n");
    printf("║   • Problemas nao-stiff                                             ║\n");
    printf("║   • Quando simplicidade e mais importante que precisao              ║\n");
    printf("║   • Testes rapidos e prototipos                                     ║\n");
    printf("║   • Ensino de metodos numericos                                     ║\n");
    printf("║                                                                     ║\n");
    printf("║ MÉTODOS MAIS PRECISOS:                                              ║\n");
    printf("║   → Euler Modificado (ordem 2)                                      ║\n");
    printf("║   → Runge-Kutta 2a ordem (ordem 2)                                  ║\n");
    printf("║   → Runge-Kutta 4a ordem (ordem 4)                                  ║\n");
    printf("║                                                                     ║\n");
    printf("╚═════════════════════════════════════════════════════════════════════╝\n");
    
    printf("\nPressione Enter para continuar...");
    getchar();
}

void menu_atalho_rapido(void) {
    printf("\n╔═════════════════════════════════════════════════════════════════════╗\n");
    printf("║                       ATALHO RAPIDO                                 ║\n");
    printf("╚═════════════════════════════════════════════════════════════════════╝\n");
    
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
    
    ResultadoEuler resultado = metodo_euler(edo -> funcao, edo -> solucao, x0, y0, xf, h);
    
    int idx_final = resultado.n_pontos - 1;
    
    printf("\n═══ RESULTADO ═══\n");
    printf("EDO: %s\n", edo->formula);
    printf("y(%.6f) = %.10f\n", resultado.pontos[idx_final].x, 
           resultado.pontos[idx_final].y_euler);
    
    if (resultado.tem_solucao_exata) {
        printf("y_exato = %.10f\n", resultado.pontos[idx_final].y_exato);
        printf("Erro = %.6e\n", resultado.pontos[idx_final].erro);
    }
    
    liberar_resultado(&resultado);
}

// ============================================================================
// MENU PRINCIPAL
// ============================================================================

void exibir_menu_principal(void) {
    printf("\n╔═════════════════════════════════════════════════════════════════════╗\n");
    printf("║                    METODO DE EULER - MENU PRINCIPAL                 ║\n");
    printf("╠═════════════════════════════════════════════════════════════════════╣\n");
    printf("║                                                                     ║\n");
    printf("║  [1] Resolver EDO (com tabela detalhada)                            ║\n");
    printf("║  [2] Comparar diferentes tamanhos de passo                          ║\n");
    printf("║  [3] Estimar erro do metodo                                         ║\n");
    printf("║  [4] Teoria do metodo de Euler                                      ║\n");
    printf("║  [5] Atalho rapido                                                  ║\n");
    printf("║  [0] Sair                                                           ║\n");
    printf("║                                                                     ║\n");
    printf("╚═════════════════════════════════════════════════════════════════════╝\n");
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
                menu_comparar_passos();
                break;
            case 3:
                menu_estimar_erro();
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
                printf("⚠ Opção invalida!\n");
        }
        
        printf("\nPressione Enter para continuar...");
        getchar();
    }
    
    return 0;
}
