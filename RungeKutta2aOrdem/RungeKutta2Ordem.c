/*

Cálculo Numérico para Computação - CMAC05

Método de Runge-Kutta de 2ª Ordem (RK2)

Objetivo:
    1. Resolver numericamente equações diferenciais ordinárias (EDO) de 1ª ordem
    2. Implementar o método de Runge-Kutta de 2ª Ordem (também chamado de Método do Ponto Médio ou Heun)
    3. Comparar com solução analítica quando disponível
    4. Permitir entrada de parâmetros via teclado ou arquivo
    5. Gerar tabela de valores e análise de erro

Forma geral da EDO:
    dy/dx = f(x, y)
    y(x₀) = y₀  (condição inicial)

Compilar e execução (LINUX):
    gcc -Wall RungeKutta2Ordem.c -o rk2 -lm
    ./rk2

*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_PASSOS 10000 // Máximo de passos permitidos

// ============================================
// DEFINIÇÃO DA FUNÇÃO f(x, y)
// ============================================
// MODIFIQUE ESTA FUNÇÃO DE ACORDO COM SEU PROBLEMA
double f(double x, double y) {
    // Exemplo 1: dy/dx = y*x² - 1.1*y
    return (y * x * x - 1.1 * y);
    
    // Exemplo 2: dy/dx = x + y
    // return x + y;
    
    // Exemplo 3: dy/dx = -2*x*y
    // return -2 * x * y;
    
    // Exemplo 4: dy/dx = y
    // return y;
}

// ============================================
// SOLUÇÃO ANALÍTICA (SE CONHECIDA)
// ============================================
// MODIFIQUE PARA COMPARAR COM A SOLUÇÃO EXATA
double solucao_analitica(double x, double y0, double x0) {
    // Se não houver solução analítica, retorne 0
    // return 0;
    
    // Exemplo para dy/dx = y, y(0) = y0
    // Solução: y = y0 * e^x
    // return y0 * exp(x - x0);
    
    // Para o exemplo atual, não há solução simples
    return 0;
}

// Verifica se há solução analítica disponível
int tem_solucao_analitica() {
    // Retorne 1 se implementou a solução analítica, 0 caso contrário
    return 0;
}

// ============================================
// ESTRUTURAS DE DADOS
// ============================================
typedef struct {
    double x[MAX_PASSOS];
    double y[MAX_PASSOS];
    double y_exato[MAX_PASSOS];
    double erro[MAX_PASSOS];
    int n_pontos;
} ResultadosRK;

typedef struct {
    double x0;
    double y0;
    double x_final;
    double h;
    int n_passos;
} ParametrosRK;

// ============================================
// MÉTODO DE RUNGE-KUTTA 2ª ORDEM
// ============================================
void runge_kutta_2(ParametrosRK *params, ResultadosRK *resultados) {
    double x = params -> x0;
    double y = params -> y0;
    double k1, k2;
    int i;
    
    printf("\n==============================================\n");
    printf("     METODO DE RUNGE-KUTTA 2ª ORDEM\n");
    printf("==============================================\n\n");
    
    printf("Formula: y_{n+1} = y_n + h/2 * (k₁ + k₂)\n");
    printf("onde:\n");
    printf("  k₁ = f(xₙ, yₙ)\n");
    printf("  k₂ = f(xₙ + h, yₙ + h*k₁)\n\n");
    
    printf("Condicao inicial: y(%.4f) = %.6f\n", x, y);
    printf("Passo (h): %.6f\n", params -> h);
    printf("Numero de passos: %d\n", params -> n_passos);
    printf("Intervalo: [%.4f, %.4f]\n\n", params -> x0, params -> x_final);
    
    // Armazena condição inicial
    resultados -> x[0] = x;
    resultados -> y[0] = y;
    resultados -> n_pontos = params -> n_passos + 1;
    
    if (tem_solucao_analitica()) {
        resultados -> y_exato[0] = solucao_analitica(x, params -> y0, params -> x0);
        resultados -> erro[0] = fabs(y - resultados -> y_exato[0]);
    }
    
    printf("---------------------------------------------------------------------\n");
    printf("  i  |     xᵢ      |      yᵢ       |      k₁       |      k₂      \n");
    printf("---------------------------------------------------------------------\n");
    printf("  0  | %10.6f | %12.8f |       -       |      -       \n", x, y);
    
    // Loop principal
    for (i = 1; i <= params -> n_passos; i++) {
        // Calcula k1
        k1 = f(x, y);
        
        // Calcula k2
        k2 = f(x + params -> h, y + params -> h * k1);
        
        // Atualiza y usando RK2
        y = y + (params -> h / 2.0) * (k1 + k2);
        
        // Atualiza x
        x = x + params -> h;
        
        // Armazena resultados
        resultados -> x[i] = x;
        resultados -> y[i] = y;
        
        if (tem_solucao_analitica()) {
            resultados -> y_exato[i] = solucao_analitica(x, params -> y0, params -> x0);
            resultados -> erro[i] = fabs(y - resultados -> y_exato[i]);
        }
        
        printf(" %3d | %10.6f | %12.8f | %12.8f | %12.8f\n", i, x, y, k1, k2);
    }
    
    printf("---------------------------------------------------------------------\n");
}

// ============================================
// EXIBIÇÃO DOS RESULTADOS
// ============================================
void exibir_resultados(ResultadosRK *resultados, ParametrosRK *params) {
    printf("\n==============================================\n");
    printf("      TABELA DE RESULTADOS COMPLETA\n");
    printf("==============================================\n\n");
    
    if (tem_solucao_analitica()) {
        printf("-------------------------------------------------------------------------\n");
        printf("  i  |     xᵢ      |   y (RK2)    | y (Exato)   |    Erro      \n");
        printf("-------------------------------------------------------------------------\n");
        
        for (int i = 0; i < resultados -> n_pontos; i++) {
            printf(" %3d | %10.6f | %12.8f | %12.8f | %12.2e\n",
                   i,
                   resultados -> x[i],
                   resultados -> y[i],
                   resultados -> y_exato[i],
                   resultados -> erro[i]);
        }
        printf("-------------------------------------------------------------------------\n");
    } else {
        printf("-----------------------------------------------\n");
        printf("  i  |     xᵢ      |   y (RK2)    \n");
        printf("-----------------------------------------------\n");
        
        for (int i = 0; i < resultados -> n_pontos; i++) {
            printf(" %3d | %10.6f | %12.8f\n",
                   i,
                   resultados -> x[i],
                   resultados -> y[i]);
        }
        printf("-----------------------------------------------\n");
    }
    
    printf("\n▶ RESULTADO FINAL:\n");
    printf("  y(%.6f) = %.10f\n", resultados -> x[resultados -> n_pontos - 1],
                                   resultados -> y[resultados -> n_pontos - 1]);
    
    if (tem_solucao_analitica()) {
        double erro_final = resultados -> erro[resultados -> n_pontos - 1];
        double y_exato_final = resultados -> y_exato[resultados -> n_pontos - 1];
        double erro_relativo = fabs(erro_final / y_exato_final) * 100.0;
        
        printf("  y_exato(%.6f) = %.10f\n", resultados -> x[resultados -> n_pontos - 1],
                                             y_exato_final);
        printf("  Erro absoluto: %.2e\n", erro_final);
        printf("  Erro relativo: %.4f%%\n", erro_relativo);
    }
}

// ============================================
// ANÁLISE DE ERRO
// ============================================
void analise_erro(ResultadosRK *resultados) {
    if (!tem_solucao_analitica()) {
        printf("\n⚠ Analise de erro nao disponivel (solucao analitica nao implementada)\n");
        return;
    }
    
    printf("\n==============================================\n");
    printf("              ANALISE DE ERRO\n");
    printf("==============================================\n\n");
    
    double erro_max = 0.0;
    double erro_medio = 0.0;
    int indice_max = 0;
    
    for (int i = 0; i < resultados -> n_pontos; i++) {
        erro_medio += resultados -> erro[i];
        
        if (resultados -> erro[i] > erro_max) {
            erro_max = resultados -> erro[i];
            indice_max = i;
        }
    }
    
    erro_medio /= resultados -> n_pontos;
    
    printf("Erro maximo: %.6e\n", erro_max);
    printf("  Ocorreu em x = %.6f\n", resultados -> x[indice_max]);
    printf("  y_numerico = %.8f\n", resultados -> y[indice_max]);
    printf("  y_exato = %.8f\n\n", resultados -> y_exato[indice_max]);
    
    printf("Erro medio: %.6e\n", erro_medio);
    
    double erro_final = resultados -> erro[resultados -> n_pontos - 1];
    printf("Erro final: %.6e\n", erro_final);
}

// ============================================
// SALVAR RESULTADOS EM ARQUIVO
// ============================================
void salvar_resultados(ResultadosRK *resultados, ParametrosRK *params, const char *nome_arquivo) {
    FILE *arquivo = fopen(nome_arquivo, "w");
    
    if (arquivo == NULL) {
        printf("Erro ao criar arquivo '%s'\n", nome_arquivo);
        return;
    }
    
    fprintf(arquivo, "# Resultados do Metodo de Runge-Kutta 2ª Ordem\n");
    fprintf(arquivo, "# Condicao inicial: y(%.6f) = %.6f\n", params -> x0, params -> y0);
    fprintf(arquivo, "# Passo h = %.6f\n", params -> h);
    fprintf(arquivo, "# Numero de passos: %d\n", params -> n_passos);
    fprintf(arquivo, "#\n");
    
    if (tem_solucao_analitica()) {
        fprintf(arquivo, "# x\ty_numerico\ty_exato\terro\n");
        for (int i = 0; i < resultados -> n_pontos; i++) {
            fprintf(arquivo, "%.6f\t%.10f\t%.10f\t%.6e\n",
                    resultados -> x[i],
                    resultados -> y[i],
                    resultados -> y_exato[i],
                    resultados -> erro[i]);
        }
    } else {
        fprintf(arquivo, "# x\ty_numerico\n");
        for (int i = 0; i < resultados -> n_pontos; i++) {
            fprintf(arquivo, "%.6f\t%.10f\n",
                    resultados -> x[i],
                    resultados -> y[i]);
        }
    }
    
    fclose(arquivo);
    printf("\n✓ Resultados salvos em '%s'\n", nome_arquivo);
}

// ============================================
// ENTRADA DE PARÂMETROS
// ============================================
void entrada_manual(ParametrosRK *params) {
    printf("\n==============================================\n");
    printf("            ENTRADA DE PARAMETROS\n");
    printf("==============================================\n\n");
    
    printf("Digite a condicao inicial:\n");
    printf("  x₀ = ");
    scanf("%lf", &params -> x0);
    printf("  y(x₀) = ");
    scanf("%lf", &params -> y0);
    
    printf("\nDigite o valor final de x:\n");
    printf("  x_final = ");
    scanf("%lf", &params -> x_final);
    
    if (params -> x_final <= params -> x0) {
        printf("ERRO: x_final deve ser maior que x₀!\n");
        exit(1);
    }
    
    printf("\nEscolha o metodo de definicao do passo:\n");
    printf("  1 - Especificar o tamanho do passo (h)\n");
    printf("  2 - Especificar o numero de passos (n)\n");
    printf("  Opção: ");
    
    int opcao;
    scanf("%d", &opcao);
    
    if (opcao == 1) {
        printf("  Digite o passo h: ");
        scanf("%lf", &params -> h);
        params -> n_passos = (int)((params -> x_final - params -> x0) / params -> h);
        
        // Ajusta x_final para ser múltiplo exato de h
        params -> x_final = params -> x0 + params -> n_passos * params -> h;
        
    } else if (opcao == 2) {
        printf("  Digite o número de passos: ");
        scanf("%d", &params -> n_passos);
        params -> h = (params -> x_final - params -> x0) / params -> n_passos;
        
    } else {
        printf("Opcao invalida! Usando numero de passos = 10\n");
        params -> n_passos = 10;
        params -> h = (params -> x_final - params -> x0) / params -> n_passos;
    }
    
    if (params -> n_passos > MAX_PASSOS) {
        printf("AVISO: Numero de passos excede o maximo (%d). Limitando...\n", MAX_PASSOS);
        params -> n_passos = MAX_PASSOS;
        params -> h = (params -> x_final - params -> x0) / params -> n_passos;
    }
}

void entrada_arquivo(ParametrosRK *params, const char *nome_arquivo) {
    FILE *arquivo = fopen(nome_arquivo, "r");
    
    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo '%s'\n", nome_arquivo);
        printf("Usando entrada manual...\n");
        entrada_manual(params);
        return;
    }
    
    // Lê parâmetros do arquivo
    // Formato: x0 y0 x_final h
    if (fscanf(arquivo, "%lf %lf %lf %lf", 
               &params -> x0, &params -> y0, &params -> x_final, &params -> h) != 4) {
        printf("Erro ao ler parametros do arquivo!\n");
        fclose(arquivo);
        entrada_manual(params);
        return;
    }
    
    fclose(arquivo);
    
    params -> n_passos = (int)((params -> x_final - params -> x0) / params -> h);
    
    printf("\nParametros lidos do arquivo '%s':\n", nome_arquivo);
    printf("  x₀ = %.6f\n", params -> x0);
    printf("  y₀ = %.6f\n", params -> y0);
    printf("  x_final = %.6f\n", params -> x_final);
    printf("  h = %.6f\n", params -> h);
    printf("  n_passos = %d\n", params -> n_passos);
}

// ============================================
// EXIBIÇÃO DA FUNÇÃO
// ============================================
void exibir_problema() {
    printf("\n==============================================\n");
    printf("             PROBLEMA A RESOLVER\n");
    printf("==============================================\n\n");
    
    printf("Equacao diferencial: dy/dx = f(x, y)\n\n");
    
    printf("Funcao implementada:\n");
    printf("  f(x, y) = y*x² - 1.1*y\n\n");
    
    printf("⚠ IMPORTANTE: Para resolver outra EDO, modifique\n");
    printf("   a funcao f(x, y) no codigo-fonte.\n");
}

// ============================================
// MENU PRINCIPAL
// ============================================
void menu_principal() {
    printf("==============================================\n");
    printf("        METODO DE RUNGE-KUTTA 2ª ORDEM\n");
    printf("        Resolucao Numerica de EDOs\n");
    printf("==============================================\n");
}

// ============================================
// FUNÇÃO PRINCIPAL
// ============================================
int main() {
    ParametrosRK params;
    ResultadosRK resultados;
    int opcao_entrada, opcao_salvar;
    char nome_arquivo[100];
    
    menu_principal();
    exibir_problema();
    
    printf("\n==============================================\n");
    printf("            OPCOES DE ENTRADA\n");
    printf("==============================================\n\n");
    printf("Escolha a forma de entrada dos parametros:\n");
    printf("  1 - Entrada manual\n");
    printf("  2 - Leitura de arquivo\n");
    printf("  Opcao: ");
    scanf("%d", &opcao_entrada);
    
    if (opcao_entrada == 2) {
        printf("Digite o nome do arquivo: ");
        scanf("%s", nome_arquivo);
        entrada_arquivo(&params, nome_arquivo);
    } else {
        entrada_manual(&params);
    }
    
    // Executa o método de Runge-Kutta 2ª Ordem
    runge_kutta_2(&params, &resultados);
    
    // Exibe resultados
    exibir_resultados(&resultados, &params);
    
    // Análise de erro (se houver solução analítica)
    analise_erro(&resultados);
    
    // Opção de salvar resultados
    printf("\n==============================================\n");
    printf("Deseja salvar os resultados em arquivo?\n");
    printf("  1 - Sim\n");
    printf("  2 - Nao\n");
    printf("  Opcao: ");
    scanf("%d", &opcao_salvar);
    
    if (opcao_salvar == 1) {
        printf("Digite o nome do arquivo de saída: ");
        scanf("%s", nome_arquivo);
        salvar_resultados(&resultados, &params, nome_arquivo);
    }
    
    printf("\n==============================================\n");
    printf("           Programa finalizado!\n");
    printf("==============================================\n\n");
    
    return 0;
}
