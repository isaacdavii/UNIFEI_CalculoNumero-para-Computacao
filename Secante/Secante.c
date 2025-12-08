/*

CMAC05/CIC250 - Cálculo Numérico para Computação — UNIFEI

Método da Secante

Recursos principais:
  - Encontra raízes de equações não-lineares sem usar derivadas
  - Múltiplas funções de exemplo com análise de convergência
  - Comparação com Newton-Raphson e Bissecção
  - Localização automática de intervalos com mudança de sinal
  - Estimativa do número de iterações
  - Tabela detalhada de iterações
  - Validação de entrada robusta

Compilação e execução (Linux):
    gcc -std=c99 -O2 -Wall -Wextra Secante.c -lm -o secante
    ./secante

*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <float.h>

#define MAX_ITER 1000 // Limite máximo de iterações
#define EPSILON 1e-14 // Tolerância para evitar divisão por zero

#ifndef M_E
#define M_E 2.71828182845904523536 // Constante de Euler
#endif

#ifndef M_PI
#define M_PI 3.14159265358979323846 // Constante Pi
#endif

// ========================= Funções de exemplo ==============================
// 1) f(x) = sin(x) + cos(1+x²) - 1
// 2) f(x) = x³ - 9x + 3
// 3) f(x) = e^x - 3x
// 4) f(x) = x - cos(x)
// 5) f(x) = x² - 2  (raiz = √2)
// 6) f(x) = ln(x) - 1  (raiz = e)

static inline double f_exemplo(int id, double x) {
    switch (id) {
    case 1:
        return sin(x) + cos(1.0 + x * x) - 1.0;
    case 2:
        return x * x * x - 9.0 * x + 3.0;
    case 3:
        return exp(x) - 3.0 * x;
    case 4:
        return x - cos(x);
    case 5:
        return x * x - 2.0;
    case 6:
        return (x > 0) ? log(x) - 1.0 : NAN;
    default:
        return NAN;
    }
}

// Derivadas para Newton-Raphson (comparação)
static inline double df_exemplo(int id, double x) {
    switch (id) {
    case 1:
        return cos(x) - 2.0 * x * sin(1.0 + x * x);
    case 2:
        return 3.0 * x * x - 9.0;
    case 3:
        return exp(x) - 3.0;
    case 4:
        return 1.0 + sin(x);
    case 5:
        return 2.0 * x;
    case 6:
        return (x > 0) ? 1.0 / x : NAN;
    default:
        return NAN;
    }
}

// ===================== Utilidades de leitura e impressão ===================

static void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static int ler_inteiro(const char *prompt, int minVal) {
    int v;
    for (;;) {
        printf("%s", prompt);
        if (scanf("%d", &v) == 1 && v >= minVal) {
            limpar_buffer();
            return v;
        }
        printf("Entrada invalida. Tente novamente.\n");
        limpar_buffer();
    }
}

static double ler_double(const char *prompt) {
    double v;
    for (;;) {
        printf("%s", prompt);
        if (scanf("%lf", &v) == 1 && !isnan(v) && !isinf(v)) {
            limpar_buffer();
            return v;
        }
        printf("Entrada invalida. Tente novamente.\n");
        limpar_buffer();
    }
}

static int escolher_funcao(void) {
    printf("\n=== Escolha a funcao ===\n");
    printf(" 1) f(x) = sin(x) + cos(1+x²) - 1\n");
    printf(" 2) f(x) = x³ - 9x + 3\n");
    printf(" 3) f(x) = e^x - 3x\n");
    printf(" 4) f(x) = x - cos(x)\n");
    printf(" 5) f(x) = x² - 2  (raiz = √2 ≈ 1.414...)\n");
    printf(" 6) f(x) = ln(x) - 1  (raiz = e ≈ 2.718...)\n");
    int id = ler_inteiro("Sua opcao: ", 1);
    if (id < 1 || id > 6) {
        printf("Opcao invalida. Usando funcao 1 por padrao.\n");
        id = 1;
    }
    return id;
}

// ============================ Método da Secante =============================

typedef struct {
    double raiz;
    int iteracoes;
    bool convergiu;
    double erro_final;
} ResultadoSecante;

static ResultadoSecante secante(int fId, double x0, double x1, double tol, int maxIter, bool verbose) {
    ResultadoSecante res = {0.0, 0, false, DBL_MAX};

    if (verbose) {
        printf("\n╔═══════════════════════════════════════════════════════════════════╗\n");
        printf("║  Iter  │      x(k)      │     f(x(k))    │   |x(k)-x(k-1)|        ║\n");
        printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    }

    double fx0 = f_exemplo(fId, x0);
    double fx1 = f_exemplo(fId, x1);

    if (verbose) {
        printf("║   0    │ %14.10f │ %14.6e │        ---        ║\n", x0, fx0);
        printf("║   1    │ %14.10f │ %14.6e │ %14.6e    ║\n", x1, fx1, fabs(x1 - x0));
    }

    for (int k = 2; k <= maxIter; k++) {
        double denominador = fx1 - fx0;
        // Verifica denominador
        if (fabs(denominador) < EPSILON) {
            if (verbose)
                printf("╚═══════════════════════════════════════════════════════════════════╝\n");
            printf("\n[Aviso] Denominador muito pequeno (f(x1) ≈ f(x0)). Metodo pode nao convergir.\n");
            res.iteracoes = k - 1;
            res.raiz = x1;
            return res;
        }

        // Fórmula da secante: x_novo = x1 - f(x1) * (x1 - x0) / (f(x1) - f(x0))
        double x_novo = x1 - fx1 * (x1 - x0) / denominador;
        double fx_novo = f_exemplo(fId, x_novo);

        double erro_abs = fabs(x_novo - x1);
        double erro_rel = (fabs(x_novo) > EPSILON) ? erro_abs / fabs(x_novo) : erro_abs;

        if (verbose)
            printf("║  %3d   │ %14.10f │ %14.6e │ %14.6e    ║\n", k, x_novo, fx_novo, erro_abs);

        // Critérios de parada
        bool criterio1 = fabs(fx_novo) < tol; // |f(x)| < tol
        bool criterio2 = erro_abs < tol;      // |x_novo - x1| < tol
        bool criterio3 = erro_rel < tol;      // erro relativo < tol

        if (criterio1 || criterio2 || criterio3) {
            if (verbose) {
                printf("╚═══════════════════════════════════════════════════════════════════╝\n");
                printf("\n✓ Convergencia atingida!\n");
                if (criterio1)
                    printf("  • |f(x)| = %.6e < %.6e\n", fabs(fx_novo), tol);
                if (criterio2)
                    printf("  • |x(k)-x(k-1)| = %.6e < %.6e\n", erro_abs, tol);
                if (criterio3)
                    printf("  • Erro relativo = %.6e < %.6e\n", erro_rel, tol);
            }

            res.raiz = x_novo;
            res.iteracoes = k;
            res.convergiu = true;
            res.erro_final = fabs(fx_novo);
            return res;
        }

        // Atualiza para próxima iteração
        x0 = x1;
        fx0 = fx1;
        x1 = x_novo;
        fx1 = fx_novo;
    }

    if (verbose) {
        printf("╚═══════════════════════════════════════════════════════════════════╝\n");
        printf("\n⚠ Numero maximo de iteracoes atingido (%d).\n", maxIter);
    }

    res.raiz = x1;
    res.iteracoes = maxIter;
    res.convergiu = false;
    res.erro_final = fabs(fx1);
    return res;
}

// ======================== Newton-Raphson (comparação) =======================

static ResultadoSecante newton_raphson(int fId, double x0, double tol, int maxIter) {
    ResultadoSecante res = {0.0, 0, false, DBL_MAX};
    double x = x0;

    for (int k = 1; k <= maxIter; k++) {
        double fx = f_exemplo(fId, x);
        double dfx = df_exemplo(fId, x);

        if (fabs(dfx) < EPSILON) {
            printf("[Newton-Raphson] Derivada nula em x=%.6f\n", x);
            res.iteracoes = k;
            res.raiz = x;
            return res;
        }

        double x_novo = x - fx / dfx;
        double erro = fabs(x_novo - x);

        if (fabs(f_exemplo(fId, x_novo)) < tol || erro < tol) {
            res.raiz = x_novo;
            res.iteracoes = k;
            res.convergiu = true;
            res.erro_final = fabs(f_exemplo(fId, x_novo));
            return res;
        }

        x = x_novo;
    }

    res.raiz = x;
    res.iteracoes = maxIter;
    res.convergiu = false;
    res.erro_final = fabs(f_exemplo(fId, x));
    return res;
}

// ========================== Bissecção (comparação) ==========================

static ResultadoSecante bisseccao(int fId, double a, double b, double tol, int maxIter) {
    ResultadoSecante res = {0.0, 0, false, DBL_MAX};
    double fa = f_exemplo(fId, a);
    double fb = f_exemplo(fId, b);

    if (fa * fb > 0) {
        printf("[Bisseccao] Nao ha mudança de sinal em [%.6f, %.6f]\n", a, b);
        return res;
    }

    for (int k = 1; k <= maxIter; k++) {
        double c = (a + b) / 2.0;
        double fc = f_exemplo(fId, c);

        if (fabs(fc) < tol || fabs(b - a) < tol) {
            res.raiz = c;
            res.iteracoes = k;
            res.convergiu = true;
            res.erro_final = fabs(fc);
            return res;
        }

        if (fa * fc < 0) {
            b = c;
            fb = fc;
        } else {
            a = c;
            fa = fc;
        }
    }

    res.raiz = (a + b) / 2.0;
    res.iteracoes = maxIter;
    res.convergiu = false;
    res.erro_final = fabs(f_exemplo(fId, res.raiz));
    return res;
}

// ====================== Localização de intervalos ===========================

static void localizar_raizes(int fId, double x_min, double x_max, int n_pontos) {
    double h = (x_max - x_min) / n_pontos;
    int count = 0;

    printf("\n=== Intervalos com mudanca de sinal ===\n");
    printf("Procurando em [%.4f, %.4f] com %d pontos...\n\n", x_min, x_max, n_pontos);

    double x_ant = x_min;
    double f_ant = f_exemplo(fId, x_ant);

    for (int i = 1; i <= n_pontos; i++) {
        double x_atual = x_min + i * h;
        double f_atual = f_exemplo(fId, x_atual);

        if (!isnan(f_ant) && !isnan(f_atual) && f_ant * f_atual < 0) {
            count++;
            printf("  [%d] Intervalo: [%.8f, %.8f]\n", count, x_ant, x_atual);
            printf("      f(%.6f) = %+.6e\n", x_ant, f_ant);
            printf("      f(%.6f) = %+.6e\n\n", x_atual, f_atual);
        }

        x_ant = x_atual;
        f_ant = f_atual;
    }

    if (count == 0) {
        printf("  Nenhuma mudanca de sinal encontrada.\n");
        printf("  Dica: Tente aumentar o intervalo ou o numero de pontos.\n");
    } else {
        printf("Total: %d intervalo(s) encontrado(s).\n", count);
    }
}

// =============================== Menus ======================================

static void menu_encontrar_raiz(void) {
    int fId = escolher_funcao();

    printf("\n=== Aproximacoes iniciais ===\n");
    printf("O metodo da secante precisa de dois valores iniciais x0 e x1.\n");
    printf("Dica: Use valores proximos da raiz (veja opcao 3 para localizar).\n\n");

    double x0 = ler_double("Entre com x0: ");
    double x1 = ler_double("Entre com x1: ");

    if (fabs(x1 - x0) < EPSILON) {
        printf("\n[Erro] x0 e x1 sao muito proximos! Escolha valores diferentes.\n");
        return;
    }

    double tol = ler_double("Tolerancia (ex: 1e-6): ");
    int maxIter = ler_inteiro("Numero maximo de iteracoes (ex: 50): ", 1);

    printf("\n=== Executando Metodo da Secante ===\n");
    printf("Funcao ID: %d\n", fId);
    printf("x0 = %.10f,  f(x0) = %.6e\n", x0, f_exemplo(fId, x0));
    printf("x1 = %.10f,  f(x1) = %.6e\n", x1, f_exemplo(fId, x1));
    printf("Tolerancia: %.2e\n", tol);
    printf("Max. iteracoes: %d\n", maxIter);

    ResultadoSecante resultado = secante(fId, x0, x1, tol, maxIter, true);

    printf("\n╔═══════════════════════════════════════╗\n");
    printf("║         RESULTADO FINAL               ║\n");
    printf("╠═══════════════════════════════════════╣\n");
    printf("║ Raiz encontrada: %16.12f ║\n", resultado.raiz);
    printf("║ f(raiz):         %16.6e ║\n", resultado.erro_final);
    printf("║ Iteracoes:       %16d ║\n", resultado.iteracoes);
    printf("║ Convergiu:       %16s ║\n", resultado.convergiu ? "Sim" : "Nao");
    printf("╚═══════════════════════════════════════╝\n");

    // Verificação adicional para funções com raiz conhecida
    if (fId == 5) {
        double raiz_exata = sqrt(2.0);
        double erro_real = fabs(resultado.raiz - raiz_exata);
        printf("\nVerificacao: Raiz exata = √2 = %.12f\n", raiz_exata);
        printf("Erro absoluto = %.6e\n", erro_real);
    } else if (fId == 6) {
        double raiz_exata = M_E;
        double erro_real = fabs(resultado.raiz - raiz_exata);
        printf("\nVerificacao: Raiz exata = e = %.12f\n", raiz_exata);
        printf("Erro absoluto = %.6e\n", erro_real);
    }
}

static void menu_comparar_metodos(void) {
    int fId = escolher_funcao();

    printf("\n=== Configuracao da comparacao ===\n");
    double x0 = ler_double("Entre com aproximacao inicial x0: ");
    double x1 = ler_double("Entre com aproximacao inicial x1 (para Secante): ");
    double tol = ler_double("Tolerancia (ex: 1e-8): ");
    int maxIter = ler_inteiro("Maximo de iteracoes: ", 1);

    printf("\n╔═══════════════════════════════════════════════════════════════════╗\n");
    printf("║               COMPARAÇÃO DE METODOS DE BUSCA DE RAIZES            ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");

    // Secante
    printf("║ Executando METODO DA SECANTE...                                   ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    ResultadoSecante res_sec = secante(fId, x0, x1, tol, maxIter, false);

    // Newton-Raphson
    printf("║ Executando NEWTON-RAPHSON...                                      ║\n");
    printf("╠═══════════════════════════════════════════════════════════════════╣\n");
    ResultadoSecante res_nr = newton_raphson(fId, x0, tol, maxIter);

    // Bissecção (se houver mudança de sinal)
    double fa = f_exemplo(fId, x0);
    double fb = f_exemplo(fId, x1);
    ResultadoSecante res_bis;
    bool tem_bisseccao = (fa * fb < 0);

    if (tem_bisseccao) {
        printf("║ Executando BISSECCAO...                                           ║\n");
        printf("╠═══════════════════════════════════════════════════════════════════╣\n");
        res_bis = bisseccao(fId, x0, x1, tol, maxIter);
    }

    printf("╚═══════════════════════════════════════════════════════════════════╝\n");

    // Tabela comparativa
    printf("\n╔═════════════════╦═══════════════════╦═══════════╦═════════════╦════════════╗\n");
    printf("║     Metodo      ║       Raiz        ║ |f(raiz)| ║  Iterações  ║ Convergiu? ║\n");
    printf("╠═════════════════╬═══════════════════╬═══════════╬═════════════╬════════════╣\n");
    printf("║ Secante         ║ %17.12f ║ %.3e ║     %3d     ║     %s     ║\n",
           res_sec.raiz, res_sec.erro_final, res_sec.iteracoes, res_sec.convergiu ? "Sim" : "Não");
    printf("║ Newton-Raphson  ║ %17.12f ║ %.3e ║     %3d     ║     %s     ║\n",
           res_nr.raiz, res_nr.erro_final, res_nr.iteracoes, res_nr.convergiu ? "Sim" : "Não");

    if (tem_bisseccao)
        printf("║ Bisseccao       ║ %17.12f ║ %.3e ║     %3d     ║     %s     ║\n",
               res_bis.raiz, res_bis.erro_final, res_bis.iteracoes, res_bis.convergiu ? "Sim" : "Não");

    printf("╚═════════════════╩═══════════════════╩═══════════╩═════════════╩════════════╝\n");

    // Análise
    printf("\n=== Análise ===\n");
    if (res_sec.convergiu && res_nr.convergiu) {
        if (res_nr.iteracoes < res_sec.iteracoes) {
            printf("• Newton-Raphson foi mais rapido (%d vs %d iteracoes)\n",
                   res_nr.iteracoes, res_sec.iteracoes);
            printf("  Razao: Convergencia quadratica vs. superlinear (~1.618)\n");
        } else if (res_sec.iteracoes < res_nr.iteracoes) {
            printf("• Secante foi mais rapida (%d vs %d iteracoes)\n",
                   res_sec.iteracoes, res_nr.iteracoes);
            printf("  Vantagem: Não requer cálculo de derivada!\n");
        } else {
            printf("• Ambos convergiram no mesmo numero de iteracoes\n");
        }
    }

    if (tem_bisseccao && res_bis.convergiu) {
        printf("• Bisseccao: Convergencia linear, mas sempre garante convergencia\n");
        printf("  com mudanca de sinal (mais lenta: %d iteracoes)\n", res_bis.iteracoes);
    }
}

static void menu_localizar_intervalos(void) {
    int fId = escolher_funcao();

    printf("\n=== Localizacao de intervalos com mudanca de sinal ===\n");
    printf("Este metodo varre um intervalo buscando mudancas de sinal de f(x).\n\n");

    double x_min = ler_double("Limite inferior do intervalo: ");
    double x_max = ler_double("Limite superior do intervalo: ");

    if (x_min >= x_max) {
        printf("\n[Erro] O limite inferior deve ser menor que o superior.\n");
        return;
    }

    int n_pontos = ler_inteiro("Numero de pontos a verificar (ex: 100): ", 10);

    localizar_raizes(fId, x_min, x_max, n_pontos);
}

static void menu_estimar_iteracoes(void) {
    printf("\n=== Estimativa de iteracoes do Metodo da Secante ===\n\n");
    printf("Para o metodo da secante, a ordem de convergencia e φ ≈ 1.618 (proporcao aurea).\n");
    printf("A relacao aproximada e: |e(k+1)| ≈ C·|e(k)|^φ\n\n");

    printf("Estimativa grosseira baseada em erro exponencial:\n");
    printf("Se |x1 - x0| = E0 e queremos erro < ε:\n");
    printf("Iteracoes ≈ log(ε/E0) / log(taxa), onde taxa ∈ [0.5, 0.8]\n\n");

    double E0 = ler_double("Erro inicial estimado |x1 - x0|: ");
    double eps = ler_double("Tolerancia desejada ε: ");

    if (E0 <= eps) {
        printf("\nJa esta dentro da tolerancia!\n");
        return;
    }

    // Estimativas com diferentes taxas
    double taxa_otimista = 0.7;     // Convergência rápida
    double taxa_conservadora = 0.5; // Convergência mais lenta

    int iter_otimista = (int)ceil(log(eps / E0) / log(taxa_otimista));
    int iter_conservadora = (int)ceil(log(eps / E0) / log(taxa_conservadora));

    printf("\n=== Estimativa de iteracoes ===\n");
    printf("Cenario otimista (boa aproximacao): ~%d iteracoes\n", iter_otimista);
    printf("Cenario conservador (aproximacao razoavel): ~%d iteracoes\n", iter_conservadora);
    printf("\nObservacao: Na pratica, pode variar dependendo da funcao e das aproximacoes iniciais.\n");
}

static void menu_atalho(void) {
    printf("\n=== Atalho rapido ===\n");
    printf("Formato: id x0 x1 tol\n");
    printf("Exemplo: 5 1.0 2.0 1e-8\n\n");

    int fId;
    double x0, x1, tol;

    if (scanf("%d %lf %lf %lf", &fId, &x0, &x1, &tol) != 4) {
        limpar_buffer();
        printf("Entrada invalida.\n");
        return;
    }
    limpar_buffer();

    if (fId < 1 || fId > 6) {
        printf("ID de funcao invalido (use 1-6).\n");
        return;
    }

    ResultadoSecante res = secante(fId, x0, x1, tol, 100, false);

    printf("\n=== Resultado ===\n");
    printf("Raiz: %.12f\n", res.raiz);
    printf("f(raiz): %.6e\n", res.erro_final);
    printf("Iteracoes: %d\n", res.iteracoes);
    printf("Convergiu: %s\n", res.convergiu ? "Sim" : "Nao");
}

static void imprimir_menu(void) {
    printf("\n╔═══════════════════════════════════════════════════════════════╗\n");
    printf("║           METODO DA SECANTE — Menu Principal                  ║\n");
    printf("╠═══════════════════════════════════════════════════════════════╣\n");
    printf("║  1) Encontrar raiz (Metodo da Secante detalhado)              ║\n");
    printf("║  2) Comparar metodos (Secante × Newton × Bisseccao)           ║\n");
    printf("║  3) Localizar intervalos com mudanca de sinal                 ║\n");
    printf("║  4) Estimar numero de iterações                               ║\n");
    printf("║  5) Atalho rapido (id x0 x1 tol)                              ║\n");
    printf("║  0) Sair                                                      ║\n");
    printf("╚═══════════════════════════════════════════════════════════════╝\n");
}

// ================================ Main ======================================

int main(void) {
    printf("╔═══════════════════════════════════════════════════════════════╗\n");
    printf("║                       Metodo da Secante                       ║\n");
    printf("║    Busca de raizes de equacoes nao-lineares sem derivadas     ║\n");
    printf("╚═══════════════════════════════════════════════════════════════╝\n");

    for (;;) {
        imprimir_menu();
        int op = ler_inteiro("\nOpcao: ", 0);

        switch (op) {
        case 1:
            menu_encontrar_raiz();
            break;
        case 2:
            menu_comparar_metodos();
            break;
        case 3:
            menu_localizar_intervalos();
            break;
        case 4:
            menu_estimar_iteracoes();
            break;
        case 5:
            menu_atalho();
            break;
        case 0:
            printf("\nEncerrando. Ate logo!\n");
            return 0;
        default:
            printf("\nOpcao invalida. Tente novamente.\n");
            break;
        }
    }

    return 0;
}
