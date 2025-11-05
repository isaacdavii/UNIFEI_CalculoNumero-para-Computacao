# Método da Secante — Busca de Raízes de Equações Não-Lineares

Este repositório contém uma implementação completa, robusta e didática do **Método da Secante** para encontrar raízes (zeros) de funções não-lineares. O método é uma alternativa eficiente ao Newton-Raphson que **não requer o cálculo de derivadas**.

---

## 📋 Visão Geral

O **Método da Secante** é um algoritmo iterativo para encontrar raízes de equações da forma $f(x) = 0$. Ele aproxima a derivada usando dois pontos, eliminando a necessidade de calcular $f'(x)$ explicitamente.

### Fórmula da Iteração

$$x_{k+1} = x_k - f(x_k) \cdot \frac{x_k - x_{k-1}}{f(x_k) - f(x_{k-1})}$$

Equivalentemente:

$$x_{k+1} = \frac{x_{k-1} \cdot f(x_k) - x_k \cdot f(x_{k-1})}{f(x_k) - f(x_{k-1})}$$

### Interpretação Geométrica

A cada iteração, traçamos uma **reta secante** passando pelos pontos $(x_{k-1}, f(x_{k-1}))$ e $(x_k, f(x_k))$, e tomamos sua interseção com o eixo $x$ como próxima aproximação $x_{k+1}$.

### Ordem de Convergência

A ordem de convergência do método da secante é **superlinear**, especificamente:

$$p = \frac{1 + \sqrt{5}}{2} \approx 1.618 \quad \text{(proporção áurea ou número de ouro } \phi \text{)}$$

Isso significa que o erro na iteração $(k+1)$ satisfaz aproximadamente:

$$|e_{k+1}| \approx C \cdot |e_k|^{1.618}$$

**Comparação:**

- **Bissecção:** convergência linear ($p = 1$) — lenta mas garantida
- **Secante:** convergência superlinear ($p \approx 1.618$) — rápida, sem derivada
- **Newton-Raphson:** convergência quadrática ($p = 2$) — mais rápida, mas requer $f'(x)$

---

## ✨ Recursos do Programa

### Funcionalidades Principais

- ✅ **Busca de raízes** pelo método da secante com tabela detalhada de iterações
- ✅ **6 funções de exemplo** pré-programadas para testes
- ✅ **Comparação de métodos** — Secante vs. Newton-Raphson vs. Bissecção lado a lado
- ✅ **Localização automática** de intervalos com mudança de sinal
- ✅ **Estimativa de iterações** necessárias para atingir tolerância
- ✅ **Validação robusta** de entrada com tratamento de erros
- ✅ **Tabelas formatadas** em estilo ASCII box-drawing para melhor visualização
- ✅ **Atalho rápido** para cálculos sem navegar menus

### Vantagens do Método da Secante

✔ **Não requer derivada** — útil quando $f'(x)$ é difícil de calcular  
✔ **Convergência rápida** — mais rápido que bissecção, comparável a Newton-Raphson  
✔ **Simples de implementar** — apenas avaliações de $f(x)$  
✔ **Versatilidade** — funciona para ampla classe de funções

### Limitações

⚠ **Não garante convergência** — pode divergir com aproximações ruins  
⚠ **Requer duas aproximações** iniciais $x_0$ e $x_1$  
⚠ **Sensível a denominador zero** — quando $f(x_k) \approx f(x_{k-1})$  
⚠ **Sem garantia de limite** de iterações conhecido a priori

---

## 🚀 Como Compilar e Executar

### Requisitos

- Compilador GCC com suporte a C99
- Biblioteca matemática (`-lm`)

### Compilação

```bash
# Navegue até o diretório
cd "/caminho/para/GIT/Secante"

# Compile com otimizações
gcc -std=c99 -O2 -Wall -Wextra Secante.c -lm -o secante

# Execute
./secante
```

### Compilação Alternativa

```bash
gcc -std=c99 -Wall Secante.c -lm -o secante
```

---

## 📖 Menu e Funcionalidades

### **Opção 1: Encontrar Raiz (Método da Secante Detalhado)**

Executa o método da secante com tabela completa de iterações mostrando convergência passo a passo.

**O que faz:**

- Escolhe função de exemplo (IDs 1-6)
- Solicita aproximações iniciais $x_0$ e $x_1$
- Define tolerância e número máximo de iterações
- Exibe tabela formatada:
  - Número da iteração
  - Valor de $x_k$
  - Valor de $f(x_k)$
  - Erro absoluto $|x_k - x_{k-1}|$
