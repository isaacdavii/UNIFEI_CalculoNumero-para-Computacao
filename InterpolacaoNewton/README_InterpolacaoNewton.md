# Método de Interpolação de Newton (Diferenças Divididas)

## 📝 Descrição

O **Método de Interpolação de Newton** é uma técnica elegante e eficiente de análise numérica que utiliza **diferenças divididas** para construir polinômios interpoladores. É especialmente vantajoso quando se deseja adicionar novos pontos ou avaliar o polinômio múltiplas vezes, pois permite construção incremental.

## 🎯 Objetivo

Dado um conjunto de `n` pontos `(x₀, f(x₀)), (x₁, f(x₁)), ..., (xₙ₋₁, f(xₙ₋₁))`, construir um polinômio `Pₙ₋₁(x)` de grau no máximo `n-1` que passa por todos os pontos. O método permite:

- ✅ **Construção incremental** do polinômio
- ✅ **Fácil adição** de novos pontos
- ✅ **Avaliação eficiente** (complexidade O(n) após construção)
- ✅ **Escolha do grau** do polinômio desejado

## 📐 Fundamento Matemático

### Fórmula de Newton (Diferenças Divididas)

O polinômio interpolador na forma de Newton é dado por:

$$P_n(x) = f[x_0]$$ + $$f[x_0,x_1]$$(x-x₀) + $$f[x_0,x_1,x_2]$$(x-x₀)(x-x₁) + ...

Ou de forma mais compacta:

$$P_n(x) = \sum_{i=0}^{n-1} f[x_0, x_1, \ldots, x_i] \prod_{j=0}^{i-1}(x - x_j)$$

### Diferenças Divididas

As diferenças divididas são calculadas recursivamente:

**Ordem 0 (valores da função):**
$$f[x_i] = f(x_i)$$

**Ordem 1:**
$$f[x_i, x_{i+1}] = \frac{f[x_{i+1}] - f[x_i]}{x_{i+1} - x_i}$$

**Ordem k:**
$$f[x_i, x_{i+1}, \ldots, x_{i+k}] = \frac{f[x_{i+1}, \ldots, x_{i+k}] - f[x_i, \ldots, x_{i+k-1}]}{x_{i+k} - x_i}$$

### Tabela de Diferenças Divididas

Para pontos `x₀, x₁, x₂, x₃`:

```
i    xᵢ    f[xᵢ]    f[xᵢ,xᵢ₊₁]    f[xᵢ,xᵢ₊₁,xᵢ₊₂]    f[xᵢ,xᵢ₊₁,xᵢ₊₂,xᵢ₊₃]
─────────────────────────────────────────────────────────────────────────────
0    x₀    f[x₀]
              ↘
1    x₁    f[x₁] → f[x₀,x₁]
              ↘         ↘
2    x₂    f[x₂] → f[x₁,x₂] → f[x₀,x₁,x₂]
              ↘         ↘            ↘
3    x₃    f[x₃] → f[x₂,x₃] → f[x₁,x₂,x₃] → f[x₀,x₁,x₂,x₃]
```

**Coeficientes do polinômio:** primeira linha e diagonal principal!

### Exemplo com 3 Pontos

**Dados:** (0, 1), (1, 3), (2, 9)

**Cálculo das diferenças divididas:**

```
i    xᵢ    f[xᵢ]    f[xᵢ,xᵢ₊₁]        f[xᵢ,xᵢ₊₁,xᵢ₊₂]
─────────────────────────────────────────────────────
0    0     1
                   (3-1)/(1-0) = 2
1    1     3                            (4-2)/(2-0) = 1
                   (9-3)/(2-1) = 6
2    2     9
```

**Polinômio:**
```
P(x) = 1 + 2(x-0) + 1(x-0)(x-1)
P(x) = 1 + 2x + (x² - x)
P(x) = x² + x + 1
```

## 🔧 Como Usar

### Compilação

```bash
gcc -Wall InterpolacaoNewton.c -o newton_interpolation -lm
```

### Execução

```bash
./newton_interpolation
```

### Entrada de Dados

O programa solicita:

1. **Número de pontos** (máximo 10)
2. **Pares (x, f(x))** para cada ponto
3. **Grau do polinômio** desejado (deve ser < número de pontos)
4. **Valor de x** para interpolação

#### Exemplo de Execução

