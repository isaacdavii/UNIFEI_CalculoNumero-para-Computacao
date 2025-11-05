/*

Cálculo Numérico para Computação – CMAC05

Método dos Trapézios (composto) — Programa completo e didático

Recursos principais:
  - Integração numérica pelo método dos trapézios em malha uniforme
  - Estimativa rigorosa do erro por limite superior com M2 = max |f''(x)|
  - Cálculo automático de n para atingir uma tolerância desejada
  - Comparação com Simpson 1/3 e Simpson 3/8
  - Integração em malha irregular (pontos (x, y) fornecidos)
  - Funções de exemplo com f(x), f''(x) e F(x) (quando disponível)
  - Função personalizada com parser de expressões (sin, cos, exp, log, ^, etc.)
  - Leitura de pontos (x, y) de arquivo .txt

Compilação e execução (Linux):
    gcc -std=c99 -O2 -Wall -Wextra Trapezio.c -lm -o trapezio (com otimizações)
        or
    gcc -std=c99 -Wall Trapezio.c -lm -o trapezio (sem otimizações)
    ./trapezio

*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b)) // Define MAX macro
#define MIN(a, b) ((a) < (b) ? (a) : (b)) // Define MIN macro
#define MAX_EXPR_LEN 512

#ifndef M_PI
#define M_PI 3.14159265358979323846 // Constante Pi
#endif

#ifndef M_E
#define M_E 2.71828182845904523536 // Constante de Euler
#endif

// ========================= Funções de exemplo ==============================
// IDs das funções disponíveis para testes didáticos.
// 1) f(x) = x*e^x + 1
// 2) f(x) = x^2
// 3) f(x) = sin(x)
// 4) f(x) = e^{-x^2}
// 5) f(x) = 1/(1+x^2)
// 6) f(x) = ln(1+x)  (domínio x > -1)

// =================== Parser de expressões matemáticas ======================
// Parser simples para avaliar expressões como "sin(x) + x^2 - 3*x"

typedef struct {
    const char *expr;
    int pos;
    double x_val;
    char error[256];
} Parser;

static void skip_whitespace(Parser *p) {
    while (p -> expr[p -> pos] == ' ' || p -> expr[p -> pos] == '\t')
        p -> pos++;
}

static double parse_expr(Parser *p);
static double parse_term(Parser *p);
static double parse_factor(Parser *p);
static double parse_power(Parser *p);
static double parse_unary(Parser *p);

// Números (inteiros e decimais)
static double parse_number(Parser *p) {
    skip_whitespace(p);
    const char *start = &p -> expr[p -> pos];
    char *end;
    double val = strtod(start, &end);
    if (end == start) {
        snprintf(p->error, sizeof(p->error), "Numero esperado na posicao %d", p -> pos);
        return NAN;
    }
    p -> pos += (int)(end - start);
    return val;
}

// Função matemática: nome(arg)
static double parse_function(Parser *p, const char *name, double (*func)(double)) {
    p -> pos += strlen(name);
    skip_whitespace(p);
    if (p -> expr[p -> pos] != '(') {
        snprintf(p -> error, sizeof(p -> error), "'(' esperado apos %s", name);
        return NAN;
    }
    p -> pos++;
    double arg = parse_expr(p);
    if (isnan(arg))
        return NAN;
    skip_whitespace(p);
    if (p -> expr[p -> pos] != ')') {
        snprintf(p -> error, sizeof(p -> error), "')' esperado apos argumento de %s", name);
        return NAN;
    }
    p -> pos++;
    return func(arg);
}

// Unários: números, variáveis, constantes, funções, parênteses
static double parse_unary(Parser *p) {
    skip_whitespace(p);

    // Variável x
    if (p -> expr[p -> pos] == 'x') {
        p -> pos++;
        return p -> x_val;
    }

    // Constantes
    if (strncmp(&p -> expr[p -> pos], "pi", 2) == 0 || strncmp(&p -> expr[p -> pos], "PI", 2) == 0) {
        p -> pos += 2;
        return M_PI;
    }
    if (p -> expr[p -> pos] == 'e' && !isalpha(p -> expr[p -> pos + 1])) {
        p -> pos++;
        return M_E;
    }

    // Funções matemáticas
    if (strncmp(&p -> expr[p -> pos], "sin", 3) == 0)
        return parse_function(p, "sin", sin);
    if (strncmp(&p -> expr[p -> pos], "cos", 3) == 0)
        return parse_function(p, "cos", cos);
    if (strncmp(&p -> expr[p -> pos], "tan", 3) == 0)
        return parse_function(p, "tan", tan);
    if (strncmp(&p -> expr[p -> pos], "exp", 3) == 0)
        return parse_function(p, "exp", exp);
    if (strncmp(&p -> expr[p -> pos], "log", 3) == 0)
        return parse_function(p, "log", log);
    if (strncmp(&p -> expr[p -> pos], "ln", 2) == 0)
        return parse_function(p, "ln", log);
    if (strncmp(&p -> expr[p -> pos], "sqrt", 4) == 0)
        return parse_function(p, "sqrt", sqrt);
    if (strncmp(&p -> expr[p -> pos], "abs", 3) == 0)
        return parse_function(p, "abs", fabs);

    // Parênteses
    if (p -> expr[p -> pos] == '(') {
        p -> pos++;
        double val = parse_expr(p);
        if (isnan(val))
            return NAN;
        skip_whitespace(p);
        if (p -> expr[p -> pos] != ')') {
            snprintf(p -> error, sizeof(p -> error), "')' esperado na posicao %d", p -> pos);
            return NAN;
        }
        p -> pos++;
        return val;
    }

    // Números
    return parse_number(p);
}

// Potências: fator ^ fator
static double parse_power(Parser *p) {
    double left = parse_unary(p);
    if (isnan(left))
        return NAN;

    skip_whitespace(p);
    if (p -> expr[p -> pos] == '^') {
        p -> pos++;
        double right = parse_power(p); // Associatividade à direita
        if (isnan(right))
            return NAN;
        return pow(left, right);
    }
    return left;
}

// Fatores: unários ou potências
static double parse_factor(Parser *p) {
    skip_whitespace(p);

    // Unário + ou -
    if (p -> expr[p -> pos] == '+') {
        p -> pos++;
        return parse_factor(p);
    }
    if (p -> expr[p -> pos] == '-') {
        p -> pos++;
        double val = parse_factor(p);
        return isnan(val) ? NAN : -val;
    }

    return parse_power(p);
}

// Termos: fatores separados por * ou /
static double parse_term(Parser *p) {
    double left = parse_factor(p);
    if (isnan(left))
        return NAN;

    for (;;) {
        skip_whitespace(p);
        char op = p -> expr[p -> pos];
        if (op != '*' && op != '/')
            break;
        p -> pos++;
        double right = parse_factor(p);
        if (isnan(right))
            return NAN;
        if (op == '*')
            left *= right;
        else {
            if (right == 0.0) {
                snprintf(p -> error, sizeof(p -> error), "Divisao por zero");
                return NAN;
            }
            left /= right;
        }
    }
    return left;
}

// Expressão com + e -
static double parse_expr(Parser *p) {
    double left = parse_term(p);
    if (isnan(left))
        return NAN;

    for (;;) {
        skip_whitespace(p);
        char op = p -> expr[p -> pos];
        if (op != '+' && op != '-')
            break;
        p -> pos++;
        double right = parse_term(p);
        if (isnan(right))
            return NAN;
        if (op == '+')
            left += right;
        else
            left -= right;
    }
    return left;
}

// Avalia expressão com variável x
static double eval_expression(const char *expr, double x, char *error_out) {
    Parser p = {expr, 0, x, ""};
    double result = parse_expr(&p);
    skip_whitespace(&p);
    if (p.expr[p.pos] != '\0' && strlen(p.error) == 0) {
        snprintf(p.error, sizeof(p.error), "Caractere inesperado '%c' na posicao %d",
                 p.expr[p.pos], p.pos);
        result = NAN;
    }
    if (error_out && strlen(p.error) > 0) {
        strcpy(error_out, p.error);
    }
    return result;
}

// Função customizada global (será preenchida pelo usuário)
static char g_custom_expr[MAX_EXPR_LEN] = "";

static double f_custom(double x) {
    if (strlen(g_custom_expr) == 0)
        return NAN;
    char error[256] = "";
    double result = eval_expression(g_custom_expr, x, error);
    if (strlen(error) > 0)
    {
        printf("[Erro ao avaliar f(%.6f): %s]\n", x, error);
    }
    return result;
}

// ========================= Funções de exemplo originais ====================

// Funções f(x) de exemplo
static inline double f_example(int id, double x) {
    switch (id) {
    case 1:
        return x * exp(x) + 1.0;
    case 2:
        return x * x;
    case 3:
        return sin(x);
    case 4:
        return exp(-x * x);
    case 5:
        return 1.0 / (1.0 + x * x);
    case 6:
        return log(1.0 + x); // domínio x > -1
    default:
        return NAN;
    }
}

// Derivadas segundas f''(x) conhecidas
static inline double f2_example(int id, double x) {
    switch (id) {
    case 1:
        return exp(x) * (x + 2.0); // (x e^x + 1)''
    case 2:
        return 2.0; // (x^2)''
    case 3:
        return -sin(x); // (sin x)''
    case 4:
        return (4.0 * x * x - 2.0) * exp(-x * x); // (e^{-x^2})''
    case 5:
        return (6.0 * x * x - 2.0) / pow(1.0 + x * x, 3.0); // (1/(1+x^2))''
    case 6:
        return -1.0 / ((1.0 + x) * (1.0 + x)); // (ln(1+x))''
    default:
        return NAN;
    }
}

// Indica se f''(x) analítica está disponível
static inline bool has_analytic_f2(int id) {
    return id >= 1 && id <= 6; // todas acima têm f''(x) analítica implementada
}

// Antiderivadas F(x) conhecidas (opcional, para "erro real")
static inline double F_example(int id, double x) {
    switch (id) {
    case 1:
        return x + 0.5 * exp(x) * (2.0 * x - 1.0); // ∫(x e^x + 1) dx = x + e^x(x-1/2) + C
    case 2:
        return x * x * x / 3.0; // ∫x^2 dx
    case 3:
        return -cos(x); // ∫sin x dx
    case 4: /* Não elementar: usamos aproximação numérica de referência se necessário */
        return NAN;
    case 5:
        return atan(x); // ∫1/(1+x^2) dx
    case 6:
        return (1.0 + x) * log(1.0 + x) - x; // ∫ln(1+x) dx
    default:
        return NAN;
    }
}