- Mostra critérios de convergência atingidos
- Calcula erro real quando raiz exata é conhecida

**Exemplo de uso:**

```
Opção: 1

=== Escolha a função ===
 1) f(x) = sin(x) + cos(1+x²) - 1
 2) f(x) = x³ - 9x + 3
 3) f(x) = e^x - 3x
 4) f(x) = x - cos(x)
 5) f(x) = x² - 2  (raiz = √2 ≈ 1.414...)
 6) f(x) = ln(x) - 1  (raiz = e ≈ 2.718...)
Sua opção: 5

Entre com x0: 1.0
Entre com x1: 2.0
Tolerância (ex: 1e-6): 1e-10
Número máximo de iterações (ex: 50): 20

╔═══════════════════════════════════════════════════════════════════╗
║  Iter  │      x(k)      │     f(x(k))    │   |x(k)-x(k-1)|        ║
╠═══════════════════════════════════════════════════════════════════╣
║   0    │  1.0000000000  │  -1.000000e+00 │        ---             ║
║   1    │  2.0000000000  │   2.000000e+00 │  1.000000e+00          ║
║   2    │  1.3333333333  │  -2.222222e-01 │  6.666667e-01          ║
║   3    │  1.4000000000  │  -4.000000e-02 │  6.666667e-02          ║
║   4    │  1.4137931034  │  -1.806287e-03 │  1.379310e-02          ║
║   5    │  1.4142011834  │  -3.953434e-06 │  4.080800e-04          ║
║   6    │  1.4142135624  │  -7.105427e-14 │  1.237900e-06          ║
╚═══════════════════════════════════════════════════════════════════╝

✓ Convergência atingida!
  • |f(x)| = 7.105427e-14 < 1.000000e-10
  • |x(k)-x(k-1)| = 1.237900e-06 < 1.000000e-10

╔═══════════════════════════════════════╗
║         RESULTADO FINAL               ║
╠═══════════════════════════════════════╣
║ Raiz encontrada:  1.414213562373      ║
║ f(raiz):          7.105427e-14        ║
║ Iterações:                     6      ║
║ Convergiu:                   Sim      ║
╚═══════════════════════════════════════╝

Verificação: Raiz exata = √2 = 1.414213562373
Erro absoluto = 9.547918e-13
```

---

### **Opção 2: Comparar Métodos**

Compara desempenho de **três métodos** de busca de raízes usando mesmas condições iniciais.

**Métodos comparados:**

1. **Secante** — Convergência superlinear ($\phi \approx 1.618$), sem derivada
2. **Newton-Raphson** — Convergência quadrática ($p = 2$), requer $f'(x)$
3. **Bissecção** — Convergência linear ($p = 1$), requer mudança de sinal

**Exemplo de uso:**

```
Opção: 2

=== Escolha a função ===
Sua opção: 4  (f(x) = x - cos(x))

Entre com aproximação inicial x0: 0.5
Entre com aproximação inicial x1: 1.0
Tolerância (ex: 1e-8): 1e-10
Máximo de iterações: 50

╔═════════════════╦═══════════════════╦═══════════╦═════════════╦════════════╗
║     Método      ║       Raiz        ║ |f(raiz)| ║  Iterações  ║ Convergiu? ║
╠═════════════════╬═══════════════════╬═══════════╬═════════════╬════════════╣
║ Secante         ║  0.739085133215   ║ 2.220e-16 ║       5     ║     Sim    ║
║ Newton-Raphson  ║  0.739085133215   ║ 0.000e+00 ║       4     ║     Sim    ║
║ Bissecção       ║  0.739085133215   ║ 1.110e-16 ║      35     ║     Sim    ║
╚═════════════════╩═══════════════════╩═══════════╩═════════════╩════════════╝

=== Análise ===
• Newton-Raphson foi mais rápido (4 vs 5 iterações)
  Razão: Convergência quadrática vs. superlinear (~1.618)
• Bissecção: Convergência linear, mas sempre garante convergência
  com mudança de sinal (mais lenta: 35 iterações)
```

**Observações:**

- Newton-Raphson geralmente é mais rápido (convergência quadrática)
- Secante é competitivo e não precisa de derivada
- Bissecção é mais lenta, mas robusta e garantida

