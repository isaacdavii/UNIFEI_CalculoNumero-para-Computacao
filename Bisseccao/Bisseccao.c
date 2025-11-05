/*

Cálculo Numérico para Computação

Método da Bissecção para Determinação de Raízes

Objetivo:
    - Encontrar raízes de funções contínuas usando o método da bissecção
    - Garantir convergência através do Teorema de Bolzano
    - Controlar precisão e número máximo de iterações
    - Exibir tabela com evolução das iterações

Fundamento Teórico:
    Teorema de Bolzano: Se f é contínua em [a,b] e f(a)·f(b) < 0,
    então existe pelo menos uma raiz c ∈ (a,b) tal que f(c) = 0.

Algoritmo:
    1. Verificar se f(a)·f(b) < 0
    2. Calcular ponto médio: x = (a+b)/2
    3. Se f(a)·f(x) < 0, então raiz em [a,x] → b = x
    4. Caso contrário, raiz em [x,b] → a = x
    5. Repetir até atingir precisão ou máximo de iterações

Compilação e execução (LINUX):
    gcc -Wall Bisseccao.c -o bisseccao -lm
    ./bisseccao

*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITER 100 // Número máximo de iterações padrão
#define PRECISAO_PADRAO 1e-5 // Precisão padrão

// ========================================
// Função a ser analisada
// Modificar esta função conforme necessário
// ========================================
double funcao(double x) {
    // Exemplo: f(x) = x³ - 9x + 3
    return x * x * x - 9 * x + 3;

    // Outros exemplos:
    // return x*x - 4;                    // f(x) = x² - 4
    // return pow(x, 3) - x - 2;          // f(x) = x³ - x - 2
    // return exp(x) - 3*x;               // f(x) = e^x - 3x
    // return x*sin(x) - 1;               // f(x) = x·sen(x) - 1
    // return pow(2, x) - 2*x*x + 1;      // f(x) = 2^x - 2x² + 1
}

// ========================================
// Função para exibir cabeçalho
// ========================================
void exibir_cabecalho() {
    printf("\n");
    printf("========================================\n");
    printf("   MÉTODO DA BISSECÇÃO\n");
    printf("   Cálculo de Raízes de Funções\n");
    printf("========================================\n\n");
}

// ========================================
// Função para exibir cabeçalho da tabela
// ========================================
void exibir_cabecalho_tabela() {
    printf("\n");
    printf("%-5s %-15s %-15s %-15s %-15s %-15s %-15s\n",
           "Iter", "a", "b", "x", "f(a)", "f(x)", "|b-a|");
    printf("--------------------------------------------------------------------------------------------------\n");
}

// ========================================
// Função principal do método da bissecção
// ========================================
double bisseccao(double a, double b, double precisao, int max_iter, int mostrar_tabela) {
    double x, fa, fx, intervalo;
    int iter = 0;

    // Verificar condição do Teorema de Bolzano
    fa = funcao(a);
    double fb = funcao(b);

    if (fa * fb > 0) {
        printf("\nERRO: f(a) e f(b) devem ter sinais opostos!\n");
        printf("f(%.4lf) = %.6lf\n", a, fa);
        printf("f(%.4lf) = %.6lf\n", b, fb);
        printf("Nao e possivel garantir a existencia de raiz no intervalo [%.4lf, %.4lf]\n", a, b);
        return NAN;
    }

    if (mostrar_tabela) {
        exibir_cabecalho_tabela();
    }

    // Iterações do método
    while (iter < max_iter) {
        // Calcular ponto médio
        x = (a + b) / 2.0;
        fa = funcao(a);
        fx = funcao(x);
        intervalo = fabs(b - a);

        // Exibir iteração atual
        if (mostrar_tabela) {
            printf("%-5d %-15.8lf %-15.8lf %-15.8lf %-15.8lf %-15.8lf %-15.8lf\n",
                   iter, a, b, x, fa, fx, intervalo);
        }

        // Verificar critérios de parada
        if (fabs(fx) < precisao || intervalo < precisao) {
            if (mostrar_tabela) {
                printf("--------------------------------------------------------------------------------------------------\n");
            }
            return x;
        }

        // Atualizar intervalo
        if (fa * fx < 0) {
            b = x; // Raiz está em [a, x]
        } else {
            a = x; // Raiz está em [x, b]
        }

        iter++;
    }

    if (mostrar_tabela) {
        printf("--------------------------------------------------------------------------------------------------\n");
    }

    printf("\nAVISO: Numero maximo de iteracoes atingido!\n");
    return (a + b) / 2.0;
}

// ========================================
// Função para calcular número de iterações
// ========================================
int calcular_numero_iteracoes(double a, double b, double precisao) {
    // Fórmula: n ≥ log₂((b-a)/ε)
    return (int)ceil(log2(fabs(b - a) / precisao));
}

// ========================================
// Função para localizar intervalos com raízes
// ========================================
void localizar_raizes(double x_min, double x_max, double passo) {
    double x, fx, fx_ant;
    int num_raizes = 0;

    printf("\n========================================\n");
    printf("LOCALIZAÇÃO DE INTERVALOS COM RAÍZES\n");
    printf("========================================\n");
    printf("Intervalo: [%.2lf, %.2lf]\n", x_min, x_max);
    printf("Passo: %.2lf\n\n", passo);

    printf("%-15s %-15s %-15s\n", "x", "f(x)", "Sinal");
    printf("---------------------------------------------\n");

    x = x_min;
    fx_ant = funcao(x);
    printf("%-15.4lf %-15.6lf %-15s\n", x, fx_ant, (fx_ant > 0) ? "+" : "-");

    x += passo;

    while (x <= x_max) {
        fx = funcao(x);
        printf("%-15.4lf %-15.6lf %-15s", x, fx, (fx > 0) ? "+" : "-");

        // Mudança de sinal indica possível raiz
        if (fx_ant * fx < 0) {
            printf(" ← MUDANÇA DE SINAL! Raiz em [%.4lf, %.4lf]", x - passo, x);
            num_raizes++;
        }

        printf("\n");
        fx_ant = fx;
        x += passo;
    }

    printf("---------------------------------------------\n");
    printf("Total de intervalos com mudança de sinal: %d\n", num_raizes);
}

// ========================================
// Menu interativo
// ========================================
void menu() {
    int opcao, mostrar_tabela, max_iter;
    double a, b, precisao, x_min, x_max, passo;
    double raiz;
    int iter_estimado;

    exibir_cabecalho();

    do {
        printf("\n========================================\n");
        printf("MENU PRINCIPAL\n");
        printf("========================================\n");
        printf("1. Calcular raiz (Metodo da Bisseccao)\n");
        printf("2. Localizar intervalos com raizes\n");
        printf("3. Estimar numero de iteracoes\n");
        printf("4. Calcular raiz com parametros padrao\n");
        printf("0. Sair\n");
        printf("========================================\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
        case 1:
            printf("\n--- Calculo de Raiz ---\n");
            printf("Digite o intervalo [a, b]:\n");
            printf("a = ");
            scanf("%lf", &a);
            printf("b = ");
            scanf("%lf", &b);

            printf("Digite a precisão desejada (ex: 0.00001): ");
            scanf("%lf", &precisao);

            printf("Digite o número máximo de iterações (ex: 100): ");
            scanf("%d", &max_iter);

            printf("Mostrar tabela de iterações? (1-Sim, 0-Não): ");
            scanf("%d", &mostrar_tabela);

            raiz = bisseccao(a, b, precisao, max_iter, mostrar_tabela);

            if (!isnan(raiz)) {
                printf("\n========================================\n");
                printf("RESULTADO\n");
                printf("========================================\n");
                printf("Raiz encontrada: x = %.10lf\n", raiz);
                printf("f(x) = %.10lf\n", funcao(raiz));
                printf("Intervalo final: [%.10lf, %.10lf]\n", raiz - precisao, raiz + precisao);
                printf("========================================\n");
            }
            break;

        case 2:
            printf("\n--- Localizacao de Raizes ---\n");
            printf("Digite o intervalo de busca [x_min, x_max]:\n");
            printf("x_min = ");
            scanf("%lf", &x_min);
            printf("x_max = ");
            scanf("%lf", &x_max);
            printf("Digite o passo (ex: 0.5): ");
            scanf("%lf", &passo);

            localizar_raizes(x_min, x_max, passo);
            break;

        case 3:
            printf("\n--- Estimativa de Numero de Iteracoes ---\n");
            printf("Digite o intervalo [a, b]:\n");
            printf("a = ");
            scanf("%lf", &a);
            printf("b = ");
            scanf("%lf", &b);
            printf("Digite a precisão desejada: ");
            scanf("%lf", &precisao);

            iter_estimado = calcular_numero_iteracoes(a, b, precisao);

            printf("\n========================================\n");
            printf("Numero estimado de iteracoes: %d\n", iter_estimado);
            printf("Formula: n ≥ log₂((b-a)/ε)\n");
            printf("         n ≥ log₂((%.4lf)/%.6lf)\n", fabs(b - a), precisao);
            printf("         n ≥ %.2lf\n", log2(fabs(b - a) / precisao));
            printf("========================================\n");
            break;

        case 4:
            printf("\n--- Calculo Rapido (Padrao) ---\n");
            printf("Digite o intervalo [a, b]:\n");
            printf("a = ");
            scanf("%lf", &a);
            printf("b = ");
            scanf("%lf", &b);

            printf("\nUsando parametros padrao:\n");
            printf("  - Precisao: %.0e\n", PRECISAO_PADRAO);
            printf("  - Max. iteracoes: %d\n", MAX_ITER);

            raiz = bisseccao(a, b, PRECISAO_PADRAO, MAX_ITER, 0);

            if (!isnan(raiz)) {
                printf("\n========================================\n");
                printf("Raiz encontrada: x = %.10lf\n", raiz);
                printf("f(x) = %.10lf\n", funcao(raiz));
                printf("========================================\n");
            }
            break;

        case 0:
            printf("\nEncerrando programa...\n");
            break;

        default:
            printf("\nOpcao invalida! Tente novamente.\n");
        }

    } while (opcao != 0);
}

// ========================================
// Função principal
// ========================================
int main() {
    menu();
    return 0;
}