// ===================== Utilidades de leitura e impressão ===================

// Limpa o buffer de entrada até o próximo '\n' ou EOF
static void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

// Lê um inteiro com valor mínimo
static int leia_inteiro(const char *prompt, int minVal) {
    int v;
    for (;;) {
        printf("%s", prompt);
        if (scanf("%d", &v) == 1 && v >= minVal) {
            clear_input_buffer();
            return v;
        }
        printf("Entrada invalida. Tente novamente.\n");
        clear_input_buffer();
    }
}

// Lê um número de ponto flutuante (double)
static double leia_double(const char *prompt) {
    double v;
    for (;;) {
        printf("%s", prompt);
        if (scanf("%lf", &v) == 1) {
            clear_input_buffer();
            return v;
        }
        printf("Entrada invalida. Tente novamente.\n");
        clear_input_buffer();
    }
}

// Menu de escolha da função
static int escolher_funcao(void){
    printf("\nEscolha a funcao f(x):\n");
    printf(" 1) f(x) = x*e^x + 1\n");
    printf(" 2) f(x) = x^2\n");
    printf(" 3) f(x) = sin(x)\n");
    printf(" 4) f(x) = e^{-x^2}\n");
    printf(" 5) f(x) = 1/(1+x^2)\n");
    printf(" 6) f(x) = ln(1+x)  (dominio x > -1)\n");
    int id = leia_inteiro("Sua opcao: ", 1);
    if (id < 1 || id > 6) {
        printf("Opcao invalida. Usando 1 por padrao.\n");
        id = 1;
    }
    return id;
}