```
Digite a quantidade de pontos: 4
Digite os pontos (x e f(x)):
0 1
1 3
2 9
3 19

Digite o grau do polinômio desejado: 3
Digite o valor de x para interpolação: 1.5

Pn(x) = 1.000 + 2.000(x - 0.000) + 1.000(x - 0.000)(x - 1.000) + 0.333(x - 0.000)(x - 1.000)(x - 2.000)
O valor interpolado de f(1.500) é: 5.750
```

### Formato de Arquivo de Entrada (Opcional)

Crie um arquivo (ex: `input_exercicio4.txt`):

```
4
0 1
1 3
2 9
3 19
3
1.5
```

**Formato:**
- Linha 1: Número de pontos
- Linhas 2 a n+1: Pares `x f(x)`
- Linha n+2: Grau do polinômio
- Linha n+3: Valor de x para interpolação

**Execução com arquivo:**
```bash
./newton_interpolation < input_exercicio4.txt
```

## 📊 Exemplos Práticos

### Exemplo 1: Interpolação Linear (2 pontos)

**Dados:** (0, 2), (3, 8)

**Entrada:**
```
2
0 2
3 8
1
1.5
```

**Tabela de diferenças:**
```
i    xᵢ    f[xᵢ]    f[xᵢ,xᵢ₊₁]
─────────────────────────────
0    0     2        2
1    3     8
```

**Polinômio:** P(x) = 2 + 2(x - 0) = 2 + 2x

**Resultado:** f(1.5) = 2 + 2(1.5) = 5

---

### Exemplo 2: Parábola (3 pontos)

**Dados:** (1, 1), (2, 4), (3, 9)

**Entrada:**
```
3
1 1
2 4
3 9
2
2.5
```

**Tabela de diferenças:**
```
i    xᵢ    f[xᵢ]    f[xᵢ,xᵢ₊₁]    f[xᵢ,xᵢ₊₁,xᵢ₊₂]
────────────────────────────────────────────────
0    1     1        3             1
1    2     4        5
2    3     9
```

**Polinômio:** P(x) = 1 + 3(x-1) + 1(x-1)(x-2)
- Expandindo: P(x) = 1 + 3x - 3 + (x² - 3x + 2) = x²

**Resultado:** f(2.5) = (2.5)² = 6.25

---

### Exemplo 3: Cúbica (4 pontos)

**Dados:** (0, 0), (1, 1), (2, 8), (3, 27)  ← f(x) = x³

**Entrada:**
```
4
0 0
1 1
2 8
3 27
3
1.5
```

**Tabela de diferenças:**
```
i    xᵢ    f[xᵢ]    f[xᵢ,xᵢ₊₁]    f[xᵢ,xᵢ₊₁,xᵢ₊₂]    f[xᵢ,xᵢ₊₁,xᵢ₊₂,xᵢ₊₃]
───────────────────────────────────────────────────────────────────────
0    0     0        1             3                  1
1    1     1        7             6
2    2     8        19
3    3     27
```

**Polinômio:** P(x) = 0 + 1(x-0) + 3(x-0)(x-1) + 1(x-0)(x-1)(x-2)
- Expandindo: P(x) = x³

**Resultado:** f(1.5) = (1.5)³ = 3.375

---

### Exemplo 4: Aproximar sen(x)

**Objetivo:** Calcular sen(0.5) usando pontos conhecidos

**Dados:**
```
x:      [0,    π/6≈0.524,  π/4≈0.785,  π/3≈1.047]
sen(x): [0,    0.5,        0.707,      0.866]
```

**Entrada:**
```
4
0 0
0.524 0.5
0.785 0.707
1.047 0.866
3
0.5
```

**Resultado esperado:** ≈ 0.479 (valor real: sen(0.5) ≈ 0.479)

---

### Exemplo 5: Escolha de Grau (Polinômio Parcial)

**Cenário:** Você tem 5 pontos, mas quer usar apenas polinômio de grau 2

**Dados:** (0,1), (1,2), (2,5), (3,10), (4,17)

**Entrada:**
```
5
0 1
1 2
2 5
3 10
4 17
2              ← Grau 2 (usa apenas 3 primeiros pontos)
2.5
```

**Vantagem:** Evita oscilações de polinômios de alto grau!

## ⚙️ Características do Programa

### Funcionalidades Principais

