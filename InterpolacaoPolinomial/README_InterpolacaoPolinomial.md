# Método de Interpolação Polinomial (Sistema Linear)

## 📝 Descrição

O **Método de Interpolação Polinomial por Sistema Linear** (também conhecido como **Método de Vandermonde**) é uma abordagem alternativa para encontrar o polinômio interpolador através da resolução de um sistema de equações lineares. Diferente dos métodos de Lagrange e Newton, este método encontra diretamente os coeficientes do polinômio na forma **canônica** $P(x) = a_0 + a_1x + a_2x^2 + ... + a_{n-1}x^{n-1}$.

## 🎯 Objetivo

Dado um conjunto de `n` pontos `(x₀, y₀), (x₁, y₁), ..., (xₙ₋₁, yₙ₋₁)`, encontrar os coeficientes `a₀, a₁, ..., aₙ₋₁` do polinômio interpolador:

```
P(x) = a₀ + a₁x + a₂x² + ... + aₙ₋₁xⁿ⁻¹
```

tal que `P(xᵢ) = yᵢ` para todo `i = 0, 1, ..., n-1`.

## 📐 Fundamento Matemático

### Montagem do Sistema Linear

Para cada ponto `(xᵢ, yᵢ)`, temos uma equação:

```
a₀ + a₁xᵢ + a₂xᵢ² + ... + aₙ₋₁xᵢⁿ⁻¹ = yᵢ
```

Com `n` pontos, formamos um sistema de `n` equações lineares com `n` incógnitas.

### Matriz de Vandermonde

O sistema pode ser escrito na forma matricial **Ax = b**:

```
┌                              ┐  ┌      ┐   ┌      ┐
│  1   x₀   x₀²  ...  x₀ⁿ⁻¹    │  │  a₀  │   │  y₀  │
│  1   x₁   x₁²  ...  x₁ⁿ⁻¹    │  │  a₁  │   │  y₁  │
│  1   x₂   x₂²  ...  x₂ⁿ⁻¹    │  │  a₂  │ = │  y₂  │
│  ⋮    ⋮    ⋮    ⋱    ⋮         │  │  ⋮   │   │   ⋮   │
│  1   xₙ₋₁ xₙ₋₁² ... xₙ₋₁ⁿ⁻¹  │  │ aₙ₋₁ │   │ yₙ₋₁ │
└                              ┘  └      ┘   └      ┘
```

Esta matriz é chamada de **Matriz de Vandermonde**.

### Exemplo com 3 Pontos

**Dados:** (0, 1), (1, 3), (2, 7)

**Queremos:** P(x) = a₀ + a₁x + a₂x²

**Sistema:**

```
a₀ + a₁(0) + a₂(0)² = 1  →  a₀           = 1
a₀ + a₁(1) + a₂(1)² = 3  →  a₀ + a₁ + a₂ = 3
a₀ + a₁(2) + a₂(2)² = 7  →  a₀ + 2a₁ + 4a₂ = 7
```

**Matriz aumentada:**

```
┌           |   ┐
│ 1  0  0   | 1 │
│ 1  1  1   | 3 │
│ 1  2  4   | 7 │
└           |   ┘
```

**Solução:** a₀ = 1, a₁ = 1, a₂ = 1

**Polinômio:** P(x) = 1 + x + x²

## 🔧 Como Usar

### Compilação

```bash
gcc -Wall InterpolacaoPolinomial.c -o interpol -lm
```

### Execução

```bash
./interpol
```

### Entrada de Dados

O programa oferece **duas formas de entrada**:

#### Opção 1: Entrada Manual

```
Escolha a forma de entrada dos dados:
1 - Entrada manual
2 - Leitura de arquivo
Opção: 1

Digite o número de pontos (2 a 10): 3
Digite os pontos (x, y):
Ponto 1 - x: 0
Ponto 1 - y: 1
Ponto 2 - x: 1
Ponto 2 - y: 3
Ponto 3 - x: 2
Ponto 3 - y: 7

Digite o valor de x para calcular P(x): 1.5
```

#### Opção 2: Leitura de Arquivo

Crie um arquivo de entrada (ex: `pontos.txt`):

```
3
0 1
1 3
2 7
```

**Formato:**

- Primeira linha: número de pontos
- Linhas seguintes: pares `x  y`

**Execução:**

```
Opção: 2
Digite o nome do arquivo: pontos.txt
Digite o valor de x para calcular P(x): 1.5
```

## 📊 Exemplos Práticos

### Exemplo 1: Parábola Simples

**Dados:**

```
Pontos: (0, 0), (1, 1), (2, 4)
Função real: f(x) = x²
```

**Entrada:**

```
3
0 0
1 1
2 4
```

**Sistema:**