// ============================ Núcleo numérico ==============================

// Trapézios composto (malha uniforme).
static double trapezios_uniforme(int fId, double a, double b, int n) {
    if (n <= 0 || a == b)
        return 0.0;
    double h = (b - a) / n;
    double soma = 0.0;
    for (int i = 1; i < n; ++i) {
        double xi = a + i * h;
        soma += f_example(fId, xi);
    }
    double res = (h / 2.0) * (f_example(fId, a) + 2.0 * soma + f_example(fId, b));
    return res;
}

// Simpson 1/3 (para comparação). Requer n par; ajusta se necessário.
static double simpson_13_uniforme(int fId, double a, double b, int n) {
    if (n < 2)
        n = 2;
    if (n % 2 != 0)
        n += 1; // tornar par
    double h = (b - a) / n;
    double soma1 = 0.0, soma2 = 0.0;
    for (int i = 1; i < n; ++i) {
        double xi = a + i * h;
        if (i % 2 == 0)
            soma2 += f_example(fId, xi);
        else
            soma1 += f_example(fId, xi);
    }
    double res = (h / 3.0) * (f_example(fId, a) + 4.0 * soma1 + 2.0 * soma2 + f_example(fId, b));
    return res;
}

// Simpson 3/8 (para comparação). Requer n múltiplo de 3; ajusta se necessário.
static double simpson_38_uniforme(int fId, double a, double b, int n) {
    if (n < 3)
        n = 3;
    int r = n % 3;
    if (r != 0)
        n += (3 - r);
    double h = (b - a) / n;
    double soma3 = 0.0, soma2 = 0.0; // soma3: i%3!=0, soma2: i%3==0
    for (int i = 1; i < n; ++i) {
        double xi = a + i * h;
        if (i % 3 == 0)
            soma2 += f_example(fId, xi);
        else
            soma3 += f_example(fId, xi);
    }
    double res = (3.0 * h / 8.0) * (f_example(fId, a) + 3.0 * soma3 + 2.0 * soma2 + f_example(fId, b));
    return res;
}