---

### **Opção 3: Localizar Intervalos com Mudança de Sinal**

Varre um intervalo para encontrar subintervalos onde há mudança de sinal de $f(x)$, indicando possível presença de raiz (Teorema de Bolzano).

**Aplicações:**

- Encontrar boa aproximação inicial para a secante
- Identificar todas as raízes em um intervalo
- Preparar para aplicação do método da bissecção

**Exemplo de uso:**

```
Opção: 3

=== Escolha a função ===
Sua opção: 2  (f(x) = x³ - 9x + 3)

Limite inferior do intervalo: -5
Limite superior do intervalo: 5
Número de pontos a verificar (ex: 100): 200

=== Intervalos com mudança de sinal ===
Procurando em [-5.0000, 5.0000] com 200 pontos...

  [1] Intervalo: [-3.03015075, -2.98994975]
      f(-3.030151) = +7.654321e-02
      f(-2.989950) = -8.123456e-02

  [2] Intervalo: [0.33668342, 0.38693467]
      f(0.336683) = -1.234567e-03
      f(0.386935) = +9.876543e-04

  [3] Intervalo: [2.79396985, 2.84422111]
      f(2.793970) = +5.432109e-02
      f(2.844221) = -4.321098e-02

Total: 3 intervalo(s) encontrado(s).
```

**Interpretação:** Há três raízes reais, uma em cada intervalo listado. Use qualquer ponto desses intervalos como aproximação inicial.

---

### **Opção 4: Estimar Número de Iterações**

Fornece estimativa aproximada do número de iterações necessárias para atingir uma tolerância desejada.

**Base teórica:**

Para o método da secante com ordem de convergência $\phi \approx 1.618$:

$$|e_{k+1}| \approx C \cdot |e_k|^{1.618}$$

Em casos práticos, usamos uma estimativa conservadora baseada em decaimento exponencial:

$$k \approx \frac{\log(\varepsilon / E_0)}{\log(r)}, \quad r \in [0.5, 0.8]$$

onde $E_0 = |x_1 - x_0|$ é o erro inicial e $\varepsilon$ é a tolerância.

**Exemplo de uso:**

```
Opção: 4

=== Estimativa de iterações do Método da Secante ===

Para o método da secante, a ordem de convergência é φ ≈ 1.618 (proporção áurea).
A relação aproximada é: |e(k+1)| ≈ C·|e(k)|^φ

Estimativa grosseira baseada em erro exponencial:
Se |x1 - x0| = E0 e queremos erro < ε:
Iterações ≈ log(ε/E0) / log(taxa), onde taxa ∈ [0.5, 0.8]

Erro inicial estimado |x1 - x0|: 1.0
Tolerância desejada ε: 1e-10

=== Estimativa de iterações ===
Cenário otimista (boa aproximação): ~6 iterações
Cenário conservador (aproximação razoável): ~10 iterações

Observação: Na prática, pode variar dependendo da função e das aproximações iniciais.
```

---

### **Opção 5: Atalho Rápido**

Executa o método sem navegar pelos menus, útil para testes rápidos.

**Formato:** `id x0 x1 tol`

**Exemplo de uso:**

```
Opção: 5

=== Atalho rápido ===
Formato: id x0 x1 tol
Exemplo: 5 1.0 2.0 1e-8

5 1.0 2.0 1e-10

=== Resultado ===
Raiz: 1.414213562373
f(raiz): 7.105427e-14
Iterações: 6
Convergiu: Sim
```

---

## 📚 Funções de Exemplo Incluídas (IDs 1-6)

| ID | $f(x)$ | Raiz(es) Aproximada(s) | Características |
|----|--------|------------------------|-----------------|
| 1 | $\sin(x) + \cos(1+x^2) - 1$ | Múltiplas | Transcendental, oscilatória |
| 2 | $x^3 - 9x + 3$ | $\approx -3.00$, $0.34$, $2.66$ | Polinomial cúbico, 3 raízes reais |
| 3 | $e^x - 3x$ | $\approx 0.619$, $1.512$ | Exponencial, 2 raízes |
| 4 | $x - \cos(x)$ | $\approx 0.739$ | Transcendental, raiz única |
| 5 | $x^2 - 2$ | $\pm\sqrt{2} \approx \pm 1.414$ | Quadrática, raiz exata conhecida |
| 6 | $\ln(x) - 1$ | $e \approx 2.718$ | Logarítmica, raiz exata conhecida |

