# Método de Interpolação de Lagrange

## 📝 Descrição

O **Método de Interpolação de Lagrange** é uma técnica clássica de análise numérica para construir um polinômio que passa exatamente por um conjunto de pontos dados. É uma das formas mais elegantes e diretas de interpolação polinomial, com aplicações em aproximação de funções, análise de dados e computação científica.

## 🎯 Objetivo

Dado um conjunto de `n` pontos `(x₀, f(x₀)), (x₁, f(x₁)), ..., (xₙ₋₁, f(xₙ₋₁))`, construir um polinômio `P(x)` de grau no máximo `n-1` tal que:

```
P(xᵢ) = f(xᵢ)  para todo i = 0, 1, ..., n-1
```

O polinômio pode então ser usado para **estimar valores** da função em pontos não conhecidos (interpolação).

## 📐 Fundamento Matemático

### Fórmula de Lagrange

O polinômio interpolador é dado por:

$$P(x) = \sum_{i=0}^{n-1} f(x_i) L_i(x)$$

Onde $L_i(x)$ são os **polinômios de Lagrange**:

$$L_i(x) = \prod_{\substack{j=0 \\ j \neq i}}^{n-1} \frac{x - x_j}{x_i - x_j}$$

### Propriedades dos Polinômios de Lagrange

1. **$L_i(x_i) = 1$**: Cada polinômio vale 1 no seu próprio ponto
2. **$L_i(x_j) = 0$ para $j \neq i$**: Vale zero nos outros pontos
3. **Soma das bases é 1**: $\sum_{i=0}^{n-1} L_i(x) = 1$

### Exemplo com 3 Pontos

Para pontos $(x_0, f_0)$, $(x_1, f_1)$, $(x_2, f_2)$:

$$P(x) = f_0 \cdot \frac{(x-x_1)(x-x_2)}{(x_0-x_1)(x_0-x_2)} + f_1 \cdot \frac{(x-x_0)(x-x_2)}{(x_1-x_0)(x_1-x_2)} + f_2 \cdot \frac{(x-x_0)(x-x_1)}{(x_2-x_0)(x_2-x_1)}$$

## 🔧 Como Usar

### Compilação

```bash
gcc -Wall lagrange.c -o lagrange -lm
```

### Execução

```bash
./lagrange
```

### Entrada de Dados

O programa oferece **duas formas de entrada**:

#### Opção 1: Entrada Manual

```
Escolha a forma de entrada dos dados:
1 - Entrada manual
2 - Leitura de arquivo
Opção: 1

Digite o número de pontos (máximo 10): 3
Digite os pontos (x, f(x)):
Ponto 1 - x[0]: -1
Ponto 1 - f(x[0]): 15
Ponto 2 - x[1]: 0
Ponto 2 - f(x[1]): 8
Ponto 3 - x[2]: 3
Ponto 3 - f(x[2]): -1

Digite o valor de x para interpolação: 1
```

#### Opção 2: Leitura de Arquivo

Crie um arquivo de entrada (ex: `dados.txt`):

```
3
-1 15
0 8
3 -1
```

**Formato:**

- Primeira linha: número de pontos
- Linhas seguintes: pares `x  f(x)`

**Execução:**

```
Escolha a forma de entrada dos dados:
1 - Entrada manual
2 - Leitura de arquivo
Opção: 2
Digite o nome do arquivo: dados.txt

Digite o valor de x para interpolação: 1
```

## 📊 Exemplos Práticos

### Exemplo 1: Interpolação Linear (2 pontos)

**Dados:**

```
x:  [0, 2]
f(x): [1, 5]
```

**Encontrar:** P(1)

**Solução:**

```
P(x) = 1 × (x-2)/(0-2) + 5 × (x-0)/(2-0)
P(x) = -0.5(x-2) + 2.5x
P(x) = -0.5x + 1 + 2.5x = 2x + 1

P(1) = 2(1) + 1 = 3
```

---

### Exemplo 2: Parábola (3 pontos)

**Dados:**

```
x:  [0, 1, 2]
f(x): [1, 2, 5]
```

**Encontrar:** P(1.5)

**Entrada no programa:**

```
3
0 1
1 2
2 5
1.5
```