// Trapézios em malha irregular com pontos (x[i], y[i]). x deve ser crescente.
static double trapezios_irregular(const double *x, const double *y, int m) {
    if (m < 2)
        return 0.0;
    double soma = 0.0;
    for (int i = 0; i < m - 1; ++i) {
        double h = x[i + 1] - x[i];
        soma += 0.5 * h * (y[i] + y[i + 1]);
    }
    return soma;
}

// Trapézios usando função customizada
static double trapezios_uniforme_custom(double a, double b, int n) {
    if (n <= 0 || a == b)
        return 0.0;
    double h = (b - a) / n;
    double soma = 0.0;
    for (int i = 1; i < n; ++i) {
        double xi = a + i * h;
        soma += f_custom(xi);
    }
    double res = (h / 2.0) * (f_custom(a) + 2.0 * soma + f_custom(b));
    return res;
}

// Estimativa de M2 = max |f''(x)| na malha (varredura)
static double max_abs_f2_scan(int fId, double a, double b, int Nscan) {
    if (Nscan < 10)
        Nscan = 10;
    if (a > b) {
        double t = a;
        a = b;
        b = t;
    }
    double m = 0.0;
    for (int i = 0; i <= Nscan; ++i) {
        double x = a + (b - a) * ((double)i / (double)Nscan);
        double v = fabs(f2_example(fId, x));
        if (!isnan(v))
            m = MAX(m, v);
    }
    return m;
}