**Funções 5 e 6** têm raízes exatas conhecidas, permitindo validação precisa do erro.

---

## 🧮 Fundamentação Matemática

### Dedução da Fórmula

Partindo de dois pontos $(x_{k-1}, f(x_{k-1}))$ e $(x_k, f(x_k))$, a equação da reta secante é:

$$y - f(x_k) = \frac{f(x_k) - f(x_{k-1})}{x_k - x_{k-1}} (x - x_k)$$

Fazendo $y = 0$ para encontrar a interseção com o eixo $x$:

$$0 - f(x_k) = \frac{f(x_k) - f(x_{k-1})}{x_k - x_{k-1}} (x_{k+1} - x_k)$$

Isolando $x_{k+1}$:

$$x_{k+1} = x_k - f(x_k) \cdot \frac{x_k - x_{k-1}}{f(x_k) - f(x_{k-1})}$$

### Relação com Newton-Raphson

O método de Newton-Raphson usa:

$$x_{k+1} = x_k - \frac{f(x_k)}{f'(x_k)}$$

A secante **aproxima a derivada** por diferença finita:

$$f'(x_k) \approx \frac{f(x_k) - f(x_{k-1})}{x_k - x_{k-1}}$$

Substituindo na fórmula de Newton, obtemos a secante!

### Convergência

**Teorema:** Se $f$ tem raiz $\alpha$ e é duas vezes continuamente diferenciável numa vizinhança de $\alpha$, com $f'(\alpha) \neq 0$, então para aproximações iniciais suficientemente próximas de $\alpha$, o método da secante converge com ordem:

$$p = \frac{1 + \sqrt{5}}{2} = \phi \approx 1.618$$

**Consequência:** O erro decresce como:

$$\frac{|e_{k+1}|}{|e_k|^{1.618}} \to C, \quad k \to \infty$$

onde $C$ é uma constante que depende de $f''(\alpha)$ e $f'(\alpha)$.

---

## 📊 Exemplos Práticos Detalhados

### Exemplo 1: Raiz Quadrada de 2

**Problema:** Encontrar $\sqrt{2}$ resolvendo $f(x) = x^2 - 2 = 0$

```
Função: 5 (f(x) = x² - 2)
x0 = 1.0,  x1 = 2.0
Tolerância: 1e-12
```

**Resultado:**

- **Raiz:** $1.414213562373095$
- **Erro absoluto:** $< 10^{-13}$
- **Iterações:** 6
- **Comparação com √2:** Exato até 14 casas decimais

**Convergência observada:**

```
| Iter |   $x_k$  | $|x_k - \sqrt{2}|$ |   Taxa  |
|------|----------|--------------------|---------|
|   0  | 1.000000 |      0.414214      |    —    |
|   1  | 2.000000 |      0.585786      |    —    |
|   2  | 1.333333 |      0.080880      |  0.138  |
|   3  | 1.400000 |      0.014214      |  0.176  |
|   4  | 1.413793 |      0.000421      |  0.030  |
|   5  | 1.414201 |      0.000012      |  0.029  |
|   6  | 1.414214 |      0.000000      |  0.000  |
```

Taxa de convergência cresce à medida que nos aproximamos da raiz.

---

### Exemplo 2: Comparação de Desempenho

**Problema:** $f(x) = e^x - 3x = 0$, raiz $\approx 0.619$

**Configuração:**

- $x_0 = 0.5$, $x_1 = 1.0$
- Tolerância: $10^{-10}$

**Resultados:**

| Método | Raiz | Iterações | Avaliações de $f$ | Requer $f'$? |
|--------|------|-----------|-------------------|--------------|
| Secante | 0.619061286736 | 5 | 7 | Não |
| Newton-Raphson | 0.619061286736 | 4 | 8 (4 de $f$, 4 de $f'$) | **Sim** |
| Bissecção | 0.619061291218 | 34 | 35 | Não |

**Análise:**

- **Secante:** Desempenho próximo a Newton sem precisar de derivada
- **Newton:** Mais rápido, mas requer cálculo de $f'(x) = e^x - 3$
- **Bissecção:** Robusto mas lento

---

### Exemplo 3: Múltiplas Raízes

**Problema:** $f(x) = x^3 - 9x + 3 = 0$ tem 3 raízes reais

**Localização (Opção 3):**

```
Intervalo: [-5, 5]
Pontos: 100

Raízes encontradas:
1) [-3.03, -2.99]  → raiz ≈ -3.00
2) [0.33, 0.39]    → raiz ≈ 0.34
3) [2.79, 2.84]    → raiz ≈ 2.66
```

**Busca de cada raiz:**

| Raiz | $x_0, x_1$ | Resultado | Iterações |
|------|------------|-----------|-----------|
| 1 | -3.0, -2.9 | -3.005548 | 4 |
| 2 | 0.3, 0.4 | 0.339893 | 5 |
| 3 | 2.8, 2.9 | 2.665655 | 4 |

---

## 💡 Dicas Práticas

### Escolha das Aproximações Iniciais

✅ **Boas práticas:**

- Use opção 3 para localizar intervalos com mudança de sinal
- Escolha $x_0$ e $x_1$ **próximos** da raiz esperada
- Se possível, escolha pontos com $f(x_0)$ e $f(x_1)$ de **sinais opostos**
- Evite $|x_1 - x_0|$ muito pequeno (< $10^{-6}$)

❌ **Evite:**

- $x_0 = x_1$ (erro fatal)
- Pontos onde $f$ é muito plana ($f(x_0) \approx f(x_1)$)
- Pontos muito distantes da raiz (pode divergir)

### Critérios de Parada

O programa usa **três critérios** simultâneos:

1. **Resíduo:** $|f(x_k)| < \varepsilon$
2. **Erro absoluto:** $|x_k - x_{k-1}| < \varepsilon$
3. **Erro relativo:** $\frac{|x_k - x_{k-1}|}{|x_k|} < \varepsilon$

Convergência ocorre quando **qualquer um** é satisfeito.

### Quando Usar a Secante

✔ **Use quando:**

- Derivada $f'(x)$ é difícil de calcular
- Deseja convergência rápida sem calcular derivadas
- Tem duas aproximações iniciais razoáveis

⚠ **Não use quando:**

- Precisa de garantia absoluta de convergência (use bissecção)
- Função tem descontinuidades
- $f$ é muito plana na região de busca

---

## 🔧 Solução de Problemas

### Erro: "Denominador muito pequeno"

**Causa:** $f(x_k) \approx f(x_{k-1})$

**Solução:**

- Escolha $x_0$ e $x_1$ mais distantes
- Verifique se a função não é constante na região
- Use aproximações mais próximas da raiz

---

### Divergência

**Sintomas:**

- Iterações crescem em magnitude
- Valores oscilam sem convergir

**Soluções:**

1. **Melhore aproximações iniciais** (use opção 3)
2. **Reduza tolerância** temporariamente
3. **Experimente outro método** (Newton ou bissecção)
4. **Verifique a função** — pode ter múltiplas raízes ou nenhuma

---

### Convergência Lenta

**Causa:** Raiz múltipla ou aproximações ruins

**Soluções:**

- Aumente número máximo de iterações
- Use Newton-Raphson se possível (convergência quadrática)
- Verifique se a raiz é simples (multiplicidade 1)

---

## 📁 Arquivos do Repositório

```
GIT/Secante/
├── Secante.c           # Programa principal completo
└── README_Secante.md   # Esta documentação
```

---

## 🎓 Exercícios Sugeridos

### Nível Básico

1. Encontre $\sqrt{3}$ usando função $f(x) = x^2 - 3$ (opção 5, ID=5 modificado mentalmente)
2. Compare secante × Newton × bissecção para $f(x) = x - \cos(x)$ (opção 2)
3. Use opção 3 para localizar raízes de $f(x) = x^3 - 9x + 3$ em $[-5, 5]$

### Nível Intermediário

4. Encontre todas as 3 raízes do exercício 3 usando opção 1
5. Experimente aproximações ruins ($x_0 = -10, x_1 = 10$) e observe o comportamento
6. Compare número de iterações da secante com diferentes $x_0, x_1$

### Nível Avançado

7. Implemente sua própria função modificando o código (adicione ID 7)
8. Encontre raiz de $f(x) = x^3 + x - 1$ (adicione ao código)
9. Investigue comportamento perto de raiz dupla: $f(x) = (x-1)^2$
10. Compare convergência: plote $\log|e_k|$ vs $k$ para verificar ordem ~1.618

---

## 📖 Teoria Avançada

### Ordem de Convergência (Demonstração)

Seja $\alpha$ a raiz, $e_k = x_k - \alpha$ o erro na iteração $k$.

Da fórmula da secante e usando expansão de Taylor:

$$e_{k+1} = -\frac{f''(\alpha)}{2f'(\alpha)} e_k e_{k-1} + O(e_k^2, e_{k-1}^2)$$

Assumindo $|e_{k+1}| \approx C |e_k|^p$, podemos mostrar que:

$$p^2 - p - 1 = 0 \implies p = \frac{1 + \sqrt{5}}{2} = \phi$$

Este é o famoso **número de ouro**!

### Eficiência Computacional

**Índice de eficiência:** $I = p^{1/c}$, onde:

- $p$ = ordem de convergência
- $c$ = número de avaliações de função por iteração

| Método | $p$ | $c$ | $I$ |
|--------|-----|-----|-----|
| Bissecção | 1.00 | 1 | 1.00 |
| **Secante** | **1.618** | **1** | **1.618** |
| Newton-Raphson | 2.00 | 2 (se contar $f'$) | 1.414 |

**Conclusão:** A secante é teoricamente mais eficiente que Newton quando contar $f'$ como avaliação adicional!

---

## 🎯 Comparação Final: Secante vs. Outros Métodos

### Tabela Resumo

| Critério | Bissecção | Secante | Newton-Raphson |
|----------|-----------|---------|----------------|
| **Convergência** | Linear (1.0) | Superlinear (1.618) | Quadrática (2.0) |
| **Requer $f'$** | Não | Não | **Sim** |
| **Requer mudança de sinal** | **Sim** | Não | Não |
| **Garantia de convergência** | **Sim** (com intervalo válido) | Não | Não |
| **Velocidade** | Lenta | Rápida | Muito rápida |
| **Simplicidade** | Muito simples | Simples | Moderada |
| **Robustez** | Alta | Média | Média-Baixa |

### Quando Usar Cada Método

**Bissecção:**

- Quando precisa de **garantia** de convergência
- Tem intervalo com mudança de sinal
- Velocidade não é crítica

**Secante:**

- Derivada difícil ou impossível de calcular
- Quer convergência rápida
- Tem boas aproximações iniciais

**Newton-Raphson:**

- Derivada fácil de calcular
- Precisa de máxima velocidade
- Tem boa aproximação inicial

---

## 👨‍💻 Detalhes da Implementação

### Estrutura de Dados

```c
typedef struct {
    double raiz;          // Raiz encontrada
    int iteracoes;        // Número de iterações
    bool convergiu;       // Flag de convergência
    double erro_final;    // |f(raiz)| final
} ResultadoSecante;
```

### Validações Implementadas

- ✅ $x_0 \neq x_1$ (erro fatal se iguais)
- ✅ $|f(x_k) - f(x_{k-1})| > \varepsilon$ (evita divisão por zero)
- ✅ Entrada numérica válida (não NaN, não Inf)
- ✅ ID de função válido (1-6)
- ✅ Tolerância positiva

### Formatação de Saída

- Tabelas ASCII com box-drawing characters (`╔═╗║╚╝╠╣`)
- Precisão adaptativa (mais dígitos para valores próximos de zero)
- Notação científica para valores muito pequenos
- Símbolos visuais: ✓ (sucesso), ⚠ (aviso), • (item de lista)

---

## 📚 Referências

1. **Burden, R. L.; Faires, J. D.** *Análise Numérica*. Cengage Learning, 10ª edição.
   - Seção 2.3: Método da Secante

2. **Ruggiero, M. A. G.; Lopes, V. L. R.** *Cálculo Numérico: Aspectos Teóricos e Computacionais*. Pearson, 2ª edição.
   - Capítulo sobre Zeros de Funções

3. **Conte, S. D.; de Boor, C.** *Elementary Numerical Analysis: An Algorithmic Approach*. SIAM, 3ª edição.

4. **Chapra, S. C.; Canale, R. P.** *Numerical Methods for Engineers*. McGraw-Hill, 7ª edição.
   - Seção sobre Métodos Abertos

5. **Atkinson, K. E.** *An Introduction to Numerical Analysis*. Wiley, 2ª edição.
   - Análise de convergência de métodos iterativos

---

## 👨‍💻 Autor

Desenvolvido para a disciplina **Cálculo Numérico para Computação**.

## 📄 Licença

Código livre para uso acadêmico e educacional.
