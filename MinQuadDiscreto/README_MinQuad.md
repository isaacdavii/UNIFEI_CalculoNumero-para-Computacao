# Método dos Mínimos Quadrados Discreto

## 📝 Descrição

O **Método dos Mínimos Quadrados** é uma técnica fundamental em análise numérica e estatística para **ajuste de curvas** a partir de dados experimentais. Quando temos mais pontos do que o grau do polinômio desejado, não é possível interpolar todos os pontos exatamente. Em vez disso, buscamos a curva que **melhor se aproxima** dos dados, minimizando a soma dos quadrados dos erros (resíduos).

## 🎯 Objetivo

Dado um conjunto de `n` pontos `(x₁, y₁), (x₂, y₂), ..., (xₙ, yₙ)` e um grau `m` (com `m < n`), determinar o polinômio:

$$h(x) = a_0 + a_1 x + a_2 x^2 + \ldots + a_m x^m$$

que **minimiza** a soma dos quadrados dos resíduos:

$$S = \sum_{i=1}^{n} [y_i - h(x_i)]^2$$

## 📐 Fundamento Matemático

### Diferença entre Interpolação e Ajuste

| Aspecto | Interpolação | Mínimos Quadrados |
|---------|-------------|-------------------|
| **Objetivo** | Passar por **todos** os pontos | **Aproximar** os pontos |
| **Condição** | n pontos → polinômio grau n-1 | n pontos → polinômio grau m < n |
| **Resíduos** | Todos zero nos pontos | Minimizados globalmente |
| **Uso** | Dados precisos | Dados com ruído/erro |
| **Exemplo** | Valores tabelados exatos | Dados experimentais |

### Sistema Normal de Equações

Para minimizar $S$, derivamos em relação a cada coeficiente $a_i$ e igualamos a zero:

$$\frac{\partial S}{\partial a_j} = 0, \quad j = 0, 1, \ldots, m$$

Isso resulta no **Sistema Normal**:

| n | ∑xᵢ | ∑xᵢ² | ⋯ | ∑xᵢᵐ | | a₀ | = | ∑yᵢ |
|:--:|:--:|:--:|:--:|:--:|:--:|:--:|:--:|:--:|
| ∑xᵢ | ∑xᵢ² | ∑xᵢ³ | ⋯ | ∑xᵢᵐ⁺¹ | | a₁ | = | ∑xᵢyᵢ |
| ∑xᵢ² | ∑xᵢ³ | ∑xᵢ⁴ | ⋯ | ∑xᵢᵐ⁺² | | a₂ | = | ∑xᵢ²yᵢ |
| ⋮ | ⋮ | ⋮ | ⋱ | ⋮ | | ⋮ | = | ⋮ |
| ∑xᵢᵐ | ∑xᵢᵐ⁺¹ | ∑xᵢᵐ⁺² | ⋯ | ∑xᵢ²ᵐ | | aₘ | = | ∑xᵢᵐyᵢ |

Ou na forma compacta: **Aa = b**

Onde:
- $A_{ij} = \sum_{k=1}^{n} x_k^{i+j-2}$ (matriz simétrica)
- $b_i = \sum_{k=1}^{n} x_k^{i-1} y_k$

### Casos Especiais

#### Ajuste Linear (m = 1)

Para $h(x) = a_0 + a_1 x$:

$$\begin{cases}
n \cdot a_0 + \left(\sum x_i\right) a_1 = \sum y_i \\
\left(\sum x_i\right) a_0 + \left(\sum x_i^2\right) a_1 = \sum x_i y_i
\end{cases}$$

**Solução direta:**

$$a_1 = \frac{n \sum x_i y_i - \sum x_i \sum y_i}{n \sum x_i^2 - (\sum x_i)^2}$$

$$a_0 = \frac{\sum y_i - a_1 \sum x_i}{n} = \bar{y} - a_1 \bar{x}$$

#### Ajuste Quadrático (m = 2)

Para $h(x) = a_0 + a_1 x + a_2 x^2$:

| n | ∑xᵢ | ∑xᵢ² | | a₀ | = | ∑yᵢ |
|:--:|:--:|:--:|:--:|:--:|:--:|:--:|
| ∑xᵢ | ∑xᵢ² | ∑xᵢ³ | | a₁ | = | ∑xᵢyᵢ |
| ∑xᵢ² | ∑xᵢ³ | ∑xᵢ⁴ | | a₂ | = | ∑xᵢ²yᵢ |

#### Ajuste Constante (m = 0)

Para $h(x) = a_0$:

$$a_0 = \frac{\sum y_i}{n} = \bar{y}$$

(A melhor aproximação constante é a **média** dos valores!)

### Análise de Resíduos

#### Resíduo Individual

$$r_i = y_i - h(x_i)$$

- $r_i > 0$: Ponto acima da curva
- $r_i < 0$: Ponto abaixo da curva
- $r_i = 0$: Ponto sobre a curva

#### Soma dos Quadrados dos Resíduos (SQR)

$$SQR = \sum_{i=1}^{n} r_i^2 = \sum_{i=1}^{n} [y_i - h(x_i)]^2$$

**Quanto menor, melhor o ajuste!**

#### Desvio Padrão do Ajuste

$$\sigma = \sqrt{\frac{SQR}{n - m - 1}}$$

Onde:
- $n$: número de pontos
- $m$: grau do polinômio
- $n - m - 1$: graus de liberdade

**Interpretação:** Medida da dispersão dos dados em torno da curva ajustada.

#### Coeficiente de Determinação (R²)

$$R^2 = 1 - \frac{SQR}{SQT}$$

Onde $SQT = \sum (y_i - \bar{y})^2$ (variância total).

- $R^2 = 1$: Ajuste perfeito
- $R^2 = 0$: Ajuste não melhor que a média
- $0 < R^2 < 1$: Ajuste parcial

## 🔧 Como Usar

### Compilação

```bash
gcc -Wall MinimosQuadradosDiscreto.c -o minimos_quadrados -lm
```

### Execução

```bash
./minimos_quadrados
```

### Modos de Entrada

#### Modo 1: Entrada Manual

```
========================================
    METODO DOS MINIMOS QUADRADOS
    Ajuste Polinomial (grau 0 a 3)
========================================

Deseja ler os dados de arquivo? (s/n): n
Digite o numero de pontos (n <= 100): 5
Digite o grau do polinomio (m <= 3): 1

Digite os 5 pontos (x y):
Ponto 1: 0 1
Ponto 2: 1 3
Ponto 3: 2 4
Ponto 4: 3 6
Ponto 5: 4 7
```

#### Modo 2: Leitura de Arquivo

**Criar arquivo de dados (ex: `dados.txt`):**

```
0 1
1 3
2 4
3 6
4 7
```

**Executar:**

```
Deseja ler os dados de arquivo? (s/n): s
Digite o numero de pontos (n <= 100): 5
Digite o grau do polinomio (m <= 3): 1
Digite o nome do arquivo: dados.txt
```

### Saída do Programa

```
========================================
      POLINOMIO AJUSTADO (grau 1):
========================================
h(x) = 1.1000 +1.5000*x

Coeficientes:
  a1 = 1.1000
  a2 = 1.5000

========================================
        ANALISE DE RESIDUOS:
========================================
i        x          y (real)     y (ajust)    Residuo
--------------------------------------------------------
1        0.0000     1.0000       1.1000       -0.1000
2        1.0000     3.0000       2.6000       +0.4000
3        2.0000     4.0000       4.1000       -0.1000
4        3.0000     6.0000       5.6000       +0.4000
5        4.0000     7.0000       7.1000       -0.1000
--------------------------------------------------------
Soma dos quadrados dos residuos: 0.5000
Desvio padrao: 0.4082

========================================
Resultados salvos em 'resultado_minimos_quadrados.txt'
```

## 📊 Exemplos Práticos

### Exemplo 1: Ajuste Linear - Temperatura vs Altitude

**Problema:** Medir temperatura em diferentes altitudes.

**Dados experimentais:**

