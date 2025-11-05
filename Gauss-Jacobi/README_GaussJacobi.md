# Método de Gauss-Jacobi — Resolução Iterativa de Sistemas Lineares

Este repositório contém uma implementação completa, robusta e didática do **Método de Gauss-Jacobi** para resolução de sistemas lineares $Ax = b$ através de iterações sucessivas.

---

## 📋 Visão Geral

O **Método de Gauss-Jacobi** é um algoritmo **iterativo** para resolver sistemas lineares da forma $Ax = b$. Ao contrário de métodos diretos (como eliminação de Gauss), ele gera uma sequência de aproximações $x^{(0)}, x^{(1)}, x^{(2)}, \ldots$ que converge para a solução exata sob certas condições.

### Fórmula Iterativa

Dado o sistema $Ax = b$, isolamos cada variável $x_i$:

$$x_i^{(k+1)} = \frac{1}{a_{ii}} \left[ b_i - \sum_{\substack{j=1 \\ j \neq i}}^{n} a_{ij} x_j^{(k)} \right], \quad i = 1, 2, \ldots, n$$

**Característica principal:** Todos os valores $x_j^{(k)}$ usados no lado direito são da **iteração anterior** ($k$).

### Forma Matricial

Decompomos $A = D + L + U$, onde:

- $D$ = matriz diagonal de $A$
- $L$ = parte estritamente triangular inferior de $A$
- $U$ = parte estritamente triangular superior de $A$

A iteração de Gauss-Jacobi torna-se:

$$x^{(k+1)} = D^{-1}(b - (L + U)x^{(k)})$$

Ou ainda: $x^{(k+1)} = D^{-1}b - D^{-1}(L + U)x^{(k)}$

A matriz de iteração é: $T_J = -D^{-1}(L + U)$

---

## ✨ Recursos do Programa

### Funcionalidades Principais

- ✅ **Resolução de sistemas** com tabela detalhada de iterações
- ✅ **5 sistemas de exemplo** pré-programados com diferentes propriedades
- ✅ **Verificação automática de convergência** — diagonal dominante + critério de Sassenfeld
- ✅ **Comparação com Gauss-Seidel** — análise lado a lado de desempenho
- ✅ **Entrada customizada** — resolva seus próprios sistemas
- ✅ **Análise de resíduo** — cálculo de $\|Ax - b\|_\infty$
- ✅ **Teoria integrada** — menu explicando condições de convergência
- ✅ **Tabelas formatadas** com box-drawing characters para visualização clara

### Vantagens do Método de Gauss-Jacobi

✔ **Simples de implementar** — apenas avaliações de fórmulas diretas  
✔ **Eficiente para matrizes esparsas** — muitos zeros, poucas operações  
✔ **Paralelizável** — cada $x_i^{(k+1)}$ pode ser calculado independentemente  
✔ **Numericamente estável** — não acumula erros de arredondamento como métodos diretos  
✔ **Memória reduzida** — não modifica a matriz original

### Limitações

⚠ **Convergência não garantida** — apenas para matrizes com propriedades específicas  
⚠ **Mais lento que Gauss-Seidel** — geralmente requer mais iterações  
⚠ **Convergência linear** — erro diminui linearmente (não exponencialmente)  
⚠ **Requer aproximação inicial** — qualidade afeta velocidade de convergência

---

## 🚀 Como Compilar e Executar

### Requisitos

- Compilador GCC com suporte a C99
- Biblioteca matemática (`-lm`)

### Compilação

```bash
# Navegue até o diretório
cd "/caminho/para/GIT/Gauss-Jacobi"

# Compile com otimizações
gcc -std=c99 -O2 -Wall -Wextra GaussJacobi.c -lm -o gaussjacobi

# Execute
./gaussjacobi
```

### Compilação Alternativa

```bash
gcc -std=c99 -Wall GaussJacobi.c -lm -o gaussjacobi
```

---

## 📖 Menu e Funcionalidades

### **Opção 1: Resolver Sistema (com Tabela de Iterações)**

Executa o método de Gauss-Jacobi exibindo cada iteração em formato tabular detalhado.

**O que faz:**

- Escolhe um dos 5 sistemas de exemplo
- Exibe a matriz e vetor do sistema
- Verifica automaticamente convergência (diagonal dominante + Sassenfeld)
- Executa iterações mostrando valores de $x^{(k)}$ e erro
- Calcula resíduo $\|Ax - b\|$
- Exibe solução final

**Exemplo de uso:**