// Aproximação numérica de f''(x) via diferenças finitas centrais
static double second_derivative_numeric(int fId, double x) {
    double h = 1e-4 * MAX(1.0, fabs(x));
    double fph = f_example(fId, x + h);
    double fmh = f_example(fId, x - h);
    double fx = f_example(fId, x);
    return (fph - 2.0 * fx + fmh) / (h * h);
}

// Aproximação numérica de f''(x) para função customizada
static double second_derivative_numeric_custom(double x) {
    double h = 1e-4 * MAX(1.0, fabs(x));
    double fph = f_custom(x + h);
    double fmh = f_custom(x - h);
    double fx = f_custom(x);
    return (fph - 2.0 * fx + fmh) / (h * h);
}

// Estimativa de M2 = max |f''(x)| via aproximação numérica
static double max_abs_f2_numeric(int fId, double a, double b, int Nscan) {
    if (Nscan < 10)
        Nscan = 10;
    if (a > b) {
        double t = a;
        a = b;
        b = t;
    }
    double m = 0.0;
    for (int i = 0; i <= Nscan; ++i) {
        double x = a + (b - a) * ((double)i / (double)Nscan);
        double v = fabs(second_derivative_numeric(fId, x));
        if (!isnan(v) && isfinite(v))
            m = MAX(m, v);
    }
    return m;
}

// Estimativa de M2 = max |f''(x)| via aproximação numérica para função customizada
static double max_abs_f2_numeric_custom(double a, double b, int Nscan) {
    if (Nscan < 10)
        Nscan = 10;
    if (a > b) {
        double t = a;
        a = b;
        b = t;
    }
    double m = 0.0;
    for (int i = 0; i <= Nscan; ++i) {
        double x = a + (b - a) * ((double)i / (double)Nscan);
        double v = fabs(second_derivative_numeric_custom(x));
        if (!isnan(v) && isfinite(v))
            m = MAX(m, v);
    }
    return m;
}

// Limite superior do erro (Trapézios composto):
// |E_T| <= ((b-a) * h^2 / 12) * max_{x∈[a,b]} |f''(x)|
static double erro_limite_trapezios(double M2, double a, double b, int n) {
    if (n <= 0)
        return NAN;
    double h = (b - a) / n;
    return fabs(b - a) * (h * h) * M2 / 12.0;
}

// n mínimo para uma tolerância (usando limite superior do erro)
// E <= (b-a)^3 * M2 / (12 n^2)  =>  n >= sqrt((b-a)^3 * M2 / (12 E))
static int n_minimo_para_tol(double M2, double a, double b, double tol) {
    if (tol <= 0.0 || M2 <= 0.0 || a == b)
        return 1;
    double L = fabs(b - a);
    double n_est = sqrt((L * L * L) * M2 / (12.0 * tol));
    int n = (int)ceil(n_est);
    if (n < 1)
        n = 1;
    return n;
}

// Integração "exata" (quando F conhecida)
static bool integral_exata_disponivel(int fId) {
    // Temos F(x) para 1,2,3,5,6. Para 4 (gaussiana) não.
    return (fId == 1 || fId == 2 || fId == 3 || fId == 5 || fId == 6);
}

static double integral_exata(int fId, double a, double b) {
    double Fa = F_example(fId, a);
    double Fb = F_example(fId, b);
    if (isnan(Fa) || isnan(Fb))
        return NAN;
    return Fb - Fa;
}

// Referência numérica de alta precisão (fallback) usando Simpson 1/3 com n grande
static double referencia_numerica(int fId, double a, double b) {
    int n = 60000; // grande o bastante para boa precisão na maioria dos casos
    return simpson_13_uniforme(fId, a, b, n);
}