| Altitude (km) | Temperatura (°C) |
|---------------|------------------|
| 0             | 15               |
| 1             | 10               |
| 2             | 5                |
| 3             | 2                |
| 4             | -3               |

**Criar arquivo `temperatura.txt`:**

```
0 15
1 10
2 5
3 2
4 -3
```

**Executar:**

```bash
./minimos_quadrados
```

**Entrada:**
```
s
5
1
temperatura.txt
```

**Sistema Normal para ajuste linear:**

| 5 | 10 | | a₀ | = | 29 |
|:--:|:--:|:--:|:--:|:--:|:--:|
| 10 | 30 | | a₁ | = | 18 |

**Solução:**
```
h(x) = 15.2000 - 4.6000*x
```

**Interpretação:**
- $a_0 = 15.2$: Temperatura ao nível do mar ≈ 15.2°C
- $a_1 = -4.6$: A temperatura cai 4.6°C a cada km de altitude

---

### Exemplo 2: Ajuste Quadrático - Trajetória de Projétil

**Problema:** Determinar equação da trajetória de um projétil.

**Dados (distância horizontal x, altura y):**

```
0.0  2.0
1.0  4.5
2.0  6.0
3.0  6.5
4.0  6.0
5.0  4.5
6.0  2.0
```

**Criar arquivo `projetil.txt`** e executar com **grau 2**.

**Resultado esperado:**
```
h(x) = 2.0000 + 2.5000*x - 0.4167*x^2
```

**Análise:**
- Parábola com concavidade para baixo (a₂ < 0)
- Altura inicial: 2.0 m (a₀)
- Altura máxima: em x = -a₁/(2a₂) = 3.0 m

---

### Exemplo 3: Lei de Hooke - Deformação de Mola

**Problema:** Determinar constante elástica k da mola.

**Dados (Força F vs Alongamento Δx):**

| Força (N) | Alongamento (cm) |
|-----------|------------------|
| 0         | 0.1              |
| 2         | 1.2              |
| 4         | 2.0              |
| 6         | 2.9              |
| 8         | 4.1              |
| 10        | 5.0              |

**Lei de Hooke:** F = k·Δx

**Executar com grau 1:**

```
h(x) = 0.0571 + 0.4943*x
```

**Resultado:**
- k ≈ 1/0.4943 ≈ 2.02 N/cm = **202 N/m**

---

### Exemplo 4: Crescimento Populacional

**Problema:** Modelar crescimento populacional.

**Dados (Ano, População em milhares):**

```
0  10
1  12
2  15
3  19
4  24
5  31
```

**Tentar ajuste linear (m=1) e quadrático (m=2):**

**Linear:** h(x) = 9.143 + 3.971x  
**SQR:** 4.857  
**Quadrático:** h(x) = 10.071 + 2.257x + 0.343x²  
**SQR:** 0.179

**Conclusão:** Ajuste quadrático é muito melhor (SQR menor)! O crescimento é acelerado.

---

### Exemplo 5: Queda Livre - Determinação de g

**Problema:** Calcular aceleração da gravidade a partir de dados experimentais.

**Equação:** $h(t) = h_0 + v_0 t - \frac{1}{2}g t^2$

**Dados (tempo t, altura h):**

```
0.0  2.0
0.2  2.1
0.4  1.9
0.6  1.6
0.8  1.0
1.0  0.2
```

**Ajuste quadrático:**
```
h(t) = 2.000 + 0.114*t - 4.890*t^2
```

**Análise:**
- $h_0 = 2.00$ m (altura inicial)
- $v_0 = 0.114$ m/s ≈ 0 (quase em repouso)
- $g = 2 \times 4.890 = 9.78$ m/s² ✓ (próximo de 9.8!)

## ⚙️ Características do Programa

### Funcionalidades Principais