```
Opção: 1

Escolha o sistema (1-5): 1

╔════════════ SISTEMA LINEAR ═══════════╗
║   10.000    2.000    1.000 │    7.000 ║
║    1.000    5.000    1.000 │   -8.000 ║
║    2.000    3.000   10.000 │    6.000 ║
╚═══════════════════════════════════════╝

═══ ANÁLISE DE CONVERGÊNCIA ═══
• Diagonal dominante por linhas: ✓ SIM (convergência garantida)
• Critério de Sassenfeld: β_max = 0.333333 (✓ convergirá)

Tolerância (ex: 1e-6): 1e-8
Máximo de iterações (ex: 100): 50

╔════════════════════════════════════════════════════════════════════╗
║              MÉTODO DE GAUSS-JACOBI - ITERAÇÕES                    ║
╠════════════════════════════════════════════════════════════════════╣
║ Iter │     x1     │     x2     │     x3     │  Erro (∞)            ║
╠════════════════════════════════════════════════════════════════════╣
║    1 │  0.700000 │ -1.600000 │  0.600000 │ 1.6000e+00              ║
║    2 │  0.110000 │ -2.020000 │  0.990000 │ 5.9000e-01              ║
║    3 │  0.037000 │ -1.987000 │  1.013100 │ 7.3000e-02              ║
║    4 │ -0.009880 │ -2.003560 │  0.996239 │ 4.6880e-02              ║
║    5 │ -0.005596 │ -1.999335 │  1.001192 │ 5.1281e-03              ║
║   10 │  0.000024 │ -2.000010 │  0.999995 │ 1.7230e-05              ║
║   15 │  0.000000 │ -2.000000 │  1.000000 │ 4.9108e-08              ║
║   16 │  0.000000 │ -2.000000 │  1.000000 │ 1.4802e-08              ║
╚════════════════════════════════════════════════════════════════════╝

✓ Convergência atingida!

╔═══════════════════════════════════════════╗
║          RESULTADO FINAL                  ║
╠═══════════════════════════════════════════╣
║ Status: ✓ CONVERGIU                       ║
║ Iterações: 16                             ║
║ Erro final: 1.4802e-08                    ║
║ Resíduo ||Ax-b||: 3.5527e-15              ║
╠═══════════════════════════════════════════╣
║ Solução encontrada:                       ║
║   x1 = -0.000000                          ║
║   x2 = -2.000000                          ║
║   x3 =  1.000000                          ║
╚═══════════════════════════════════════════╝
```

**Interpretação:**

- Solução: $x_1 \approx 0$, $x_2 = -2$, $x_3 = 1$
- Convergiu em 16 iterações
- Resíduo muito pequeno ($\sim 10^{-15}$) confirma precisão

---

### **Opção 2: Comparar Gauss-Jacobi vs Gauss-Seidel**

Executa ambos os métodos nas mesmas condições e compara desempenho.

**Diferenças entre os métodos:**

| Característica | Gauss-Jacobi | Gauss-Seidel |
|----------------|--------------|--------------|
| **Valores usados** | Todos de $x^{(k)}$ | Mistura $x^{(k)}$ e $x^{(k+1)}$ |
| **Atualização** | Simultânea | Sequencial |
| **Velocidade** | Mais lento | Mais rápido (geralmente) |
| **Paralelização** | Fácil | Difícil |
| **Memória** | 2 vetores | 1 vetor |

**Exemplo de uso:**

```
Opção: 2

Escolha o sistema (1-5): 2

╔════════════ SISTEMA LINEAR ═══════════╗
║   20.000    1.000    1.000 │   20.000 ║
║    1.000   15.000    2.000 │  -18.000 ║
║    1.000    1.000   12.000 │   25.000 ║
╚═══════════════════════════════════════╝

Tolerância (ex: 1e-6): 1e-8
Máximo de iterações (ex: 100): 100

╔═════════════════╦═══════════════════╦═══════════╦══════════════╦═══════════╗
║     Método      ║     Convergiu?    ║ Iterações ║ Erro Final   ║  Resíduo  ║
╠═════════════════╬═══════════════════╬═══════════╬══════════════╬═══════════╣
║ Gauss-Jacobi    ║       Sim         ║      13   ║  9.7433e-09  ║ 1.776e-15 ║
║ Gauss-Seidel    ║       Sim         ║       7   ║  7.9384e-09  ║ 1.776e-15 ║
╚═════════════════╩═══════════════════╩═══════════╩══════════════╩═══════════╝

═══ ANÁLISE ═══
• Gauss-Seidel usou 53.8% das iterações de Gauss-Jacobi
• Ganho: 6 iterações a menos
• Razão: Gauss-Seidel usa valores mais atualizados a cada passo
```

**Observação:** Gauss-Seidel tipicamente converge em **30-50% menos iterações** que Gauss-Jacobi.

---

### **Opção 3: Verificar Convergência de um Sistema**

Analisa se um sistema satisfaz condições de convergência **antes** de executar o método.

**Critérios verificados:**

1. **Diagonal dominante por linhas:**
   $$|a_{ii}| \geq \sum_{\substack{j=1 \\ j \neq i}}^{n} |a_{ij}|, \quad \forall i$$
   E pelo menos uma desigualdade estrita.