// =============================== Menus =====================================
static void menu_integrar_uniforme(void) {
    int fId = escolher_funcao();
    double a = leia_double("Entre com a: ");
    double b = leia_double("Entre com b: ");
    if (a == b) {
        printf("[Aviso] a == b. Integral = 0.\n");
        return;
    }
    int n = leia_inteiro("Entre com n (subintervalos): ", 1);

    double It = trapezios_uniforme(fId, a, b, n);
    printf("\n=== Trapezios (uniforme) ===\n");
    printf("fId=%d, [a,b]=[%.8f, %.8f], n=%d\n", fId, a, b, n);
    printf("Integral (Trapezios) = %.12f\n", It);

    double Iex = NAN;
    if (integral_exata_disponivel(fId)) {
        Iex = integral_exata(fId, a, b);
        printf("Integral exata (quando disponivel) = %.12f\n", Iex);
        if (!isnan(Iex))
            printf("Erro real = %.12e\n", fabs(It - Iex));
    } else {
        double Iref = referencia_numerica(fId, a, b);
        printf("Referencia numerica (Simpson 1/3 denso) ≈ %.12f\n", Iref);
        printf("Erro vs ref. ≈ %.12e\n", fabs(It - Iref));
    }

    double M2;
    if (has_analytic_f2(fId)) {
        M2 = max_abs_f2_scan(fId, a, b, 1000);
    } else {
        M2 = max_abs_f2_numeric(fId, a, b, 2000);
    }
    double Ebound = erro_limite_trapezios(M2, a, b, n);
    printf("M2 = max|f''(x)| ≈ %.6e  => Limite superior do erro ≤ %.6e\n", M2, Ebound);
}

static void menu_estimativa_erro_e_n(void) {
    int fId = escolher_funcao();
    double a = leia_double("Entre com a: ");
    double b = leia_double("Entre com b: ");
    if (a == b) {
        printf("[Aviso] a == b. Nada a estimar.\n");
        return;
    }
    int n = leia_inteiro("Entre com n atual (para estimar erro): ", 1);
    double tol = leia_double("Entre com tolerancia de erro desejada (ex.: 1e-6): ");

    double M2 = has_analytic_f2(fId) ? max_abs_f2_scan(fId, a, b, 1000)
                                     : max_abs_f2_numeric(fId, a, b, 2000);
    double Ebound = erro_limite_trapezios(M2, a, b, n);
    int nmin = n_minimo_para_tol(M2, a, b, tol);

    printf("\n=== Estimativa de erro e n minimo ===\n");
    printf("M2 = max|f''(x)| ≈ %.6e\n", M2);
    printf("Erro (limite superior) com n=%d: ≤ %.6e\n", n, Ebound);
    printf("n minimo para tolerancia %.3e: %d\n", tol, nmin);
}

static void menu_comparar_metodos(void) {
    int fId = escolher_funcao();
    double a = leia_double("Entre com a: ");
    double b = leia_double("Entre com b: ");
    int n = leia_inteiro("Entre com n (base): ", 1);

    double Itrap = trapezios_uniforme(fId, a, b, n);
    double Is13 = simpson_13_uniforme(fId, a, b, n);
    double Is38 = simpson_38_uniforme(fId, a, b, n);

    double Iref, Iex = NAN;
    bool temExata = integral_exata_disponivel(fId);
    if (temExata) {
        Iex = integral_exata(fId, a, b);
        Iref = Iex;
    } else {
        Iref = referencia_numerica(fId, a, b);
    }

    printf("\n=== Comparação de metodos ===\n");
    printf("[a,b]=[%.8f, %.8f], n base=%d\n", a, b, n);
    printf("Trapezios:         %.12f | erro %s: %.3e\n", Itrap, temExata ? "real" : "vs ref", fabs(Itrap - Iref));
    printf("Simpson 1/3:       %.12f | erro %s: %.3e\n", Is13, temExata ? "real" : "vs ref", fabs(Is13 - Iref));
    printf("Simpson 3/8:       %.12f | erro %s: %.3e\n", Is38, temExata ? "real" : "vs ref", fabs(Is38 - Iref));
}