```
a₀           = 0
a₀ + a₁ + a₂ = 1
a₀ + 2a₁ + 4a₂ = 4
```

**Solução:** a₀ = 0, a₁ = 0, a₂ = 1

**Polinômio:** P(x) = x²

**Teste:** P(1.5) = (1.5)² = 2.25 ✓

---

### Exemplo 2: Função Cúbica

**Dados:**

```
Pontos: (0, 0), (1, 1), (2, 8), (3, 27)
Função real: f(x) = x³
```

**Entrada:**

```
4
0 0
1 1
2 8
3 27
```

**Sistema de 4 equações:**

```
a₀                   = 0
a₀ + a₁ + a₂ + a₃    = 1
a₀ + 2a₁ + 4a₂ + 8a₃ = 8
a₀ + 3a₁ + 9a₂ + 27a₃ = 27
```

**Resultado esperado:** P(x) = x³

---

### Exemplo 3: Dados Experimentais

**Problema:** Temperatura vs. Tempo

```
Tempo (h):  [0, 2, 4, 6]
Temp (°C):  [20, 25, 28, 27]
```

**Entrada:**

```
4
0 20
2 25
4 28
6 27
```

**Objetivo:** Estimar temperatura às 3 horas → P(3)

**Resultado esperado:** Aproximadamente 27.125°C

---

### Exemplo 4: Função Linear

**Dados:**

```
Pontos: (1, 3), (3, 7)
Função real: f(x) = 2x + 1
```

**Sistema:**

```
a₀ + a₁(1) = 3  →  a₀ + a₁ = 3
a₀ + a₁(3) = 7  →  a₀ + 3a₁ = 7
```

**Solução:** a₀ = 1, a₁ = 2

**Polinômio:** P(x) = 1 + 2x

---

### Exemplo 5: Aproximar e^x

**Dados:**

```
x:    [0, 1, 2]
e^x:  [1, 2.718, 7.389]
```

**Entrada:**

```
3
0 1
1 2.718
2 7.389
```

**Objetivo:** Estimar e^0.5 usando P(0.5)

**Nota:** Como e^x não é polinomial, haverá erro de aproximação.

## ⚙️ Características do Programa

### Funcionalidades Implementadas

✅ **Entrada flexível**: Manual ou por arquivo  
✅ **Resolução robusta**: Eliminação de Gauss com pivoteamento parcial  
✅ **Verificação automática**: Testa se P(xᵢ) = yᵢ  
✅ **Avisos de extrapolação**: Alerta quando x está fora do intervalo  
✅ **Exibição detalhada**: Mostra todas as etapas do processo  
✅ **Avaliação múltipla**: Permite calcular P(x) várias vezes  
✅ **Tratamento de erros**: Detecta sistemas singulares  
✅ **Precisão numérica**: Usa double (64 bits)  

### Etapas do Algoritmo

1. **Entrada de dados**: Lê os pontos (xᵢ, yᵢ)
2. **Construção da matriz**: Monta a matriz de Vandermonde
3. **Escalonamento**: Aplica eliminação de Gauss
4. **Substituição retroativa**: Encontra os coeficientes aᵢ
5. **Exibição do polinômio**: Mostra P(x) na forma canônica
6. **Verificação**: Testa se P(xᵢ) = yᵢ
7. **Avaliação**: Calcula P(x) para valores desejados

### Estruturas de Dados

```c
typedef struct {
    double x[MAX_PONTOS];    // Valores de x
    double y[MAX_PONTOS];    // Valores de y
    int n;                   // Número de pontos
} Pontos;

typedef struct {
    double coef[MAX_PONTOS]; // Coeficientes a₀, a₁, ..., aₙ₋₁
    int grau;                // Grau do polinômio
} Polinomio;
```

## 📈 Algoritmo de Eliminação de Gauss

### Etapa 1: Escalonamento (Forward Elimination)

Transforma a matriz em forma triangular superior:

```
┌           |   ┐     ┌           |   ┐
│ 1  2  1   | 4 │     │ 1  2  1   | 4 │
│ 2  1  3   | 7 │  →  │ 0 -3  1   |-1 │
│ 3  1  2   | 8 │     │ 0  0  k   | m │
└           |   ┘     └           |   ┘
```

**Para cada coluna k:**

1. Escolhe o pivô (com pivoteamento se necessário)
2. Para cada linha i abaixo do pivô:
   - Calcula fator: m = a[i][k] / a[k][k]
   - Faz: linha[i] = linha[i] - m × linha[k]

### Etapa 2: Substituição Retroativa (Back Substitution)

Resolve o sistema de trás para frente:

```
aₙ₋₁ = bₙ₋₁ / aₙ₋₁,ₙ₋₁

Para i = n-2 até 0:
    aᵢ = (bᵢ - Σ(aᵢⱼ × aⱼ)) / aᵢᵢ
         j=i+1 até n-1
```