**Resultado esperado:** P(1.5) ≈ 3.25

---

### Exemplo 3: Aproximar sen(x)

**Dados:**

```
x:  [0, π/6, π/4, π/3, π/2]
f(x): [0, 0.5, 0.707, 0.866, 1.0]
```

Use para estimar sen(π/5) ≈ sen(0.628)

---

### Exemplo 4: Tabela de Valores Experimentais

**Problema:** Temperatura medida em diferentes horários

```
Hora (h):    [8, 10, 12, 14, 16]
Temp (°C):   [18, 22, 28, 26, 21]
```

**Objetivo:** Estimar temperatura às 11h

**Entrada:**

```
5
8 18
10 22
12 28
14 26
16 21
11
```

---

### Exemplo 5: Aproximar e^x

**Dados:**

```
x:    [0, 0.5, 1.0, 1.5, 2.0]
e^x:  [1, 1.649, 2.718, 4.482, 7.389]
```

**Objetivo:** Estimar e^1.2

## ⚙️ Características do Programa

### Funcionalidades Principais

✅ **Entrada flexível**: Manual ou por arquivo  
✅ **Validação automática**: Verifica se x está no intervalo dos dados  
✅ **Exibição do polinômio**: Mostra a fórmula de Lagrange  
✅ **Cálculo detalhado**: Mostra cada termo Lᵢ(x) separadamente  
✅ **Suporta até 10 pontos**: Adequado para a maioria dos casos  
✅ **Estrutura modular**: Código organizado em funções  
✅ **Avisos informativos**: Alerta sobre extrapolação  

### Funções Implementadas

| Função | Descrição |
|--------|-----------|
| `lagrange_interpolacao()` | Calcula P(x) usando método de Lagrange |
| `mostrar_polinomio_lagrange()` | Exibe fórmula do polinômio |
| `verificar_intervalo()` | Valida se x está no intervalo |
| `entrada_manual()` | Entrada interativa de dados |
| `entrada_arquivo()` | Lê dados de arquivo texto |

### Estrutura de Dados

```c
typedef struct {
    double x[MAX_PONTOS];    // Valores de x
    double fx[MAX_PONTOS];   // Valores de f(x)
    int n;                   // Número de pontos
} Pontos;
```

## ✅ Vantagens do Método

- **Simples e elegante**: Fórmula direta e intuitiva
- **Não requer sistemas lineares**: Diferente de outros métodos
- **Flexível**: Funciona com qualquer conjunto de pontos distintos
- **Único**: Existe um único polinômio de grau n-1 que interpola n pontos
- **Exato nos pontos dados**: P(xᵢ) = f(xᵢ) sempre

## ⚠️ Desvantagens e Limitações

### 1. **Fenômeno de Runge**

- Para muitos pontos (n > 10), o polinômio pode **oscilar** muito
- Especialmente problemático com pontos equiespaçados
- **Solução**: Use splines ou pontos de Chebyshev

### 2. **Custo Computacional**

- Complexidade **O(n²)** para calcular P(x)
- Para múltiplas avaliações, considere a Forma de Newton
- **Alternativa**: Diferenças divididas (mais eficiente)

### 3. **Instabilidade Numérica**

- Diferenças muito pequenas no denominador causam erros
- Sensível a erros de arredondamento
- **Cuidado**: Evite pontos muito próximos

### 4. **Extrapolação Perigosa**

- Fora do intervalo [min(x), max(x)], pode divergir rapidamente
- O programa **avisa** mas não impede
- **Regra**: Interpole, não extrapole!

## 🔍 Quando Usar Lagrange

### ✅ Use quando

- Você tem **poucos pontos** (n ≤ 10)
- Precisa calcular P(x) para **poucos valores**
- Quer uma **fórmula explícita** do polinômio
- Os pontos são **bem espaçados**

### ❌ Evite quando

- Você tem **muitos pontos** (n > 10) → use splines
- Precisa avaliar P(x) **muitas vezes** → use Newton
- Quer **adicionar pontos** depois → Newton é melhor
- Precisa de **estabilidade numérica** máxima

## 📈 Comparação com Outros Métodos