static void menu_malha_irregular(void) {
    int m = leia_inteiro("Numero de pontos m (>=2): ", 2);
    double *x = (double *)malloc(sizeof(double) * m);
    double *y = (double *)malloc(sizeof(double) * m);
    if (!x || !y) {
        printf("Falha de alocacao.\n");
        free(x);
        free(y);
        return;
    }
    printf("\nEntre os pares (x_i, y_i) em ordem crescente de x.\n");
    for (int i = 0; i < m; ++i) {
        printf("x[%d] = ", i);
        scanf("%lf", &x[i]);
        clear_input_buffer();
        printf("y[%d] = ", i);
        scanf("%lf", &y[i]);
        clear_input_buffer();
    }
    for (int i = 1; i < m; ++i) {
        if (x[i] <= x[i - 1]) {
            printf("\nErro: x deve ser estritamente crescente.\n");
            free(x);
            free(y);
            return;
        }
    }
    double I = trapezios_irregular(x, y, m);
    printf("\nIntegral (trapezios irregular) = %.12f\n", I);
    free(x);
    free(y);
}

static void menu_atalho_rapido(void) {
    printf("\nAtalho: id a b n\n");
    printf("Ex.: 3 0 3.1415926535 1000\n");
    int fId;
    double a, b;
    int n;
    if (scanf("%d %lf %lf %d", &fId, &a, &b, &n) != 4) {
        clear_input_buffer();
        printf("Entrada invalida.\n");
        return;
    }
    clear_input_buffer();
    double I = trapezios_uniforme(fId, a, b, n);
    printf("Trapezios: %.12f\n", I);
}

static void menu_funcao_personalizada(void) {
    printf("\n=== Função Personalizada ===\n");
    printf("Digite a expressão matemática em termos de x.\n");
    printf("Operadores: +, -, *, /, ^\n");
    printf("Funções: sin(x), cos(x), tan(x), exp(x), ln(x), log(x), sqrt(x), abs(x)\n");
    printf("Constantes: pi, e\n");
    printf("Exemplos:\n");
    printf("  x^3 - 2*x + 5\n");
    printf("  sin(x) + x^2\n");
    printf("  exp(-x^2) * cos(x)\n");
    printf("  1/(1 + x^2)\n");
    printf("\nf(x) = ");

    if (fgets(g_custom_expr, MAX_EXPR_LEN, stdin) == NULL) {
        printf("Erro ao ler expressao.\n");
        return;
    }

    // Remover newline
    size_t len = strlen(g_custom_expr);
    if (len > 0 && g_custom_expr[len - 1] == '\n') {
        g_custom_expr[len - 1] = '\0';
    }

    // Validar expressão com x=0
    char error[256] = "";
    double test = eval_expression(g_custom_expr, 0.0, error);
    if (strlen(error) > 0) {
        printf("Erro na expressao: %s\n", error);
        g_custom_expr[0] = '\0';
        return;
    }

    printf("Expressão aceita! f(0) = %.6f\n", test);

    double a = leia_double("Entre com a: ");
    double b = leia_double("Entre com b: ");
    if (a == b) {
        printf("[Aviso] a == b. Integral = 0.\n");
        return;
    }
    int n = leia_inteiro("Entre com n (subintervalos): ", 1);

    double It = trapezios_uniforme_custom(a, b, n);
    printf("\n=== Trapezios (funcao personalizada) ===\n");
    printf("f(x) = %s\n", g_custom_expr);
    printf("[a,b]=[%.8f, %.8f], n=%d\n", a, b, n);
    printf("Integral (Trapezios) = %.12f\n", It);

    // Estimativa de erro por diferenças finitas
    double M2 = max_abs_f2_numeric_custom(a, b, 2000);
    double Ebound = erro_limite_trapezios(M2, a, b, n);
    printf("M2 = max|f''(x)| (numerico) ≈ %.6e  => Limite superior do erro ≤ %.6e\n", M2, Ebound);
}