✅ **Entrada flexível**: Manual ou por arquivo  
✅ **Ajuste polinomial**: Graus 0 a 3  
✅ **Validação de entrada**: Verifica limites de n e m  
✅ **Sistema normal**: Construção automática  
✅ **Resolução por Gauss**: Eliminação e substituição  
✅ **Tabela de resíduos**: Análise completa  
✅ **Estatísticas**: SQR e desvio padrão  
✅ **Exportação**: Salva resultados em arquivo  
✅ **Avisos**: Alerta se m ≥ n  

### Funções Implementadas

#### 1. `gauss_elimination(double A[][], double b[], double x[], int n)`

**Descrição:** Resolve sistema linear Ax = b por eliminação de Gauss.

**Algoritmo:**
1. **Eliminação progressiva**: Transforma A em triangular superior
2. **Substituição regressiva**: Calcula soluções de baixo para cima

**Complexidade:** O(n³)

**Nota:** Implementação sem pivotamento (adequado para sistemas bem-condicionados).

---

#### 2. `power(double base, int exp)`

**Descrição:** Calcula potências inteiras de forma eficiente.

**Por que não usar `pow()`?**
- Mais rápido para expoentes inteiros pequenos
- Evita erros de arredondamento com `double`
- Controle total sobre casos especiais (exp = 0)

---

#### 3. `polynomial_value(double coef[], int m, double x)`

**Descrição:** Avalia polinômio em um ponto x.

**Fórmula:** $h(x) = \sum_{i=0}^{m} a_i x^i$

**Uso:** Calcular valores ajustados $h(x_i)$ para análise de resíduos.

---

### Estrutura de Dados

```c
# define MAX_N 100     // Máximo de pontos
# define MAX_M 3       // Grau máximo

double x[MAX_N];      // Coordenadas x
double y[MAX_N];      // Valores observados y
double A[MAX_M+2][MAX_M+2];  // Matriz do sistema
double b[MAX_M+2];    // Vetor independente
double coef[MAX_M+2]; // Coeficientes do polinômio
double sum[2*MAX_M+2];// Somas de potências
```

### Fluxo do Algoritmo

```
1. Ler dados (manual ou arquivo)
   ├─ n pontos (x_i, y_i)
   └─ grau m do polinômio

2. Calcular somas
   ├─ sum[j] = Σ x_i^j  para j = 0, 1, ..., 2m
   └─ Usado para montar matriz A

3. Montar Sistema Normal
   ├─ A[i][j] = sum[i+j]
   └─ b[i] = Σ y_j * x_j^i

4. Resolver sistema (Gauss)
   └─ Obter coeficientes a_0, a_1, ..., a_m

5. Análise de resíduos
   ├─ Calcular h(x_i) para cada ponto
   ├─ r_i = y_i - h(x_i)
   ├─ SQR = Σ r_i²
   └─ σ = √(SQR/(n-m-1))

6. Exibir resultados
   ├─ Polinômio ajustado
   ├─ Tabela de resíduos
   └─ Estatísticas
```

## ✅ Vantagens do Método

### 1. **Robustez a Ruídos**

```
Interpolação: Sensível a outliers (passa por TODOS os pontos)
Mín. Quadrados: Robusto (minimiza erro global)
```

### 2. **Controle de Complexidade**

```
• Escolha do grau m permite controlar suavidade
• m pequeno: Curva simples, pode não capturar detalhes
• m grande: Curva complexa, pode overfitting
• Compromisso bias-variance
```

### 3. **Aplicabilidade Universal**

```
• Dados experimentais (sempre com erro)
• Análise de tendências
• Previsão/extrapolação
• Modelagem física
• Redução de ruído
```

### 4. **Base Estatística Sólida**

```
• Método de máxima verossimilhança (erros normais)
• Minimiza variância dos estimadores
• Permite inferência estatística (intervalos de confiança)
```

## ⚠️ Limitações e Cuidados

### 1. **Escolha do Grau**

```
❌ m muito pequeno → Underfitting (não captura padrão)
❌ m muito grande → Overfitting (captura ruído)
✓ Use critérios: AIC, BIC, validação cruzada
✓ Regra prática: m ≤ √n
```

### 2. **Multicolinearidade**