| Aspecto | Lagrange | Newton | Splines |
|---------|----------|--------|---------|
| **Complexidade** | O(n²) | O(n²) setup, O(n) eval | O(n) |
| **Forma** | Direta | Incremental | Polinômios locais |
| **Adicionar pontos** | Recalcula tudo | Simples | Simples |
| **Estabilidade (n grande)** | Ruim | Ruim | Boa |
| **Continuidade** | C^∞ | C^∞ | Configurável |
| **Uso típico** | Didático | Prático | Produção |

## 💡 Dicas para Melhor Uso

### 1. **Escolha de Pontos**

```
✓ Prefira pontos próximos ao valor de interesse
✓ Use pontos distribuídos (não todos à esquerda/direita)
✓ Evite pontos muito próximos (causa instabilidade)
```

### 2. **Número de Pontos**

```
• 2 pontos → Reta (interpolação linear)
• 3 pontos → Parábola (quadrática)
• 4 pontos → Cúbica
• n pontos → Polinômio grau n-1

Recomendação: 3 a 5 pontos na maioria dos casos
```

### 3. **Verificação de Resultados**

```c
// Sempre verifique nos pontos originais
for (int i = 0; i < n; i++) {
    double P_xi = lagrange_interpolacao(&pontos, pontos.x[i]);
    // Deve ser ≈ pontos.fx[i]
}
```

### 4. **Tratamento de Erros**

```
• Verifique se x está no intervalo (programa já faz)
• Compare com valor real se disponível
• Teste com pontos conhecidos primeiro
```

## 🧪 Teste de Validação

Para verificar se o programa funciona:

**Teste 1: Função linear f(x) = 2x + 1**

```
Pontos: (0, 1), (1, 3)
Testar: P(0.5) = 2(0.5) + 1 = 2 ✓
```

**Teste 2: Função quadrática f(x) = x²**

```
Pontos: (0, 0), (1, 1), (2, 4)
Testar: P(1.5) = (1.5)² = 2.25 ✓
```

## 📚 Aplicações Reais

### 1. **Processamento de Imagens**

- Redimensionamento (upscaling/downscaling)
- Interpolação de pixels

### 2. **Animação Computacional**

- Interpolação de keyframes
- Suavização de movimentos

### 3. **Engenharia**

- Aproximação de funções experimentais
- Análise de dados de sensores

### 4. **Física e Astronomia**

- Cálculo de órbitas planetárias
- Interpolação de dados experimentais

### 5. **Economia e Finanças**

- Estimação de valores entre dados históricos
- Previsão de tendências

## 🎓 Conceitos Importantes

### Teorema da Existência e Unicidade

Dados n pontos com valores xᵢ **distintos**, existe um **único** polinômio de grau ≤ n-1 que interpola todos os pontos.

### Erro de Interpolação

O erro entre f(x) e P(x) é dado por:

$$E(x) = f(x) - P(x) = \frac{f^{(n)}(\xi)}{n!} \prod_{i=0}^{n-1}(x - x_i)$$

onde ξ está no intervalo dos pontos.

**Interpretação:**

- O erro depende da **n-ésima derivada** de f
- Maior erro ocorre **longe dos pontos** interpolados
- Erro é zero **nos pontos de interpolação**

## 🔗 Métodos Relacionados

- **Diferenças Divididas de Newton**: Mais eficiente para múltiplas avaliações
- **Splines Cúbicos**: Melhor para muitos pontos
- **Interpolação de Hermite**: Inclui derivadas
- **Aproximação por Mínimos Quadrados**: Quando há mais pontos que grau

---

## 📚 Referências

- **Burden, R. L., & Faires, J. D.** - *Análise Numérica*
- **Ruggiero, M. A. G., & Lopes, V. L. R.** - *Cálculo Numérico: Aspectos Teóricos e Computacionais*
- **Chapra, S. C., & Canale, R. P.** - *Métodos Numéricos para Engenharia*
- **Conte, S. D., & de Boor, C.** - *Elementary Numerical Analysis*

---

## 👨‍💻 Autor

Desenvolvido para a disciplina **Cálculo Numérico para Computação**.

## 📄 Licença

Código livre para uso acadêmico e educacional.