static void menu_ler_arquivo(void) {
    char filename[256];
    printf("\n=== Ler pontos de arquivo .txt ===\n");
    printf("O arquivo deve conter uma linha com n, seguido de n linhas com x y.\n");
    printf("Exemplo de arquivo:\n");
    printf("5\n");
    printf("0.0 1.0\n");
    printf("0.5 1.25\n");
    printf("1.0 2.0\n");
    printf("1.5 3.5\n");
    printf("2.0 5.0\n");
    printf("\nNome do arquivo: ");

    if (fgets(filename, sizeof(filename), stdin) == NULL) {
        printf("Erro ao ler nome do arquivo.\n");
        return;
    }

    // Remover newline
    size_t len = strlen(filename);
    if (len > 0 && filename[len - 1] == '\n') {
        filename[len - 1] = '\0';
    }

    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Erro: nao foi possivel abrir o arquivo '%s'.\n", filename);
        return;
    }

    int m;
    if (fscanf(fp, "%d", &m) != 1 || m < 2) {
        printf("Erro: primeira linha deve conter n >= 2.\n");
        fclose(fp);
        return;
    }

    double *x = (double *)malloc(sizeof(double) * m);
    double *y = (double *)malloc(sizeof(double) * m);
    if (!x || !y) {
        printf("Falha de alocacao.\n");
        free(x);
        free(y);
        fclose(fp);
        return;
    }

    printf("\nLendo %d pontos...\n", m);
    for (int i = 0; i < m; ++i){
        if (fscanf(fp, "%lf %lf", &x[i], &y[i]) != 2) {
            printf("Erro ao ler ponto %d.\n", i + 1);
            free(x);
            free(y);
            fclose(fp);
            return;
        }
        printf("  (%d) x=%.6f, y=%.6f\n", i + 1, x[i], y[i]);
    }
    fclose(fp);

    // Verificar ordem crescente
    for (int i = 1; i < m; ++i) {
        if (x[i] <= x[i - 1]) {
            printf("\nErro: x deve ser estritamente crescente (x[%d]=%.6f <= x[%d]=%.6f).\n",
                   i, x[i], i - 1, x[i - 1]);
            free(x);
            free(y);
            return;
        }
    }

    double I = trapezios_irregular(x, y, m);
    printf("\nIntegral (trapezios irregular) = %.12f\n", I);

    free(x);
    free(y);
}

static void imprimir_menu(void) {
    printf("\n==== Metodo dos Trapezios — Menu ==== \n");
    printf("\n1) Integrar f(x) em malha uniforme\n");
    printf("2) Estimar erro e n minimo para tolerancia\n");
    printf("3) Comparar Trapezios x Simpson (1/3 e 3/8)\n");
    printf("4) Integrar em malha irregular (pontos (x, y))\n");
    printf("5) Integracao rapida (id a b n)\n");
    printf("6) Funcao personalizada (digite sua expressao)\n");
    printf("7) Ler pontos de arquivo .txt\n");
    printf("0) Sair\n");
}

int main(void) {
    printf("Metodo dos Trapezios (composto)\n");
    for (;;) {
        imprimir_menu();
        int op = leia_inteiro("\nOpcao: ", 0);
        switch (op) {
        case 1:
            menu_integrar_uniforme();
            break;
        case 2:
            menu_estimativa_erro_e_n();
            break;
        case 3:
            menu_comparar_metodos();
            break;
        case 4:
            menu_malha_irregular();
            break;
        case 5:
            menu_atalho_rapido();
            break;
        case 6:
            menu_funcao_personalizada();
            break;
        case 7:
            menu_ler_arquivo();
            break;
        case 0:
            printf("Encerrando.\n");
            return 0;
        default:
            printf("Opcao invalida.\n");
            break;
        }
    }
}