✅ **Tabela de diferenças divididas**: Cálculo automático  
✅ **Polinômio na forma de Newton**: Exibição clara  
✅ **Interpolação em qualquer ponto**: Avaliação rápida  
✅ **Escolha do grau**: Controle sobre complexidade  
✅ **Suporte a até 10 pontos**: Adequado para aplicações práticas  
✅ **Validação de entrada**: Verifica se grau < número de pontos  
✅ **Código bem comentado**: Fácil compreensão  

### Funções Implementadas

#### 1. `newton_interpolation(float x[], float fx[], int n, float value)`

**Descrição:** Calcula o valor interpolado usando diferenças divididas.

**Parâmetros:**
- `x[]`: Array com valores de x
- `fx[]`: Array com valores de f(x)
- `n`: Número de pontos a usar
- `value`: Ponto onde calcular P(value)

**Algoritmo:**
1. Constrói tabela de diferenças divididas `diff[i][j]`
2. Avalia polinômio usando esquema de Horner modificado
3. Exibe resultado

**Complexidade:**
- Construção: O(n²)
- Avaliação: O(n)

---

#### 2. `print_newton_polynomial(float x[], float fx[], int n)`

**Descrição:** Exibe o polinômio interpolador na forma de Newton.

**Parâmetros:**
- `x[]`: Array com valores de x
- `fx[]`: Array com valores de f(x)
- `n`: Número de pontos a usar

**Saída:**
```
Pn(x) = c₀ + c₁(x-x₀) + c₂(x-x₀)(x-x₁) + ...
```

Onde `cᵢ = f[x₀, x₁, ..., xᵢ]` são as diferenças divididas.

---

### Estrutura de Dados

```c
#define MAX 10

float x[MAX];         // Coordenadas x dos pontos
float fx[MAX];        // Valores f(x) dos pontos
float diff[MAX][MAX]; // Tabela de diferenças divididas
```

**Organização de `diff[i][j]`:**
- `diff[i][0]`: Valores de f(xᵢ) (ordem 0)
- `diff[i][1]`: Diferenças divididas de ordem 1
- `diff[i][j]`: Diferenças divididas de ordem j
- `diff[0][j]`: Coeficientes do polinômio!

## ✅ Vantagens do Método de Newton

### 1. **Construção Incremental**
```
• Adicionar um novo ponto não requer recalcular tudo
• Apenas calcula nova coluna na tabela de diferenças
• Ideal para dados que chegam progressivamente
```

### 2. **Avaliação Eficiente**
```
• Após construir tabela: O(n²)
• Cada avaliação: O(n)
• Melhor que Lagrange para múltiplas avaliações: O(n) vs O(n²)
```

### 3. **Detecção de Erros**
```
• Diferenças divididas de alta ordem devem ser pequenas
• Se f[x₀,...,xₙ] é grande, pode haver erro nos dados
• Útil para identificar outliers
```

### 4. **Controle do Grau**
```
• Programa permite escolher grau do polinômio
• Evita oscilações (Fenômeno de Runge)
• Compromisso entre precisão e suavidade
```

## ⚠️ Desvantagens e Cuidados

### 1. **Pontos Devem Ser Distintos**
```c
// ERRO: Pontos repetidos causam divisão por zero
x[] = {1.0, 1.0, 2.0};  // ❌ x[0] == x[1]
// Denominator: x[1] - x[0] = 0
```

### 2. **Fenômeno de Runge (Alto Grau)**
```
• Polinômios de grau alto (n > 10) oscilam muito
• Especialmente com pontos equiespaçados
• Solução: Limite o grau ou use splines
```

### 3. **Extrapolação Perigosa**
```
• Fora do intervalo [min(x), max(x)], pode divergir
• Programa não impede, mas cuidado!
• Regra: Interpole, não extrapole
```

### 4. **Erros de Arredondamento**
```
• Cálculo de diferenças pode amplificar erros
• Subtração de números próximos é perigosa
• Use double em vez de float para maior precisão
```

## 📊 Comparação: Newton vs Lagrange vs Splines

| Aspecto | Newton | Lagrange | Splines |
|---------|--------|----------|---------|
| **Forma do polinômio** | Incremental | Direta | Local |
| **Construção** | O(n²) | O(n²) | O(n) |
| **Avaliação** | O(n) | O(n²) | O(1) por trecho |
| **Adicionar ponto** | Fácil (1 coluna) | Recalcula tudo | Fácil |
| **Múltiplas avaliações** | Eficiente | Ineficiente | Muito eficiente |
| **Estabilidade (n grande)** | Ruim | Ruim | Boa |
| **Continuidade** | C^∞ | C^∞ | Configurável |
| **Uso típico** | Prático | Didático | Produção |
| **Memória** | O(n²) | O(n) | O(n) |