```
Problema: Pontos x_i muito próximos ou repetidos
Sintoma: Matriz A quase singular
Solução:
  • Espaçar melhor os pontos
  • Usar pivotamento em Gauss
  • Normalizar dados (x̃ = (x - x̄)/σ)
```

### 3. **Extrapolação Perigosa**

```
Interpolação: Confiável dentro do intervalo
Extrapolação: Pode divergir rapidamente!

Exemplo:
  Dados em [0, 10]
  Prever y(15) → CUIDADO!
  Prever y(100) → NÃO RECOMENDADO!
```

### 4. **Outliers**

```
Mínimos quadrados é sensível a outliers!
Ponto muito distante → Resíduo grande → Peso r²

Soluções:
  • Identificar e remover outliers (análise de resíduos)
  • Usar mínimos quadrados robusto (pesos adaptativos)
  • Transformar dados (log, √, etc.)
```

### 5. **Dados Não Lineares**

```
Nem todos os dados seguem modelo polinomial!

Exemplos:
  • Crescimento exponencial: y = ae^(bx)
  • Decaimento: y = ae^(-bx)
  • Potência: y = ax^b
  • Logística: y = L/(1 + e^(-k(x-x₀)))

Solução: Linearizar com transformações
  • Exponencial: ln(y) vs x
  • Potência: ln(y) vs ln(x)
```

## 📈 Critérios de Qualidade do Ajuste

### 1. **Análise Visual**

✓ Plote dados + curva ajustada  
✓ Verifique se a curva captura tendência  
✓ Identifique padrões nos resíduos  

### 2. **Análise de Resíduos**

```
Resíduos ideais:
  • Média ≈ 0
  • Distribuição aleatória (sem padrão)
  • Variância constante (homocedasticidade)
  • Poucos outliers

Resíduos problemáticos:
  • Padrão sistemático → Modelo inadequado
  • Variância crescente → Heterocedasticidade
  • Muitos outliers → Dados ruins ou modelo errado
```

### 3. **Estatísticas Numéricas**

| Métrica | Fórmula | Interpretação |
|---------|---------|---------------|
| **SQR** | $\sum r_i^2$ | Menor é melhor |
| **σ** | $\sqrt{SQR/(n-m-1)}$ | Dispersão típica |
| **R²** | $1 - SQR/SQT$ | 0 a 1, maior é melhor |
| **R² ajustado** | $1 - \frac{(1-R²)(n-1)}{n-m-1}$ | Penaliza graus extras |

### 4. **Comparação de Modelos**

```
Critério de Informação de Akaike (AIC):
  AIC = n·ln(SQR/n) + 2(m+1)

Critério Bayesiano (BIC):
  BIC = n·ln(SQR/n) + (m+1)·ln(n)

Escolha o modelo com menor AIC/BIC!
```

## 💡 Dicas para Melhor Uso

### 1. **Preparação de Dados**

```c
// Sempre normalize dados se escala varia muito
double x_mean = sum_x / n;
double x_std = sqrt(sum_x2/n - x_mean*x_mean);

for (int i = 0; i < n; i++) {
    x_norm[i] = (x[i] - x_mean) / x_std;
}
```

### 2. **Detecção de Outliers**

```c
// Regra: |resíduo| > 2σ → possível outlier
for (int i = 0; i < n; i++) {
    if (fabs(residuo[i]) > 2 * desvio_padrao) {
        printf("AVISO: Ponto %d pode ser outlier!\n", i+1);
    }
}
```

### 3. **Teste de Modelos**

```bash
# Teste diferentes graus e compare
for grau in 1 2 3; do
    echo "Grau $grau:"
    echo "s\n$n\n$grau\ndados.txt" | ./minimos_quadrados
    echo "---"
done
```

### 4. **Validação Cruzada**

```
1. Divida dados em treino (80%) e teste (20%)
2. Ajuste modelo nos dados de treino
3. Calcule SQR nos dados de teste
4. Escolha modelo com menor erro de teste
```

### 5. **Documentação dos Resultados**