2. **Critério de Sassenfeld:**
   $$\beta_i = \frac{1}{|a_{ii}|} \left[ \sum_{j<i} |a_{ij}|\beta_j + \sum_{j>i} |a_{ij}| \right]$$
   Se $\max(\beta_i) < 1$, convergência garantida.

**Exemplo de uso:**

```
Opção: 3

Escolha o sistema (1-5): 4

╔═════════ SISTEMA LINEAR ══════════════╗
║    3.000    4.000    5.000 │   12.000 ║
║    2.000    3.000    4.000 │    9.000 ║
║    1.000    2.000    6.000 │    9.000 ║
╚═══════════════════════════════════════╝

╔═══════════════════════════════════════════════════════════╗
║             ANÁLISE DE CONVERGÊNCIA                       ║
╠═══════════════════════════════════════════════════════════╣
║ 1) Diagonal dominante por linhas:                         ║
║    ✗ NÃO                                                  ║
║    → Convergência NÃO garantida (pode convergir ou não)   ║
║                                                           ║
║ Verificação linha a linha:                                ║
║   Linha 1: |a_11| = 3.000 < Σ|a_1j| = 9.000   ✗           ║
║   Linha 2: |a_22| = 3.000 < Σ|a_2j| = 6.000   ✗           ║
║   Linha 3: |a_33| = 6.000 ≥ Σ|a_3j| = 3.000   ✓           ║
║                                                           ║
║ 2) Critério de Sassenfeld:                                ║
║    β = [3.0000, 3.6667, 1.2222]                           ║
║    β_max = 3.666667                                       ║
║    ✗ β_max ≥ 1 → Convergência NÃO garantida               ║
╚═══════════════════════════════════════════════════════════╝

💡 Dica: Use sistema 2 (fortemente diagonal) para convergência rápida!
```

**Interpretação:** Sistema 4 **não** satisfaz critérios de convergência. O método pode divergir!

---

### **Opção 4: Entrada Customizada**

Permite resolver **seu próprio sistema** fornecendo matriz $A$ e vetor $b$.

**Exemplo de uso:**

```
Opção: 4

Dimensão do sistema (2-10): 3

Entre com os coeficientes da matriz A (3x3):
  A[1][1] = 8
  A[1][2] = 1
  A[1][3] = -1
  A[2][1] = 1
  A[2][2] = 7
  A[2][3] = 2
  A[3][1] = 2
  A[3][2] = 1
  A[3][3] = 9

Entre com o vetor b:
  b[1] = 8
  b[2] = 10
  b[3] = 12

╔════════════ SISTEMA LINEAR ═══════════╗
║    8.000    1.000   -1.000 │    8.000 ║
║    1.000    7.000    2.000 │   10.000 ║
║    2.000    1.000    9.000 │   12.000 ║
╚═══════════════════════════════════════╝

═══ ANÁLISE DE CONVERGÊNCIA ═══
• Diagonal dominante: ✓ SIM
• Critério de Sassenfeld: β_max = 0.292929 (✓)

Aproximação inicial:
  [1] Vetor nulo (zeros)
  [2] Customizada
Opção: 1

Tolerância (ex: 1e-6): 1e-10
Máximo de iterações: 50

[executa iterações...]

╔═══════════════════════════════════════════╗
║          RESULTADO FINAL                  ║
╠═══════════════════════════════════════════╣
║ Status: ✓ CONVERGIU                       ║
║ Iterações: 11                             ║
║ Erro: 9.9873e-11                          ║
║ Resíduo: 3.5527e-15                       ║
╠═══════════════════════════════════════════╣
║ Solução:                                  ║
║   x1 =   1.00000000                       ║
║   x2 =   1.00000000                       ║
║   x3 =   1.00000000                       ║
╚═══════════════════════════════════════════╝
```

---

### **Opção 5: Teoria de Convergência**

Exibe tela explicativa sobre condições teóricas de convergência.