### Quando Usar Cada Método?

**Use Newton quando:**
- ✅ Precisa avaliar P(x) múltiplas vezes
- ✅ Pode adicionar pontos incrementalmente
- ✅ Quer detectar erros nos dados (diferenças altas)
- ✅ Tem n ≤ 10 pontos

**Use Lagrange quando:**
- ✅ Quer fórmula explícita do polinômio
- ✅ Calcula P(x) poucas vezes
- ✅ Fins didáticos
- ✅ Tem n ≤ 10 pontos

**Use Splines quando:**
- ✅ Tem muitos pontos (n > 10)
- ✅ Quer evitar oscilações
- ✅ Precisa de suavidade controlada
- ✅ Aplicação em produção

## 💡 Dicas para Melhor Uso

### 1. **Verificação de Dados**

Sempre teste nos pontos originais:

```c
printf("\n=== Verificação ===\n");
for (int i = 0; i < n; i++) {
    float resultado = newton_interpolation(x, fx, n, x[i]);
    printf("P(%.3f) = %.3f, esperado: %.3f\n", x[i], resultado, fx[i]);
    // Deve dar resultado ≈ fx[i]
}
```

### 2. **Análise de Diferenças Divididas**

Diferenças divididas muito grandes indicam problemas:

```
Ordem 0: ~1-100
Ordem 1: ~0.1-10
Ordem 2: ~0.01-1
...

Se f[x₀,...,xₙ] >> 1000 → Verifique os dados!
```

### 3. **Escolha do Grau**

```
Dados:          Use grau:
2-3 pontos  →   n-1 (linear/quadrática)
4-6 pontos  →   3-4 (cúbica/quártica)
7-10 pontos →   4-6 (não use todos!)
> 10 pontos →   Considere splines
```

### 4. **Intervalo de Interpolação**

```c
// Sempre verifique o intervalo
float x_min = x[0], x_max = x[0];
for (int i = 1; i < n; i++) {
    if (x[i] < x_min) x_min = x[i];
    if (x[i] > x_max) x_max = x[i];
}

if (value < x_min || value > x_max) {
    printf("AVISO: Extrapolação! Resultado pode ser impreciso.\n");
}
```

### 5. **Formato de Saída**

Para trabalhos acadêmicos, exporte os resultados:

```c
FILE *fp = fopen("resultados.txt", "w");
fprintf(fp, "x = %.4f, P(x) = %.6f\n", value, resultado);
fclose(fp);
```

## 🧪 Testes de Validação

### Teste 1: Função Linear

**f(x) = 3x - 2**

```
Pontos: (0, -2), (2, 4)
Testar: P(1) = 3(1) - 2 = 1 ✓
```

### Teste 2: Função Quadrática

**f(x) = 2x² + x - 1**

```
Pontos: (0, -1), (1, 2), (2, 9)
Testar: P(1.5) = 2(1.5)² + 1.5 - 1 = 5 ✓
```

### Teste 3: Função Cúbica

**f(x) = x³ - 2x + 1**

```
Pontos: (0, 1), (1, 0), (2, 5), (3, 22)
Testar: P(2.5) = (2.5)³ - 2(2.5) + 1 = 11.625 ✓
```

### Teste 4: Erro de Grau

```
Entrada: 3 pontos, grau = 3
Esperado: Mensagem de erro ✓
```

## 📚 Aplicações Reais

### 1. **Astronomia**
- Predição de posições planetárias
- Cálculo de órbitas

### 2. **Engenharia Civil**
- Perfil de terrenos
- Interpolação de cotas topográficas

### 3. **Processamento de Sinais**
- Reconstrução de sinais amostrados
- Upsampling de áudio

### 4. **Computação Gráfica**
- Interpolação de cores (gradientes)
- Animação de curvas

### 5. **Análise de Dados**
- Preenchimento de dados faltantes
- Suavização de séries temporais

## 🎓 Conceitos Matemáticos Importantes

### Teorema da Unicidade

Dados n pontos com valores xᵢ **distintos**, existe um **único** polinômio de grau ≤ n-1 que interpola todos os pontos.