### Pivoteamento Parcial

Se o pivô a[k][k] ≈ 0:

1. Busca a linha com maior valor absoluto em a[i][k] (i > k)
2. Troca a linha k com essa linha
3. Evita divisões por números muito pequenos (instabilidade numérica)

## ✅ Vantagens

1. **Forma canônica direta**: Obtém coeficientes de a₀ + a₁x + a₂x² + ...
2. **Fácil de avaliar**: P(x) é simples de calcular
3. **Único**: Sempre existe uma solução única (se pontos distintos)
4. **Intuitivo**: Conceito simples de sistema linear
5. **Extensível**: Pode adicionar outras formas de polinômio

## ⚠️ Desvantagens e Limitações

### 1. **Má Condicionamento Numérico**

A matriz de Vandermonde é **notoriamente mal condicionada**:

```
Número de condição cresce exponencialmente com n
Para n = 10: cond(A) ≈ 10¹²
Para n = 20: cond(A) ≈ 10²⁴
```

**Consequência:** Erros de arredondamento são amplificados.

**Solução:** Use métodos de Lagrange ou Newton para n > 5.

### 2. **Custo Computacional**

- **Construção da matriz:** O(n²)
- **Eliminação de Gauss:** O(n³)
- **Total:** O(n³)

**Comparação:**

- Lagrange: O(n²) por avaliação
- Newton: O(n²) setup, O(n) por avaliação

### 3. **Sensibilidade a Pontos**

Pontos muito próximos ou em escala muito diferente causam problemas:

```
Ruim: x = [0, 0.001, 0.002]  (muito próximos)
Ruim: x = [1, 1000, 1000000]  (escalas diferentes)
```

### 4. **Limite de Pontos**

- Programa limitado a 10 pontos (MAX_PONTOS)
- Para mais pontos, aumentar MAX_PONTOS pode piorar a instabilidade

### 5. **Não Eficiente para Avaliações Repetidas**

Se você precisa avaliar P(x) milhares de vezes:

- Este método: calcula todos os coeficientes uma vez, depois O(n) por avaliação
- Melhor: pré-computar ou usar outra representação

## 🔍 Quando Usar Este Método

### ✅ Use quando

- Você precisa dos **coeficientes explícitos** (a₀, a₁, a₂, ...)
- Quer comparar com forma canônica de polinômios
- Tem **poucos pontos** (n ≤ 5)
- É para **fins didáticos** (entender interpolação)
- Precisa integrar ou derivar o polinômio analiticamente

### ❌ Evite quando

- Você tem **muitos pontos** (n > 10)
- Precisa de **estabilidade numérica máxima**
- Vai **avaliar P(x) muitas vezes** → use Lagrange ou Newton
- Pontos estão em **escalas muito diferentes**
- Precisa **adicionar pontos incrementalmente** → Newton é melhor

## 📊 Comparação de Métodos de Interpolação

| Aspecto | Sistema Linear | Lagrange | Newton | Splines |
|---------|----------------|----------|--------|---------|
| **Forma** | a₀+a₁x+... | Σyᵢ·Lᵢ(x) | a₀+a₁(x-x₀)+... | Polinômios locais |
| **Coeficientes** | Explícitos | Implícitos | Diferenças divididas | Por segmento |
| **Complexidade setup** | O(n³) | O(1) | O(n²) | O(n) |
| **Complexidade eval** | O(n) | O(n²) | O(n) | O(log n + k) |
| **Estabilidade (n grande)** | Muito ruim | Ruim | Ruim | Boa |
| **Adicionar pontos** | Recalcula tudo | Recalcula tudo | Simples | Simples |
| **Uso típico** | Didático | Teórico | Prático | Produção |
| **Máximo recomendado** | n ≤ 5 | n ≤ 10 | n ≤ 15 | Qualquer n |

## 💡 Dicas para Melhor Uso

### 1. **Escala dos Dados**

Se os valores de x são muito grandes ou pequenos, normalize:

```
x_norm = (x - x_min) / (x_max - x_min)
```

Depois desnormalize o resultado.

### 2. **Verificação de Singularidade**

Antes de resolver, verifique se os pontos são distintos:

```c
for (int i = 0; i < n-1; i++) {
    for (int j = i+1; j < n; j++) {
        if (fabs(x[i] - x[j]) < 1e-10) {
            printf("ERRO: Pontos duplicados!\n");
        }
    }
}
```

### 3. **Teste com Funções Conhecidas**

```c
// Teste com f(x) = x²
// Pontos: (0,0), (1,1), (2,4)
// Esperado: a₀=0, a₁=0, a₂=1
```

### 4. **Ordem dos Pontos**