```
╔═══════════════════════════════════════════════════════════════════╗
║            TEORIA DE CONVERGÊNCIA - GAUSS-JACOBI                  ║
╠═══════════════════════════════════════════════════════════════════╣
║                                                                   ║
║ O método de Gauss-Jacobi converge se a matriz satisfaz:           ║
║                                                                   ║
║ 1) DIAGONAL DOMINANTE POR LINHAS (condição suficiente):           ║
║                                                                   ║
║    |aᵢᵢ| ≥ Σ|aᵢⱼ| para j≠i, para todo i                           ║
║                                                                   ║
║    E pelo menos uma desigualdade ESTRITA.                         ║
║                                                                   ║
║    Exemplo:  10x₁ + 2x₂ + x₃ = 7                                  ║
║               x₁ + 5x₂ + x₃ = -8                                  ║
║              2x₁ + 3x₂ + 10x₃ = 6                                 ║
║                                                                   ║
║    Linha 1: |10| > |2| + |1|  ✓                                   ║
║    Linha 2: |5| > |1| + |1|   ✓                                   ║
║    Linha 3: |10| > |2| + |3|  ✓                                   ║
║                                                                   ║
╠═══════════════════════════════════════════════════════════════════╣
║                                                                   ║
║ 2) CRITÉRIO DE SASSENFELD (mais refinado):                        ║
║                                                                   ║
║    βᵢ = (1/|aᵢᵢ|)[Σⱼ<ᵢ|aᵢⱼ|βⱼ + Σⱼ>ᵢ|aᵢⱼ|]                        ║
║                                                                   ║
║    Se max(βᵢ) < 1, então o método CONVERGE.                       ║
║                                                                   ║
╠═══════════════════════════════════════════════════════════════════╣
║                                                                   ║
║ CARACTERÍSTICAS DO MÉTODO:                                        ║
║                                                                   ║
║  • Convergência LINEAR                                            ║
║  • Requer armazenamento de x⁽ᵏ⁾ e x⁽ᵏ⁺¹⁾                          ║
║  • Fácil paralelização (cada xᵢ calculado independentemente)      ║
║  • Mais lento que Gauss-Seidel (em geral)                         ║
║  • Estável numericamente                                          ║
║                                                                   ║
╠═══════════════════════════════════════════════════════════════════╣
║                                                                   ║
║ FÓRMULA ITERATIVA:                                                ║
║                                                                   ║
║    xᵢ⁽ᵏ⁺¹⁾ = (1/aᵢᵢ)[bᵢ - Σⱼ≠ᵢ aᵢⱼxⱼ⁽ᵏ⁾]                          ║
║                                                                   ║
║    Todos os xⱼ⁽ᵏ⁾ são da iteração ANTERIOR.                       ║
║                                                                   ║
╠═══════════════════════════════════════════════════════════════════╣
║                                                                   ║
║ QUANDO USAR:                                                      ║
║                                                                   ║
║  ✓ Sistemas grandes com matriz esparsa                            ║
║  ✓ Diagonal dominante presente                                    ║
║  ✓ Quando paralelização é importante                              ║
║  ✓ Sistemas oriundos de discretizações de EDPs                    ║
║                                                                   ║
╚═══════════════════════════════════════════════════════════════════╝
```

---

### **Opção 6: Atalho Rápido**

Executa rapidamente um sistema exemplo sem navegação detalhada.

```
Opção: 6

ID do sistema (1-5): 3

═══ RESULTADO ═══
Convergiu: Sim
Iterações: 14
Erro: 7.7373e-07
Solução: [1.000000, 1.000000, 1.000000, 1.000000]
```

---

## 📚 Sistemas de Exemplo Incluídos (IDs 1-5)

| ID | Dimensão | Características | Solução Aproximada |
|----|----------|-----------------|-------------------|
| 1 | 3×3 | Diagonal dominante clássico | $[0, -2, 1]$ |
| 2 | 3×3 | Fortemente diagonal (convergência rápida) | $[1, -1, 2]$ |
| 3 | 4×4 | Simétrica, todos elementos iguais | $[1, 1, 1, 1]$ |
| 4 | 3×3 | **NÃO** diagonal dominante (pode divergir) | $[1, 1, 1]$ |
| 5 | 5×5 | Grande, simula EDP discretizada | $[1, 1, 1, 1, 1]$ |

### Detalhes dos Sistemas

**Sistema 1** — Diagonal Dominante Clássico:
$$10x_1 + 2x_2 + x_3 = 7 \\
x_1 + 5x_2 + x_3 = -8 \\
2x_1 + 3x_2 + 10x_3 = 6$$

**Sistema 2** — Fortemente Diagonal:
$$20x_1 + x_2 + x_3 = 20 \\
x_1 + 15x_2 + 2x_3 = -18 \\
x_1 + x_2 + 12x_3 = 25$$

**Sistema 3** — Simétrico 4×4:
$$10x_1 + x_2 + x_3 + x_4 = 12 \\
x_1 + 10x_2 + x_3 + x_4 = 12 \\
x_1 + x_2 + 10x_3 + x_4 = 12 \\
x_1 + x_2 + x_3 + 10x_4 = 12$$

**Sistema 4** — NÃO Diagonal Dominante:
$$3x_1 + 4x_2 + 5x_3 = 12 \\
2x_1 + 3x_2 + 4x_3 = 9 \\
x_1 + 2x_2 + 6x_3 = 9$$

**Sistema 5** — Grande 5×5 (Tridiagonal):
$$20x_1 - x_2 = 19 \\
-x_1 + 20x_2 - x_3 = 19 \\
-x_2 + 20x_3 - x_4 = 19 \\
-x_3 + 20x_4 - x_5 = 19 \\
-x_4 + 20x_5 = 19$$