**Consequência:** Newton e Lagrange produzem o **mesmo polinômio**, apenas em formas diferentes!

### Erro de Interpolação

O erro entre f(x) e Pₙ(x) é:

$$E_n(x) = f(x) - P_n(x) = \frac{f^{(n)}(\xi)}{n!} \prod_{i=0}^{n-1}(x - x_i)$$

onde ξ ∈ [min(xᵢ), max(xᵢ)].

**Interpretação:**
- Erro depende da n-ésima derivada de f
- Erro é zero nos pontos de interpolação
- Erro cresce longe dos pontos

### Relação com Séries de Taylor

Newton pode ser visto como generalização de Taylor:

```
Taylor (ponto único, derivadas):
P(x) = f(x₀) + f'(x₀)(x-x₀) + f''(x₀)(x-x₀)²/2! + ...

Newton (múltiplos pontos, diferenças):
P(x) = f[x₀] + f[x₀,x₁](x-x₀) + f[x₀,x₁,x₂](x-x₀)(x-x₁) + ...
```

**Conexão:** Quando xᵢ → x₀, diferenças divididas → derivadas!

## 📈 Exercícios Propostos

### Exercício 1: Parábola Simples

**Dados:** (0, 0), (1, 1), (2, 4)

**Tarefas:**
- a) Construa a tabela de diferenças divididas manualmente
- b) Escreva o polinômio na forma de Newton
- c) Calcule P(1.5) manualmente
- d) Verifique com o programa

---

### Exercício 2: Aproximar e^x

**Dados:** (0, 1), (0.5, 1.649), (1.0, 2.718), (1.5, 4.482)

**Tarefas:**
- a) Calcule e^0.75 usando polinômio de grau 3
- b) Compare com valor real (e^0.75 ≈ 2.117)
- c) Calcule o erro relativo

---

### Exercício 3: Análise de Grau

**Dados:** (0, 1), (1, 2), (2, 5), (3, 10), (4, 17), (5, 26)

**Tarefas:**
- a) Use grau 2 para calcular P(2.5)
- b) Use grau 5 para calcular P(2.5)
- c) Compare os resultados
- d) Qual parece mais confiável? Por quê?

---

### Exercício 4: Detecção de Erro

**Dados com erro:** (0, 1), (1, 3), (2, 5), (3, 100)  ← outlier!

**Tarefas:**
- a) Construa a tabela de diferenças divididas
- b) Identifique onde o erro aparece
- c) Remova o ponto suspeito e recalcule

---

### Exercício 5: Comparação Newton vs Lagrange

**Dados:** (1, 2), (2, 5), (3, 10)

**Tarefas:**
- a) Calcule P(2.5) usando Newton
- b) Calcule P(2.5) usando Lagrange (código do EXE06)
- c) Os resultados são iguais? (Devem ser!)
- d) Expanda ambos os polinômios na forma padrão (ax² + bx + c)

## 🔗 Métodos Relacionados

### Diferenças Finitas

Caso especial quando pontos são **equiespaçados** (Δx = constante):

```
Pontos: x₀, x₀+h, x₀+2h, ...
Permite fórmulas mais simples:
- Forward Newton
- Backward Newton
```

### Interpolação de Hermite

Extensão que usa também **derivadas**:

```
Dados: (xᵢ, f(xᵢ), f'(xᵢ))
Polinômio de grau 2n-1 para n pontos
```

### Splines Cúbicos

Alternativa para muitos pontos:

```
Polinômios cúbicos por trecho
Continuidade C² (derivadas até 2ª ordem)
Evita oscilações de polinômios de alto grau
```

---

## 📚 Referências

- **Burden, R. L., & Faires, J. D.** - *Numerical Analysis* (10th ed.)
- **Ruggiero, M. A. G., & Lopes, V. L. R.** - *Cálculo Numérico: Aspectos Teóricos e Computacionais*
- **Chapra, S. C., & Canale, R. P.** - *Numerical Methods for Engineers*
- **Conte, S. D., & de Boor, C.** - *Elementary Numerical Analysis: An Algorithmic Approach*
- **Press, W. H., et al.** - *Numerical Recipes: The Art of Scientific Computing*

---

## 👨‍💻 Autor

Desenvolvido para a disciplina **Cálculo Numérico para Computação**.

## 📄 Licença

Código livre para uso acadêmico e educacional.