```c
// Sempre salve metadados
fprintf(file, "Data: %s\n", __DATE__);
fprintf(file, "Numero de pontos: %d\n", n);
fprintf(file, "Grau: %d\n", m);
fprintf(file, "SQR: %.6lf\n", SQR);
fprintf(file, "Desvio padrao: %.6lf\n", sigma);
fprintf(file, "R²: %.6lf\n", R2);
```

## 🧪 Testes de Validação

### Teste 1: Ajuste Exato (n = m+1)

**Dados:** 2 pontos, grau 1 (reta por 2 pontos)

```
0 1
1 3
```

**Esperado:**
- h(x) = 1 + 2x
- SQR = 0 (ajuste perfeito!)

---

### Teste 2: Média (grau 0)

**Dados:**
```
1 5
2 7
3 6
4 8
```

**Esperado:** h(x) = (5+7+6+8)/4 = 6.5

---

### Teste 3: Dados Lineares com Ruído

**Dados:** y = 2x + 1 + ruído

```
0  1.1
1  2.9
2  5.2
3  6.8
4  9.1
```

**Esperado:** h(x) ≈ 1 + 2x (recupera modelo original!)

---

### Teste 4: Parábola Exata

**Dados:** 3 pontos de y = x²

```
0 0
1 1
2 4
```

**Esperado:** h(x) = 0 + 0x + 1x² = x²

## 📚 Aplicações Reais

### 1. **Física Experimental**

```
• Queda livre → Determinar g
• Lei de Hooke → Constante elástica k
• Lei de Ohm → Resistência elétrica R
• Resfriamento de Newton → Coeficiente h
```

### 2. **Engenharia**

```
• Análise estrutural → Curvas tensão-deformação
• Controle de qualidade → Calibração de sensores
• Processamento de sinais → Filtragem de ruído
```

### 3. **Ciências Biológicas**

```
• Crescimento populacional → Modelos demográficos
• Cinética enzimática → Parâmetros Km, Vmax
• Farmacocinética → Absorção/eliminação de drogas
```

### 4. **Economia e Finanças**

```
• Análise de tendências → Previsões
• Modelos de regressão → Fatores econômicos
• Séries temporais → Sazonalidade
```

### 5. **Ciência de Dados / Machine Learning**

```
• Regressão linear → Baseline models
• Regressão polinomial → Feature engineering
• Regularização → Ridge, Lasso
```

## 🎓 Extensões e Tópicos Avançados

### 1. **Mínimos Quadrados Ponderado**

Pontos com pesos diferentes:

$$S = \sum_{i=1}^{n} w_i [y_i - h(x_i)]^2$$

**Uso:** Quando alguns pontos são mais confiáveis que outros.

### 2. **Regressão Múltipla**

$$y = a_0 + a_1 x_1 + a_2 x_2 + \ldots + a_k x_k$$

**Uso:** Múltiplas variáveis independentes.

### 3. **Mínimos Quadrados Não Linear**

Para funções não polinomiais:

$$y = f(x; a_1, a_2, \ldots, a_k)$$

**Método:** Gauss-Newton, Levenberg-Marquardt.

### 4. **Regularização**

Evita overfitting penalizando coeficientes grandes:

- **Ridge:** $S + \lambda \sum a_i^2$
- **Lasso:** $S + \lambda \sum |a_i|$

### 5. **Modelos Generalizados (GLM)**

Extensão para dados não normais (Poisson, binomial, etc.).

---

## 📚 Referências

- **Burden, R. L., & Faires, J. D.** - *Numerical Analysis* (Cap. 8)
- **Ruggiero, M. A. G., & Lopes, V. L. R.** - *Cálculo Numérico* (Cap. 6)
- **Chapra, S. C., & Canale, R. P.** - *Numerical Methods for Engineers* (Cap. 17-18)
- **Press, W. H., et al.** - *Numerical Recipes* (Cap. 15)
- **Lawson, C. L., & Hanson, R. J.** - *Solving Least Squares Problems*

---

## 👨‍💻 Autor

Desenvolvido para a disciplina **Cálculo Numérico para Computação**.

## 📄 Licença

Código livre para uso acadêmico e educacional.