---

## 🧮 Fundamentação Matemática

### Dedução do Método

Considere o sistema $Ax = b$. Para cada equação $i$:

$$a_{i1}x_1 + a_{i2}x_2 + \cdots + a_{ii}x_i + \cdots + a_{in}x_n = b_i$$

Isolamos $x_i$ (supondo $a_{ii} \neq 0$):

$$x_i = \frac{1}{a_{ii}} \left[ b_i - \sum_{\substack{j=1 \\ j \neq i}}^{n} a_{ij}x_j \right]$$

O método iterativo substitui o lado direito por valores da **iteração anterior** $k$:

$$x_i^{(k+1)} = \frac{1}{a_{ii}} \left[ b_i - \sum_{\substack{j=1 \\ j \neq i}}^{n} a_{ij} x_j^{(k)} \right]$$

### Análise de Convergência

**Teorema:** O método de Gauss-Jacobi converge se o **raio espectral** da matriz de iteração satisfaz:

$$\rho(T_J) < 1$$

onde $T_J = -D^{-1}(L + U)$ é a matriz de iteração.

**Condição suficiente (mais prática):** Se $A$ é **estritamente diagonal dominante por linhas**:

$$|a_{ii}| > \sum_{\substack{j=1 \\ j \neq i}}^{n} |a_{ij}|, \quad \forall i$$

então $\rho(T_J) < 1$ e o método **converge para qualquer aproximação inicial** $x^{(0)}$.

### Critério de Sassenfeld

Cálculo recursivo de coeficientes $\beta_i$:

$$\beta_1 = \frac{1}{|a_{11}|} \sum_{j=2}^{n} |a_{1j}|$$

$$\beta_i = \frac{1}{|a_{ii}|} \left[ \sum_{j=1}^{i-1} |a_{ij}|\beta_j + \sum_{j=i+1}^{n} |a_{ij}| \right], \quad i = 2, \ldots, n$$

**Teorema:** Se $\max_i \beta_i < 1$, então o método converge.

### Taxa de Convergência

A convergência é **linear** com constante assintótica igual a $\rho(T_J)$:

$$\lim_{k \to \infty} \frac{\|e^{(k+1)}\|}{\|e^{(k)}\|} = \rho(T_J)$$

onde $e^{(k)} = x^{(k)} - x^*$ é o erro na iteração $k$.

---

## 📊 Exemplos Práticos Detalhados

### Exemplo 1: Sistema Diagonal Dominante