A ordem dos pontos não afeta o resultado final, mas pode afetar a estabilidade numérica. Tente ordenar por x crescente.

### 5. **Tolerância para Zeros**

Use `fabs(valor) < 1e-10` em vez de `valor == 0.0` para comparações numéricas.

## 🧪 Testes de Validação

### Teste 1: Função Linear

```
Entrada:
2
0 5
2 9

Esperado:
P(x) = 5 + 2x
P(1) = 7
```

### Teste 2: Parábola

```
Entrada:
3
-1 2
0 -1
1 2

Esperado:
P(x) = -1 + 0x + 3x²
P(0.5) = 0.25
```

### Teste 3: Pontos Colineares

```
Entrada:
3
0 1
1 3
2 5

Resultado: P(x) = 1 + 2x + 0x²
(Coeficiente de x² será zero)
```

### Teste 4: Sistema Singular (deve falhar)

```
Entrada:
3
1 5
1 7  ← mesmo x, diferente y
2 9

Esperado: Mensagem de erro
```

## 📚 Aplicações Práticas

### 1. **Ajuste de Curvas**

Encontrar equação explícita para dados experimentais:

```
Experimento: Concentração vs. Tempo
Resultado: C(t) = a₀ + a₁t + a₂t²
```

### 2. **Modelagem de Trajetórias**

Em robótica e gráficos computacionais:

```
Posição: P(t) = x₀ + v₀t + ½at²
```

### 3. **Aproximação de Funções**

Quando você precisa da forma polinomial explícita:

```
sen(x) ≈ a₀ + a₁x + a₂x² + a₃x³
```

### 4. **Análise de Sinais**

Aproximação de sinais discretos por polinômios.

### 5. **Cálculo de Derivadas e Integrais**

Uma vez obtido P(x) = a₀ + a₁x + a₂x² + ...:

```
P'(x) = a₁ + 2a₂x + 3a₃x² + ...
∫P(x)dx = a₀x + a₁x²/2 + a₂x³/3 + ...
```

## 🎓 Conceitos Importantes

### Teorema Fundamental

**Dados n pontos com xᵢ distintos, existe um único polinômio de grau ≤ n-1 que interpola todos os pontos.**

### Determinante de Vandermonde

O determinante da matriz de Vandermonde é:

```
det(V) = ∏(xⱼ - xᵢ)  para j > i
```

**Consequência:** Se todos os xᵢ são distintos, det(V) ≠ 0, logo o sistema tem solução única.

### Erro de Interpolação

Mesmo erro teórico que Lagrange e Newton:

```
E(x) = f(x) - P(x) = f⁽ⁿ⁾(ξ)/n! × ∏(x - xᵢ)
```

onde ξ está no intervalo dos pontos.

## 🔧 Possíveis Melhorias

### 1. **Ortogonalização**

Use polinômios ortogonais (Legendre, Chebyshev) para melhorar estabilidade.

### 2. **Decomposição QR**

Substitua eliminação de Gauss por decomposição QR:

```
A = QR
Ax = b  →  Rx = Q^T b
```

Mais estável numericamente.

### 3. **Escalonamento Automático**

Normalize automaticamente os dados:

```c
x_scaled = (x - mean(x)) / std(x)
y_scaled = (y - mean(y)) / std(y)
```

### 4. **Saída para Arquivo**

Salve os coeficientes em arquivo para uso posterior:

```
3
1.000000 2.000000 0.500000
```

### 5. **Plots Gráficos**

Gere arquivo para gnuplot ou matplotlib visualizar o polinômio.

## 🔗 Métodos Relacionados

- **Interpolação de Lagrange**: Forma mais estável, sem sistema linear
- **Diferenças Divididas de Newton**: Incremental, mais eficiente
- **Mínimos Quadrados**: Quando há mais pontos que grau (overdetermined)
- **Splines**: Para muitos pontos com continuidade suave
- **Aproximação de Padé**: Razão de polinômios (melhor que Taylor)

---

## 📚 Referências

- **Burden, R. L., & Faires, J. D.** - *Análise Numérica*
  - Capítulo 3: Interpolação Polinomial
  - Seção sobre matriz de Vandermonde
  
- **Ruggiero, M. A. G., & Lopes, V. L. R.** - *Cálculo Numérico: Aspectos Teóricos e Computacionais*
  - Interpolação por sistema linear
  
- **Golub, G. H., & Van Loan, C. F.** - *Matrix Computations*
  - Análise de condicionamento de Vandermonde
  
- **Higham, N. J.** - *Accuracy and Stability of Numerical Algorithms*
  - Estabilidade numérica de sistemas lineares

---

## 👨‍💻 Autor

Desenvolvido para a disciplina **Cálculo Numérico para Computação**.

## 📄 Licença

Código livre para uso acadêmico e educacional.
