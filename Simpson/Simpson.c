/*

Cálculo Numérico para Computação – CMAC05

Método de Simpson 1/3 para Integração Numérica

Objetivo:
  - Calcular integrais definidas numericamente usando o método de Simpson 1/3
  - Aproximar a função por parábolas (polinômios de grau 2)
  - Estimar o erro de truncamento
  - Comparar com outros métodos de integração

Fundamento Teórico:
  O método de Simpson 1/3 aproxima a função por parábolas através de três
  pontos consecutivos. É mais preciso que o método dos trapézios, pois captura
  melhor a curvatura da função.

Fórmula:
  ∫[a,b] f(x)dx ≈ (h/3)[f(x₀) + 4f(x₁) + 2f(x₂) + 4f(x₃) + ... + 4f(xₙ₋₁) + f(xₙ)]

  onde h = (b-a)/n e n deve ser PAR

Erro:
  E = -(h⁴/180)(b-a) max|f⁽⁴⁾(ξ)|, ξ ∈ [a,b]

Compilação e execução (LINUX):
    gcc -Wall Simpson.c -o simpson -lm
    ./simpson

*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SUBINTERVALOS 1000 // Máximo de subintervalos
#define PI 3.14159265358979323846 // Constante Pi

// ========================================
// Função a ser integrada
// Modificar esta função conforme necessário
// ========================================
double funcao(double x) {
    // Exemplo: f(x) = x·e^x + 1
    return x * exp(x) + 1;

    // Outros exemplos:
    // return x*x;                          // f(x) = x²
    // return sin(x);                       // f(x) = sen(x)
    // return exp(-x*x);                    // f(x) = e^(-x²) (Gaussiana)
    // return 1.0/(1 + x*x);                // f(x) = 1/(1+x²)
    // return sqrt(1 - x*x);                // f(x) = √(1-x²) (semicírculo)
    // return x*x*x - 2*x + 1;              // f(x) = x³ - 2x + 1
}

// ========================================
// Derivada quarta da função (para erro)
// ========================================
double derivada_quarta(double x){
    // Derivada quarta de f(x) = x·e^x + 1
    return exp(x) * (x + 4);

    // Para outras funções:
    // return 0;                            // f(x) = x² → f⁽⁴⁾(x) = 0
    // return sin(x);                       // f(x) = sen(x) → f⁽⁴⁾(x) = sen(x)
    // return 0;                            // f(x) = x³ - 2x + 1 → f⁽⁴⁾(x) = 0
}

// ========================================
// Encontrar máximo da derivada quarta
// ========================================
double encontrar_max_derivada_quarta(double a, double b, int n) {
    double h = (b - a) / n;
    double x, max_valor = 0.0;

    for (int i = 0; i <= n; i++){
        x = a + i * h;
        double valor = fabs(derivada_quarta(x));
        if (valor > max_valor) {
            max_valor = valor;
        }
    }

    return max_valor;
}

// ========================================
// Função para exibir cabeçalho
// ========================================
void exibir_cabecalho() {
    printf("\n");
    printf("========================================\n");
    printf("          METODO DE SIMPSON 1/3\n");
    printf("          Integracao Numerica\n");
    printf("========================================\n\n");
}

// ========================================
// Integração por Simpson 1/3
// ========================================
double simpson_1_3(double a, double b, int n, int mostrar_tabela) {
    double h, x, soma = 0.0;

    // n deve ser par
    if (n % 2 != 0) {
        printf("ERRO: O numero de subintervalos deve ser PAR!\n");
        printf("Ajustando n de %d para %d...\n", n, n + 1);
        n = n + 1;
    }

    h = (b - a) / n;

    if (mostrar_tabela) {
        printf("\n");
        printf("Parametros da integracao:\n");
        printf("  Intervalo: [%.4lf, %.4lf]\n", a, b);
        printf("  Subintervalos: %d\n", n);
        printf("  Passo (h): %.6lf\n", h);
        printf("\n");
        printf("%-5s %-15s %-15s %-15s\n", "i", "x_i", "f(x_i)", "Coeficiente");
        printf("--------------------------------------------------------\n");
    }

    // Aplicar regra de Simpson
    for (int i = 0; i <= n; i++) {
        x = a + i * h;
        double fx = funcao(x);
        int coef;

        if (i == 0 || i == n) {
            coef = 1;
            soma += fx;
        } else if (i % 2 == 1) {
            coef = 4;
            soma += 4 * fx;
        } else {
            coef = 2;
            soma += 2 * fx;
        }

        if (mostrar_tabela) {
            printf("%-5d %-15.6lf %-15.8lf %-15d\n", i, x, fx, coef);
        }
    }

    if (mostrar_tabela) {
        printf("--------------------------------------------------------\n");
    }

    return (h / 3.0) * soma;
}

// ========================================
// Calcular erro teórico
// ========================================
double calcular_erro(double a, double b, int n) {
    double h = (b - a) / n;
    double max_f4 = encontrar_max_derivada_quarta(a, b, n);
    double erro = (pow(h, 4) / 180.0) * (b - a) * max_f4;

    return erro;
}

// ========================================
// Integração por método dos Trapézios (para comparação)
// ========================================
double trapezios(double a, double b, int n) {
    double h = (b - a) / n;
    double soma = 0.0;

    soma = funcao(a) + funcao(b);

    for (int i = 1; i < n; i++) {
        double x = a + i * h;
        soma += 2 * funcao(x);
    }

    return (h / 2.0) * soma;
}

// ========================================
// Integração por Simpson 3/8 (para comparação)
// ========================================
double simpson_3_8(double a, double b, int n) {
    // n deve ser múltiplo de 3
    if (n % 3 != 0) {
        n = ((n / 3) + 1) * 3;
    }

    double h = (b - a) / n;
    double soma = funcao(a) + funcao(b);

    for (int i = 1; i < n; i++) {
        double x = a + i * h;
        if (i % 3 == 0) {
            soma += 2 * funcao(x);
        } else {
            soma += 3 * funcao(x);
        }
    }

    return (3 * h / 8.0) * soma;
}

// ========================================
// Comparar métodos de integração
// ========================================
void comparar_metodos(double a, double b, int n, double valor_exato) {
    double resultado_simpson, resultado_trapezios, resultado_simpson38;
    double erro_simpson, erro_trapezios, erro_simpson38;

    // Ajustar n para ser par (Simpson 1/3)
    if (n % 2 != 0)
        n++;

    printf("\n========================================\n");
    printf("        COMPARACAO DE METODOS\n");
    printf("========================================\n");
    printf("Intervalo: [%.4lf, %.4lf]\n", a, b);
    printf("Subintervalos: %d\n", n);

    if (valor_exato != 0) {
        printf("Valor exato: %.10lf\n", valor_exato);
    }
    printf("\n");

    // Calcular integrais
    resultado_simpson = simpson_1_3(a, b, n, 0);
    resultado_trapezios = trapezios(a, b, n);
    resultado_simpson38 = simpson_3_8(a, b, n);

    // Calcular erros se valor exato fornecido
    if (valor_exato != 0) {
        erro_simpson = fabs(valor_exato - resultado_simpson);
        erro_trapezios = fabs(valor_exato - resultado_trapezios);
        erro_simpson38 = fabs(valor_exato - resultado_simpson38);
    }

    // Exibir resultados
    printf("%-20s %-20s", "Metodo", "Resultado");
    if (valor_exato != 0) {
        printf("%-20s", "Erro Absoluto");
    }
    printf("\n");
    printf("------------------------------------------------------------------------\n");

    printf("%-20s %-20.10lf", "Simpson 1/3", resultado_simpson);
    if (valor_exato != 0) {
        printf("%-20.2e", erro_simpson);
    }
    printf("\n");

    printf("%-20s %-20.10lf", "Trapezios", resultado_trapezios);
    if (valor_exato != 0) {
        printf("%-20.2e", erro_trapezios);
    }
    printf("\n");

    printf("%-20s %-20.10lf", "Simpson 3/8", resultado_simpson38);
    if (valor_exato != 0) {
        printf("%-20.2e", erro_simpson38);
    }
    printf("\n");

    if (valor_exato != 0) {
        printf("------------------------------------------------------------------------\n");
        printf("\nMelhor metodo: ");
        if (erro_simpson <= erro_trapezios && erro_simpson <= erro_simpson38) {
            printf("Simpson 1/3 ✓\n");
        } else if (erro_simpson38 <= erro_trapezios) {
            printf("Simpson 3/8 ✓\n");
        } else {
            printf("Trapezios ✓\n");
        }
    }

    printf("========================================\n");
}

// ========================================
// Encontrar n necessário para erro desejado
// ========================================
int encontrar_n_para_erro(double a, double b, double erro_desejado) {
    // Fórmula: E = (h^4/180)(b-a) max|f^(4)|
    // h = (b-a)/n
    // E = ((b-a)^5)/(180*n^4) * max|f^(4)|
    // n^4 = ((b-a)^5 * max|f^(4)|) / (180 * E)

    double max_f4 = encontrar_max_derivada_quarta(a, b, 100);
    double n4 = (pow(b - a, 5) * max_f4) / (180.0 * erro_desejado);
    int n = (int)ceil(pow(n4, 0.25));

    // n deve ser par
    if (n % 2 != 0)
        n++;

    return n;
}

// ========================================
// Menu interativo
// ========================================
void menu() {
    int opcao, n, mostrar_tabela;
    double a, b, resultado, erro, valor_exato, erro_desejado;

    exibir_cabecalho();

    do {
        printf("\n========================================\n");
        printf("            MENU PRINCIPAL\n");
        printf("========================================\n");
        printf("1. Integrar por Simpson 1/3\n");
        printf("2. Calcular erro teorico\n");
        printf("3. Comparar metodos de integracao\n");
        printf("4. Encontrar n para erro desejado\n");
        printf("5. Integracao rapida (padrao)\n");
        printf("0. Sair\n");
        printf("========================================\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
        case 1:
            printf("\n--- Integracao por Simpson 1/3 ---\n");
            printf("Digite o limite inferior (a): ");
            scanf("%lf", &a);
            printf("Digite o limite superior (b): ");
            scanf("%lf", &b);
            printf("Digite o numero de subintervalos (par): ");
            scanf("%d", &n);
            printf("Mostrar tabela de pontos? (1-Sim, 0-Nao): ");
            scanf("%d", &mostrar_tabela);

            resultado = simpson_1_3(a, b, n, mostrar_tabela);
            erro = calcular_erro(a, b, n);

            printf("\n========================================\n");
            printf("RESULTADO\n");
            printf("========================================\n");
            printf("Integral: ∫[%.4lf, %.4lf] f(x)dx = %.10lf\n", a, b, resultado);
            printf("Erro estimado: %.2e\n", erro);
            printf("========================================\n");
            break;

        case 2:
            printf("\n--- Calculo de Erro Teorico ---\n");
            printf("Digite o limite inferior (a): ");
            scanf("%lf", &a);
            printf("Digite o limite superior (b): ");
            scanf("%lf", &b);
            printf("Digite o numero de subintervalos (par): ");
            scanf("%d", &n);

            if (n % 2 != 0) {
                printf("AVISO: n ajustado para %d (deve ser par)\n", n + 1);
                n++;
            }

            erro = calcular_erro(a, b, n);
            double h = (b - a) / n;
            double max_f4 = encontrar_max_derivada_quarta(a, b, n);

            printf("\n========================================\n");
            printf("            ANALISE DE ERRO\n");
            printf("========================================\n");
            printf("Passo (h): %.6lf\n", h);
            printf("max|f⁽⁴⁾(x)|: %.6lf\n", max_f4);
            printf("Erro teorico: E = (h⁴/180)(b-a) max|f⁽⁴⁾|\n");
            printf("             E = %.2e\n", erro);
            printf("========================================\n");
            break;

        case 3:
            printf("\n--- Comparacao de Metodos ---\n");
            printf("Digite o limite inferior (a): ");
            scanf("%lf", &a);
            printf("Digite o limite superior (b): ");
            scanf("%lf", &b);
            printf("Digite o numero de subintervalos: ");
            scanf("%d", &n);
            printf("Digite o valor exato (ou 0 se desconhecido): ");
            scanf("%lf", &valor_exato);

            comparar_metodos(a, b, n, valor_exato);
            break;

        case 4:
            printf("\n--- Encontrar n para Erro Desejado ---\n");
            printf("Digite o limite inferior (a): ");
            scanf("%lf", &a);
            printf("Digite o limite superior (b): ");
            scanf("%lf", &b);
            printf("Digite o erro maximo desejado: ");
            scanf("%lf", &erro_desejado);

            n = encontrar_n_para_erro(a, b, erro_desejado);

            printf("\n========================================\n");
            printf("Numero de subintervalos necessario: n = %d\n", n);
            printf("Passo correspondente: h = %.6lf\n", (b - a) / n);
            printf("\nCalculando integral com n = %d...\n", n);

            resultado = simpson_1_3(a, b, n, 0);
            erro = calcular_erro(a, b, n);

            printf("\nResultado: %.10lf\n", resultado);
            printf("Erro estimado: %.2e\n", erro);
            printf("========================================\n");
            break;

        case 5:
            printf("\n--- Integracao Rapida ---\n");
            printf("Digite o limite inferior (a): ");
            scanf("%lf", &a);
            printf("Digite o limite superior (b): ");
            scanf("%lf", &b);

            n = 10; // padrão
            printf("\nUsando n = %d subintervalos (padrao)\n", n);

            resultado = simpson_1_3(a, b, n, 0);

            printf("\n========================================\n");
            printf("Resultado: %.10lf\n", resultado);
            printf("========================================\n");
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