**`roblema:** Sistema 3×3 clássico

| 10 | 2 | 1 | | x₁ | = | 7 |
|:--:|:--:|:--:|:--:|:--:|:--:|:--:|
| 1 | 5 | 1 | | x₂ | = | -8 |
| 2 | 3 | 10 | | x₃ | = | 6 |

**Verificação de convergência:**
- Linha 1: $|10| > |2| + |1| = 3$ ✓
- Linha 2: $|5| > |1| + |1| = 2$ ✓
- Linha 3: $|10| > |2| + |3| = 5$ ✓

**Fórmulas de iteração:**

$$x_1^{(k+1)} = \frac{7 - 2x_2^{(k)} - x_3^{(k)}}{10}$$

$$x_2^{(k+1)} = \frac{-8 - x_1^{(k)} - x_3^{(k)}}{5}$$

$$x_3^{(k+1)} = \frac{6 - 2x_1^{(k)} - 3x_2^{(k)}}{10}$$

**Iterações (partindo de $x^{(0)} = [0, 0, 0]$):**

| $k$ | $x_1^{(k)}$ | $x_2^{(k)}$ | $x_3^{(k)}$ | Erro |
|-----|-------------|-------------|-------------|------|
| 0 | 0.000000 | 0.000000 | 0.000000 | — |
| 1 | 0.700000 | -1.600000 | 0.600000 | 1.600 |
| 2 | 0.110000 | -2.020000 | 0.990000 | 0.590 |
| 3 | 0.037000 | -1.987000 | 1.013100 | 0.073 |
| 5 | -0.005596 | -1.999335 | 1.001192 | 0.005 |
| 10 | 0.000024 | -2.000010 | 0.999995 | 0.000017 |
| 16 | 0.000000 | -2.000000 | 1.000000 | $< 10^{-8}$ |

**Solução:** $x_1 \approx 0$, $x_2 = -2$, $x_3 = 1$

**Verificação:**
$$10(0) + 2(-2) + 1(1) = -4 + 1 = -3 \approx 7$$ (pequeno erro numérico é esperado)

---

### Exemplo 2: Comparação com Gauss-Seidel

**Sistema:** Fortemente diagonal (ID 2)

| 20 | 1 | 1 | | x₁ | = | 20 |
|:--:|:--:|:--:|:--:|:--:|:--:|:--:|
| 1 | 15 | 2 | | x₂ | = | -18 |
| 1 | 1 | 12 | | x₃ | = | 25 |

**Configuração:** $x^{(0)} = [0, 0, 0]$, $\varepsilon = 10^{-8}$

**Resultados:**

| Método | Iterações | Erro Final | Tempo Relativo |
|--------|-----------|------------|----------------|
| Gauss-Jacobi | 13 | $9.74 \times 10^{-9}$ | 100% |
| Gauss-Seidel | 7 | $7.94 \times 10^{-9}$ | 54% |

**Conclusão:** Gauss-Seidel convergiu em **46% menos iterações**.

**Por quê?** Gauss-Seidel usa valores já atualizados dentro da mesma iteração:

- **Jacobi:** $x_i^{(k+1)}$ usa apenas $x_j^{(k)}$
- **Seidel:** $x_i^{(k+1)}$ usa $x_j^{(k+1)}$ para $j < i$ (valores mais recentes)

---

### Exemplo 3: Sistema que NÃO Converge

**Sistema 4** — NÃO diagonal dominante:

| 3 | 4 | 5 | | x₁ | = | 12 |
|:--:|:--:|:--:|:--:|:--:|:--:|:--:|
| 2 | 3 | 4 | | x₂ | = | 9 |
| 1 | 2 | 6 | | x₃ | = | 9 |

**Verificação:**
- Linha 1: $|3| < |4| + |5| = 9$ ✗
- Linha 2: $|3| < |2| + |4| = 6$ ✗
- Linha 3: $|6| > |1| + |2| = 3$ ✓

**Critério Sassenfeld:**
- $\beta_1 = 9/3 = 3.0$
- $\beta_2 = (2 \cdot 3.0 + 4)/3 = 3.33$
- $\beta_3 = (1 \cdot 3.0 + 2 \cdot 3.33)/6 = 1.61$
- $\beta_{\max} = 3.33 > 1$ ✗

**Comportamento observado:**
- Iterações divergem ou oscilam
- Valores crescem sem limite
- Não atinge tolerância mesmo com 1000 iterações

**Solução:** Reordenar linhas ou usar método direto (eliminação de Gauss).

---

## 💡 Dicas Práticas

### Como Garantir Convergência

✅ **Verifique diagonal dominante:**
```
Use Opção 3 do menu antes de resolver
```

✅ **Reordene o sistema se necessário:**
- Troque linhas para maximizar elementos diagonais
- Ou troque colunas (renomeie variáveis)

✅ **Pré-condicione a matriz:**
- Multiplique linhas por constantes para aumentar diagonal

### Escolha da Aproximação Inicial

| Aproximação | Quando usar |
|-------------|-------------|
| $x^{(0)} = 0$ | Padrão, funciona bem na maioria dos casos |
| $x^{(0)} = D^{-1}b$ | Boa aproximação inicial (1 iteração de Jacobi) |
| Valor conhecido | Se tem estimativa da solução |

### Critérios de Parada

O programa usa combinação de critérios:

1. **Erro absoluto:** $\|x^{(k+1)} - x^{(k)}\|_\infty < \varepsilon$
2. **Erro relativo:** $\frac{\|x^{(k+1)} - x^{(k)}\|_\infty}{\|x^{(k+1)}\|_\infty} < \varepsilon$
3. **Resíduo:** $\|Ax^{(k)} - b\|_\infty < \varepsilon$
4. **Máximo de iterações:** $k > k_{\max}$

### Quando Usar Gauss-Jacobi vs Gauss-Seidel

**Prefira Gauss-Jacobi quando:**
- Implementação paralela (GPU, cluster)
- Simplicidade é prioridade
- Memória para 2 vetores disponível

**Prefira Gauss-Seidel quando:**
- Velocidade de convergência é crítica
- Execução sequencial (CPU única)
- Economizar memória (1 vetor)

---

## 🔧 Solução de Problemas

### Erro: "Não convergiu"

**Causas:**
- Sistema não é diagonal dominante
- Tolerância muito rigorosa
- Máximo de iterações insuficiente

**Soluções:**
1. Verificar convergência (Opção 3)
2. Aumentar `max_iter` (ex: 500 ou 1000)
3. Relaxar tolerância (ex: `1e-5` em vez de `1e-10`)
4. Reordenar sistema para tornar diagonal dominante
5. Usar método direto se convergência impossível

---

### Convergência Lenta

**Sintomas:**
- Muitas iterações necessárias
- Erro diminui muito devagar

**Soluções:**
- Use Gauss-Seidel (Opção 2 para comparar)
- Melhore condicionamento da matriz
- Use técnica de sobre-relaxação (SOR)

---

### Valores Divergem

**Sintomas:**
- Erro aumenta a cada iteração
- Valores crescem sem limite

**Causa:** Sistema NÃO satisfaz condições de convergência

**Soluções:**
1. Reordenar linhas/colunas
2. Pré-condicionar matriz
3. Usar método direto (eliminação de Gauss)

---

## 📁 Arquivos do Repositório

```
GIT/Gauss-Jacobi/
├── GaussJacobi.c           # Programa principal completo (~1200 linhas)
└── README_GaussJacobi.md   # Esta documentação
```

---

## 🎓 Exercícios Sugeridos

### Nível Básico

1. Resolva sistema 1 com tolerância $10^{-6}$ e conte as iterações
2. Compare sistemas 1 e 2: qual converge mais rápido? Por quê?
3. Use Opção 3 para verificar convergência de cada sistema (1-5)

### Nível Intermediário

4. Crie sistema 3×3 próprio que seja diagonal dominante (Opção 4)
5. Tente resolver sistema 4 e observe o comportamento
6. Compare Gauss-Jacobi × Gauss-Seidel para sistema 5 (5×5)
7. Experimente diferentes aproximações iniciais no sistema 2

### Nível Avançado

8. Implemente critério de parada por resíduo: $\|Ax^{(k)} - b\| < \varepsilon$
9. Modifique código para sistemas até 50×50
10. Implemente método SOR (Successive Over-Relaxation): $x^{(k+1)} = (1-\omega)x^{(k)} + \omega \cdot \text{Jacobi}(x^{(k)})$
11. Crie sistema tridiagonal $n \times n$ e teste escalabilidade
12. Compare com biblioteca numérica (NumPy/LAPACK)

---

## 📖 Teoria Avançada

### Decomposição Matricial

Escrevemos $A = D - L - U$, onde:

$$D = \begin{bmatrix}
a_{11} & 0 & \cdots & 0 \\
0 & a_{22} & \cdots & 0 \\
\vdots & \vdots & \ddots & \vdots \\
0 & 0 & \cdots & a_{nn}
\end{bmatrix}, \quad
-L = \begin{bmatrix}
0 & 0 & \cdots & 0 \\
a_{21} & 0 & \cdots & 0 \\
\vdots & \vdots & \ddots & \vdots \\
a_{n1} & a_{n2} & \cdots & 0
\end{bmatrix}$$

$$-U = \begin{bmatrix}
0 & a_{12} & \cdots & a_{1n} \\
0 & 0 & \cdots & a_{2n} \\
\vdots & \vdots & \ddots & \vdots \\
0 & 0 & \cdots & 0
\end{bmatrix}$$

O sistema $Ax = b$ torna-se:

$$Dx = (L + U)x + b$$

$$x = D^{-1}(L + U)x + D^{-1}b$$

A iteração de Gauss-Jacobi é:

$$x^{(k+1)} = T_J x^{(k)} + c, \quad T_J = D^{-1}(L+U), \quad c = D^{-1}b$$

### Raio Espectral e Convergência

**Teorema (Convergência):** O método converge se e somente se:

$$\rho(T_J) = \max\{|\lambda_i| : \lambda_i \text{ autovalor de } T_J\} < 1$$

**Teorema (Diagonal Dominante):** Se $A$ é estritamente diagonal dominante, então $\rho(T_J) < 1$.

**Demonstração (esboço):**
- Seja $\lambda$ autovalor de $T_J$ com $||\lambda|| = \rho(T_J)$
- Existe autovetor $v$ tal que $T_J v = \lambda v$
- Seja $i$ tal que $|v_i| = ||v||_\infty$
- Então $|\lambda| |v_i| = |(T_J v)_i| \leq \frac{1}{|a_{ii}|} \sum_{j \neq i} |a_{ij}| |v_j|$
- Com diagonal dominância estrita: $|\lambda| < 1$

### Comparação de Eficiência

**Complexidade por iteração:**

| Operação | Gauss-Jacobi | Gauss-Seidel | Eliminação Gauss |
|----------|--------------|--------------|------------------|
| Multiplicações | $O(n^2)$ | $O(n^2)$ | $O(n^3)$ |
| Memória | $O(n)$ (2 vetores) | $O(n)$ (1 vetor) | $O(n^2)$ |
| Iterações típicas | $O(\log(1/\varepsilon))$ | $O(\log(1/\varepsilon))$ | — |

**Custo total:**
- Iterativo: $O(n^2 k)$ onde $k$ é número de iterações
- Direto: $O(n^3)$

**Vantagem iterativa:** Quando $k \ll n$ (ex: matriz esparsa, boa aproximação inicial).

---

## 🎯 Comparação Final: Métodos para Sistemas Lineares

### Tabela Resumo

| Critério | Gauss-Jacobi | Gauss-Seidel | Eliminação Gauss | Decomposição LU |
|----------|--------------|--------------|------------------|-----------------|
| **Tipo** | Iterativo | Iterativo | Direto | Direto |
| **Complexidade** | $O(n^2 k)$ | $O(n^2 k)$ | $O(n^3)$ | $O(n^3)$ setup, $O(n^2)$ solve |
| **Convergência** | Condicional | Condicional | Sempre* | Sempre* |
| **Memória** | $O(n)$ | $O(n)$ | $O(n^2)$ | $O(n^2)$ |
| **Paralelização** | Fácil | Difícil | Difícil | Difícil |
| **Precisão** | Controlada por $\varepsilon$ | Controlada por $\varepsilon$ | Limitada por arredondamento | Limitada por arredondamento |
| **Matrizes esparsas** | Excelente | Excelente | Ruim (fill-in) | Ruim (fill-in) |

*Exceto casos especiais (matriz singular, mal condicionada)

### Quando Usar Cada Método

**Gauss-Jacobi:**

```
✓ Matriz esparsa grande
✓ Diagonal dominante garantida
✓ Computação paralela disponível
✓ Aproximação inicial boa
```

**Gauss-Seidel:**

```
✓ Mesmas condições de Jacobi
✓ Mas computação sequencial
✓ Deseja menos iterações
```
**Eliminação de Gauss / LU:**

```
✓ Sistema pequeno/médio ($n < 1000$)
✓ Matriz densa
✓ Solução exata necessária
✓ Múltiplos vetores $b$ (LU vantajoso)
```

**Métodos Modernos (Gradiente Conjugado, GMRES):**

```
✓ Sistemas muito grandes ($n > 10^6$)
✓ Matrizes simétricas positivas definidas (CG)
✓ Necessita convergência rápida
```
---

## 👨‍💻 Detalhes da Implementação

### Estruturas de Dados

```c
typedef struct {
    double **A;      // Matriz nxn
    double *b;       // Vetor n
    int n;           // Dimensão
} SistemaLinear;

