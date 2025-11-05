/*

Cálculo Numérico para Computação - CMAC05

Método de Interpolação Polinomial (Sistema Linear)

Objetivo:
    1. Encontrar os coeficientes de um polinômio interpolador resolvendo um sistema linear.
    2. Dado n pontos, determinar o polinômio P(x) = a₀ + a₁x + a₂x² + ... + aₙ₋₁xⁿ⁻¹
    3. Resolver o sistema usando Eliminação de Gauss
    4. Avaliar o polinômio em pontos específicos
    5. Suportar entrada manual ou por arquivo

Compilar e execução (LINUX):
    gcc -Wall InterpolacaoPolinomial.c -o interpol -lm
    ./interpol

*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_PONTOS 10 // Máximo de pontos para interpolação

typedef struct {
    double x[MAX_PONTOS];
    double y[MAX_PONTOS];
    int n;
} Pontos;

typedef struct {
    double coef[MAX_PONTOS];
    int grau;
} Polinomio;

// Função para imprimir a matriz aumentada
void imprimir_matriz(double matriz[MAX_PONTOS][MAX_PONTOS + 1], int n) {
    printf("\nMatriz aumentada do sistema:\n");
    printf("---------------------------------------------\n");
    
    for (int i = 0; i < n; i++) {
        printf("| ");
        for (int j = 0; j < n; j++) {
            printf("%10.4f ", matriz[i][j]);
        }
        printf("| %10.4f |\n", matriz[i][n]);
    }
    printf("---------------------------------------------\n");
}

// Função para construir o sistema linear de Vandermonde
void construir_sistema(Pontos *pontos, double matriz[MAX_PONTOS][MAX_PONTOS + 1]) {
    printf("\nConstruindo sistema linear de Vandermonde...\n");
    printf("Para cada ponto (xᵢ, yᵢ): a₀ + a₁xᵢ + a₂xᵢ² + ... + aₙ₋₁xᵢⁿ⁻¹ = yᵢ\n");
    
    for (int i = 0; i < pontos->n; i++) {
        for (int j = 0; j < pontos->n; j++) {
            matriz[i][j] = pow(pontos->x[i], j);
        }
        matriz[i][pontos->n] = pontos->y[i];
    }
}

// Função para resolver o sistema por Eliminação de Gauss
int eliminacao_gauss(double matriz[MAX_PONTOS][MAX_PONTOS + 1], double solucao[MAX_PONTOS], int n) {
    int i, j, k;
    double fator, pivo;
    
    printf("\n=================================================\n");
    printf("   ELIMINACAO DE GAUSS - ETAPA DE ESCALONAMENTO\n");
    printf("=================================================\n");
    
    imprimir_matriz(matriz, n);
    
    // Escalonamento (Forward Elimination)
    for (k = 0; k < n - 1; k++) {
        // Verifica se o pivô é zero
        if (fabs(matriz[k][k]) < 1e-10) {
            // Pivoteamento parcial
            int max_linha = k;
            for (i = k + 1; i < n; i++) {
                if (fabs(matriz[i][k]) > fabs(matriz[max_linha][k])) {
                    max_linha = i;
                }
            }
            
            if (fabs(matriz[max_linha][k]) < 1e-10) {
                printf("\nERRO: Sistema singular ou mal condicionado!\n");
                return 0;
            }
            
            // Troca as linhas
            if (max_linha != k) {
                printf("\nPivoteamento: trocando linha %d com linha %d\n", k, max_linha);
                for (j = 0; j <= n; j++) {
                    double temp = matriz[k][j];
                    matriz[k][j] = matriz[max_linha][j];
                    matriz[max_linha][j] = temp;
                }
                imprimir_matriz(matriz, n);
            }
        }
        
        pivo = matriz[k][k];
        printf("\nEtapa %d - Pivo: %.4f (posicao [%d][%d])\n", k + 1, pivo, k, k);
        
        // Elimina elementos abaixo do pivô
        for (i = k + 1; i < n; i++) {
            fator = matriz[i][k] / pivo;
            
            if (fabs(fator) > 1e-10) {
                printf("  L%d = L%d - (%.4f) × L%d\n", i, i, fator, k);
                
                matriz[i][k] = 0.0;
                for (j = k + 1; j <= n; j++) {
                    matriz[i][j] -= fator * matriz[k][j];
                }
            }
        }
        
        imprimir_matriz(matriz, n);
    }
    
    printf("\n==============================================\n");
    printf("    SUBSTITUICAO RETROATIVA\n");
    printf("==============================================\n");
    
    // Substituição retroativa (Back Substitution)
    for (i = n - 1; i >= 0; i--) {
        solucao[i] = matriz[i][n];
        
        for (j = i + 1; j < n; j++) {
            solucao[i] -= matriz[i][j] * solucao[j];
        }
        
        if (fabs(matriz[i][i]) < 1e-10) {
            printf("\nERRO: Divisao por zero em [%d][%d]!\n", i, i);
            return 0;
        }
        
        solucao[i] /= matriz[i][i];
        printf("a%d = %.6f\n", i, solucao[i]);
    }
    
    return 1;
}

// Função para encontrar os coeficientes do polinômio
int encontrar_coeficientes(Pontos *pontos, Polinomio *poli) {
    double matriz[MAX_PONTOS][MAX_PONTOS + 1];
    
    poli->grau = pontos->n - 1;
    
    construir_sistema(pontos, matriz);
    
    if (!eliminacao_gauss(matriz, poli->coef, pontos->n)) {
        return 0;
    }
    
    return 1;
}

// Função para imprimir o polinômio
void imprimir_polinomio(Polinomio *poli) {
    printf("\n==============================================\n");
    printf("    POLINOMIO INTERPOLADOR\n");
    printf("==============================================\n");
    
    printf("\nP(x) = ");
    
    for (int i = 0; i <= poli->grau; i++) {
        if (i == 0) {
            printf("%.6f", poli->coef[i]);
        } else {
            if (poli->coef[i] >= 0) {
                printf(" + %.6f", poli->coef[i]);
            } else {
                printf(" - %.6f", fabs(poli->coef[i]));
            }
            
            if (i == 1) {
                printf("x");
            } else {
                printf("x^%d", i);
            }
        }
    }
    
    printf("\n\n");
    printf("Grau do polinomio: %d\n", poli->grau);
}

// Função para avaliar o polinômio em um ponto
double avaliar_polinomio(Polinomio *poli, double x) {
    double resultado = 0.0;
    
    printf("\nAvaliando P(%.4f):\n", x);
    
    for (int i = 0; i <= poli->grau; i++) {
        double termo = poli->coef[i] * pow(x, i);
        resultado += termo;
        
        if (i == 0) {
            printf("  %.6f", termo);
        } else {
            printf(" + %.6f×(%.4f)^%d", poli->coef[i], x, i);
        }
    }
    
    printf(" = %.6f\n", resultado);
    
    return resultado;
}

// Função para verificar se o polinômio passa pelos pontos originais
void verificar_interpolacao(Pontos *pontos, Polinomio *poli) {
    printf("\n==============================================\n");
    printf("    VERIFICACAO DA INTERPOLACAO\n");
    printf("==============================================\n");
    
    printf("\nVerificando se P(xᵢ) = yᵢ para todos os pontos:\n\n");
    
    int correto = 1;
    double max_erro = 0.0;
    
    for (int i = 0; i < pontos->n; i++) {
        double resultado = 0.0;
        for (int j = 0; j <= poli->grau; j++) {
            resultado += poli->coef[j] * pow(pontos->x[i], j);
        }
        
        double erro = fabs(resultado - pontos->y[i]);
        if (erro > max_erro) {
            max_erro = erro;
        }
        
        printf("P(%.4f) = %.6f  |  y = %.6f  |  Erro: %.2e\n", 
               pontos->x[i], resultado, pontos->y[i], erro);
        
        if (erro > 1e-6) {
            correto = 0;
        }
    }
    
    printf("\n");
    if (correto) {
        printf("✓ Interpolacao CORRETA! Maximo erro: %.2e\n", max_erro);
    } else {
        printf("✗ Atencao: Erro acima da tolerancia (%.2e)\n", max_erro);
    }
}

// Função para verificar se o valor está no intervalo
void verificar_intervalo(Pontos *pontos, double valor) {
    double min = pontos->x[0], max = pontos->x[0];
    
    for (int i = 1; i < pontos->n; i++) {
        if (pontos->x[i] < min) min = pontos->x[i];
        if (pontos->x[i] > max) max = pontos->x[i];
    }
    
    printf("\nIntervalo dos dados: [%.4f, %.4f]\n", min, max);
    
    if (valor < min || valor > max) {
        printf("⚠ AVISO: O valor %.4f esta FORA do intervalo!\n", valor);
        printf("         Isso é EXTRAPOLACAO e pode ser impreciso.\n");
    } else {
        printf("✓ O valor %.4f esta dentro do intervalo de interpolacao.\n", valor);
    }
}

// Função para entrada manual de dados
void entrada_manual(Pontos *pontos) {
    printf("Digite o numero de pontos (2 a %d): ", MAX_PONTOS);
    scanf("%d", &pontos->n);
    
    if (pontos->n < 2 || pontos->n > MAX_PONTOS) {
        printf("Numero invalido! Usando valor padrao: 3\n");
        pontos->n = 3;
    }
    
    printf("\nDigite os pontos (x, y):\n");
    for (int i = 0; i < pontos->n; i++) {
        printf("Ponto %d - x: ", i + 1);
        scanf("%lf", &pontos->x[i]);
        printf("Ponto %d - y: ", i + 1);
        scanf("%lf", &pontos->y[i]);
    }
    
    // Mostrar pontos digitados
    printf("\nPontos digitados:\n");
    for (int i = 0; i < pontos->n; i++) {
        printf("  (%10.4f, %10.4f)\n", pontos->x[i], pontos->y[i]);
    }
}

// Função para entrada por arquivo
int entrada_arquivo(Pontos *pontos, char *nome_arquivo) {
    FILE *arquivo = fopen(nome_arquivo, "r");
    
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo '%s'\n", nome_arquivo);
        return 0;
    }
    
    if (fscanf(arquivo, "%d", &pontos->n) != 1) {
        printf("Erro ao ler numero de pontos do arquivo\n");
        fclose(arquivo);
        return 0;
    }
    
    if (pontos->n < 2 || pontos->n > MAX_PONTOS) {
        printf("Numero de pontos invalido no arquivo: %d\n", pontos->n);
        fclose(arquivo);
        return 0;
    }
    
    printf("Lendo %d pontos do arquivo '%s':\n", pontos->n, nome_arquivo);
    
    for (int i = 0; i < pontos->n; i++) {
        if (fscanf(arquivo, "%lf %lf", &pontos->x[i], &pontos->y[i]) != 2) {
            printf("Erro ao ler ponto %d do arquivo\n", i + 1);
            fclose(arquivo);
            return 0;
        }
        printf("  Ponto %d: (%10.4f, %10.4f)\n", i + 1, pontos->x[i], pontos->y[i]);
    }
    
    fclose(arquivo);
    return 1;
}

int main() {
    Pontos pontos;
    Polinomio poli;
    int opcao;
    char nome_arquivo[100];
    
    printf("==============================================\n");
    printf("    INTERPOLACAO POLINOMIAL\n");
    printf("    Metodo do Sistema Linear (Vandermonde)\n");
    printf("==============================================\n\n");
    
    printf("Escolha a forma de entrada dos dados:\n");
    printf("1 - Entrada manual\n");
    printf("2 - Leitura de arquivo\n");
    printf("Opcao: ");
    scanf("%d", &opcao);
    
    switch (opcao) {
        case 1:
            entrada_manual(&pontos);
            break;
        case 2:
            printf("Digite o nome do arquivo: ");
            scanf("%s", nome_arquivo);
            if (!entrada_arquivo(&pontos, nome_arquivo)) {
                printf("Usando entrada manual...\n");
                entrada_manual(&pontos);
            }
            break;
        default:
            printf("Opcao invalida. Usando entrada manual.\n");
            entrada_manual(&pontos);
    }
    
    // Encontra os coeficientes do polinômio
    if (!encontrar_coeficientes(&pontos, &poli)) {
        printf("\nERRO: Nao foi possível encontrar o polinomio interpolador!\n");
        return 1;
    }
    
    // Imprime o polinômio
    imprimir_polinomio(&poli);
    
    // Verifica se a interpolação está correta
    verificar_interpolacao(&pontos, &poli);
    
    // Avalia o polinômio em um ponto
    printf("\n==============================================\n");
    printf("    AVALIACAO DO POLINOMIO\n");
    printf("==============================================\n");
    
    char continuar;
    do {
        double x_avaliacao;
        printf("\nDigite o valor de x para calcular P(x): ");
        scanf("%lf", &x_avaliacao);
        
        verificar_intervalo(&pontos, x_avaliacao);
        
        double resultado = avaliar_polinomio(&poli, x_avaliacao);
        
        printf("\n▶ RESULTADO: P(%.4f) = %.6f\n", x_avaliacao, resultado);
        
        printf("\nDeseja avaliar outro ponto? (s/n): ");
        scanf(" %c", &continuar);
        
    } while (continuar == 's' || continuar == 'S');
    
    printf("\n==============================================\n");
    printf("    Programa finalizado!\n");
    printf("==============================================\n");
    
    return 0;
}
