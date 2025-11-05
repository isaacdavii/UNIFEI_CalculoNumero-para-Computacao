/*

Cálculo Numérico para Computação – CMAC05

Método da Posição Falsa (Regula Falsi) para Determinação de Raízes

Objetivo:
  - Encontrar raízes de funções contínuas usando o método da posição falsa
  - Garantir convergência através do Teorema de Bolzano
  - Controlar precisão e número máximo de iterações
  - Exibir tabela com evolução das iterações

Fundamento Teórico:
  O método da posição falsa é uma variação do método da bissecção que utiliza
  interpolação linear em vez de divisão ao meio. A cada iteração, aproxima-se
  a função por uma reta secante entre os pontos (a, f(a)) e (b, f(b)), e
  calcula-se onde esta reta cruza o eixo x.

Fórmula:
  x = (a·f(b) - b·f(a)) / (f(b) - f(a))

Vantagens sobre Bissecção:
  - Geralmente converge mais rápido
  - Usa informação sobre os valores da função
  - Melhor aproximação do que ponto médio

Compilação e execução (LINUX):
    gcc -Wall PosicaoFalsa.c -o posicao_falsa -lm
    ./posicao_falsa

*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITER 100 // Número máximo de iterações
#define PRECISAO_PADRAO 1e-6 // Precisão padrão

// ========================================
// Função a ser analisada
// Modificar esta função conforme necessário
// ========================================
double funcao(double x) {
    // Exemplo: f(x) = x - sin(x)
    return x - sin(x);

    // Outros exemplos:
    // return x*x*x - 9*x + 3;            // f(x) = x³ - 9x + 3
    // return x*x - 4;                    // f(x) = x² - 4
    // return exp(x) - 3*x;               // f(x) = e^x - 3x
    // return x*cos(x) - 2*x*x + 3*x - 1; // f(x) = x·cos(x) - 2x² + 3x - 1
    // return pow(x, 3) - x - 2;          // f(x) = x³ - x - 2
}

// ========================================
// Função para exibir cabeçalho
// ========================================
void exibir_cabecalho() {
    printf("\n");
    printf("========================================\n");
    printf("       METODO DA POSICAO FALSA\n");
    printf("          (Regula Falsi)\n");
    printf("========================================\n\n");
}

// ========================================
// Função para exibir cabeçalho da tabela
// ========================================
void exibir_cabecalho_tabela() {
    printf("\n");
    printf("%-5s %-15s %-15s %-15s %-15s %-15s %-15s %-15s\n",
           "Iter", "a", "b", "x", "f(a)", "f(b)", "f(x)", "|f(x)|");
    printf("------------------------------------------------------------------------------------------------------\n");
}

// ========================================
// Função principal do método da posição falsa
// ========================================
double posicao_falsa(double a, double b, double precisao, int max_iter, int mostrar_tabela) {
    double x, fa, fb, fx;
    int iter = 0;
    double x_anterior = a;

    // Verificar condição do Teorema de Bolzano
    fa = funcao(a);
    fb = funcao(b);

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
        fa = funcao(a);
        fb = funcao(b);

        // Fórmula da posição falsa (interpolação linear)
        x = (a * fb - b * fa) / (fb - fa);
        fx = funcao(x);

        // Exibir iteração atual
        if (mostrar_tabela) {
            printf("%-5d %-15.8lf %-15.8lf %-15.8lf %-15.8lf %-15.8lf %-15.8lf %-15.8lf\n",
                   iter, a, b, x, fa, fb, fx, fabs(fx));
        }

        // Verificar critérios de parada
        if (fabs(fx) < precisao) {
            if (mostrar_tabela) {
                printf("------------------------------------------------------------------------------------------------------\n");
                printf("Convergencia: |f(x)| < %.0e\n", precisao);
            }
            return x;
        }

        if (iter > 0 && fabs(x - x_anterior) < precisao) {
            if (mostrar_tabela) {
                printf("------------------------------------------------------------------------------------------------------\n");
                printf("Convergencia: |x - x_anterior| < %.0e\n", precisao);
            }
            return x;
        }

        // Atualizar intervalo
        if (fa * fx < 0) {
            b = x; // Raiz está em [a, x]
        } else {
            a = x; // Raiz está em [x, b]
        }

        x_anterior = x;
        iter++;
    }

    if (mostrar_tabela) {
        printf("------------------------------------------------------------------------------------------------------\n");
    }

    printf("\nAVISO: Numero maximo de iteracoes atingido!\n");
    return x;
}

// ========================================
// Função para localizar intervalos com raízes
// ========================================
void localizar_raizes(double x_min, double x_max, double passo) {
    double x, fx, fx_ant;
    int num_raizes = 0;

    printf("\n========================================\n");
    printf("  LOCALIZACAO DE INTERVALOS COM RAIZES\n");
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
            printf(" ← MUDANCA DE SINAL! Raiz em [%.4lf, %.4lf]", x - passo, x);
            num_raizes++;
        }

        printf("\n");
        fx_ant = fx;
        x += passo;
    }

    printf("---------------------------------------------\n");
    printf("Total de intervalos com mudanca de sinal: %d\n", num_raizes);
}

// ========================================
// Comparação: Posição Falsa vs Bissecção
// ========================================
void comparar_metodos(double a, double b, double precisao) {
    double raiz_pf, raiz_bis;
    int iter_pf = 0, iter_bis = 0;
    double x_pf, x_bis, fa, fb, fx_pf, fx_bis;

    printf("\n========================================\n");
    printf(" COMPARACAO: POSICAO FALSA vs BISSECCAO\n");
    printf("========================================\n");
    printf("Intervalo: [%.6lf, %.6lf]\n", a, b);
    printf("Precisao: %.0e\n\n", precisao);

    // Posição Falsa
    double a_pf = a, b_pf = b;
    x_pf = a;

    while (iter_pf < MAX_ITER) {
        fa = funcao(a_pf);
        fb = funcao(b_pf);
        x_pf = (a_pf * fb - b_pf * fa) / (fb - fa);
        fx_pf = funcao(x_pf);

        if (fabs(fx_pf) < precisao)
            break;

        if (fa * fx_pf < 0) {
            b_pf = x_pf;
        } else {
            a_pf = x_pf;
        }
        iter_pf++;
    }
    raiz_pf = x_pf;

    // Bissecção
    double a_bis = a, b_bis = b;
    x_bis = a;

    while (iter_bis < MAX_ITER) {
        x_bis = (a_bis + b_bis) / 2.0;
        fa = funcao(a_bis);
        fx_bis = funcao(x_bis);

        if (fabs(fx_bis) < precisao)
            break;

        if (fa * fx_bis < 0) {
            b_bis = x_bis;
        } else {
            a_bis = x_bis;
        }
        iter_bis++;
    }
    raiz_bis = x_bis;

    // Exibir resultados
    printf("%-20s %-20s %-20s\n", "Metodo", "Raiz", "Iteracoes");
    printf("------------------------------------------------------------\n");
    printf("%-20s %-20.10lf %-20d\n", "Posicao Falsa", raiz_pf, iter_pf);
    printf("%-20s %-20.10lf %-20d\n", "Bisseccao", raiz_bis, iter_bis);
    printf("------------------------------------------------------------\n");

    if (iter_pf < iter_bis)
    {
        printf("✓ Posicao Falsa foi %.1f%% mais rapida!\n",
               100.0 * (iter_bis - iter_pf) / iter_bis);
    }
    else if (iter_bis < iter_pf)
    {
        printf("✓ Bisseccao foi %.1f%% mais rapida!\n",
               100.0 * (iter_pf - iter_bis) / iter_pf);
    }
    else
    {
        printf("✓ Ambos os metodos convergiram no mesmo numero de iteracoes.\n");
    }
    printf("========================================\n");
}

// ========================================
// Menu interativo
// ========================================
void menu() {
    int opcao, mostrar_tabela, max_iter;
    double a, b, precisao, x_min, x_max, passo;
    double raiz;

    exibir_cabecalho();

    do {
        printf("\n========================================\n");
        printf("            MENU PRINCIPAL\n");
        printf("========================================\n");
        printf("1. Calcular raiz (Posicao Falsa)\n");
        printf("2. Localizar intervalos com raizes\n");
        printf("3. Comparar com Bisseccao\n");
        printf("4. Calcular raiz com parametros padrao\n");
        printf("0. Sair\n");
        printf("========================================\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
        case 1:
            printf("\n--- Calculo de Raiz (Posicao Falsa) ---\n");
            printf("Digite o intervalo [a, b]:\n");
            printf("a = ");
            scanf("%lf", &a);
            printf("b = ");
            scanf("%lf", &b);

            printf("Digite a precisao desejada (ex: 0.000001): ");
            scanf("%lf", &precisao);

            printf("Digite o numero maximo de iteracoes (ex: 100): ");
            scanf("%d", &max_iter);

            printf("Mostrar tabela de iteracoes? (1-Sim, 0-Não): ");
            scanf("%d", &mostrar_tabela);

            raiz = posicao_falsa(a, b, precisao, max_iter, mostrar_tabela);

            if (!isnan(raiz)) {
                printf("\n========================================\n");
                printf("               RESULTADO\n");
                printf("========================================\n");
                printf("Raiz encontrada: x = %.12lf\n", raiz);
                printf("f(x) = %.12lf\n", funcao(raiz));
                printf("Erro: |f(x)| = %.2e\n", fabs(funcao(raiz)));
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
            printf("\n--- Comparacao de Metodos ---\n");
            printf("Digite o intervalo [a, b]:\n");
            printf("a = ");
            scanf("%lf", &a);
            printf("b = ");
            scanf("%lf", &b);
            printf("Digite a precisao desejada: ");
            scanf("%lf", &precisao);

            comparar_metodos(a, b, precisao);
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

            raiz = posicao_falsa(a, b, PRECISAO_PADRAO, MAX_ITER, 0);

            if (!isnan(raiz)) {
                printf("\n========================================\n");
                printf("Raiz encontrada: x = %.12lf\n", raiz);
                printf("     f(x) = %.12lf\n", funcao(raiz));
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