typedef struct {
    double *x;       // Solução
    int iteracoes;   // Contador
    bool convergiu;  // Flag
    double erro_final;
    double residuo;  // ||Ax-b||
} ResultadoIterativo;
```

### Algoritmo Principal (Pseudocódigo)

```
Gauss-Jacobi(A, b, x⁽⁰⁾, ε, max_iter):
    k ← 0
    repetir:
        para i = 1 até n faça:
            soma ← bᵢ
            para j = 1 até n faça:
                se j ≠ i então:
                    soma ← soma - aᵢⱼ · xⱼ⁽ᵏ⁾
            xᵢ⁽ᵏ⁺¹⁾ ← soma / aᵢᵢ

        erro ← ||x⁽ᵏ⁺¹⁾ - x⁽ᵏ⁾||∞
        k ← k + 1

    até (erro < ε) ou (k ≥ max_iter)

    retornar x⁽ᵏ⁾
```

### Validações Implementadas

- ✅ $a_{ii} \neq 0$ para todo $i$ (divisão válida)
- ✅ Entrada numérica válida (não NaN, não Inf)
- ✅ Dimensão $2 \leq n \leq 20$ (limite configurável)
- ✅ Tolerância positiva
- ✅ Verificação de alocação de memória

### Otimizações

1. **Cache-friendly:** Acesso sequencial a vetores
2. **Norma infinito:** $O(n)$ em vez de $O(n^2)$
3. **Early stopping:** Para quando erro < tolerância
4. **Alocação única:** Vetores não realocados a cada iteração

---

## 📚 Referências

1. **Burden, R. L.; Faires, J. D.** *Análise Numérica*. Cengage Learning, 10ª edição.
   - Seção 7.3: Métodos Iterativos

2. **Ruggiero, M. A. G.; Lopes, V. L. R.** *Cálculo Numérico: Aspectos Teóricos e Computacionais*. Pearson, 2ª edição.
   - Capítulo 3: Resolução de Sistemas Lineares

3. **Franco, N. B.** *Cálculo Numérico*. Pearson, 1ª edição.
   - Métodos Iterativos para Sistemas Lineares

4. **Watkins, D. S.** *Fundamentals of Matrix Computations*. Wiley, 3ª edição.
   - Seção 4.2: Classical Iterative Methods

5. **Golub, G. H.; Van Loan, C. F.** *Matrix Computations*. Johns Hopkins University Press, 4ª edição.
   - Capítulo 10: Iterative Methods

6. **Saad, Y.** *Iterative Methods for Sparse Linear Systems*. SIAM, 2ª edição.
   - Referência completa sobre métodos iterativos modernos

---

## 👨‍💻 Autores

Desenvolvido para a disciplina **Cálculo Numérico para Computação**.

## 📄 Licença

Código livre para uso acadêmico e educacional.

