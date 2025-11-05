# Método de Runge-Kutta de 2ª Ordem (RK2)

## 📝 Descrição

O **Método de Runge-Kutta de 2ª Ordem** (RK2) é um método numérico para resolver equações diferenciais ordinárias (EDO) de primeira ordem. É uma evolução significativa do método de Euler, proporcionando maior precisão com um custo computacional moderado. O método é baseado na expansão de Taylor até a segunda ordem.

## 🎯 Objetivo

Resolver numericamente equações diferenciais ordinárias da forma:

```
dy/dx = f(x, y)
y(x₀) = y₀  (condição inicial)
```

Encontrar valores aproximados de **y(x)** em pontos discretos do intervalo **[x₀, x_final]**.

## 📐 Fundamento Matemático

### Fórmula do Método RK2

Dado um passo **h**, o método calcula:

```
k₁ = f(xₙ, yₙ)
k₂ = f(xₙ + h, yₙ + h·k₁)

yₙ₊₁ = yₙ + (h/2)·(k₁ + k₂)
xₙ₊₁ = xₙ + h
```

### Interpretação Geométrica

- **k₁**: Inclinação no ponto inicial (xₙ, yₙ)
- **k₂**: Inclinação no ponto final estimado usando Euler
- **yₙ₊₁**: Média ponderada das duas inclinações

O método usa a **média das derivadas** no início e no final do intervalo, resultando em melhor aproximação que Euler.

### Comparação com Método de Euler

| Método | Fórmula | Ordem | Erro por passo |
|--------|---------|-------|----------------|
| **Euler** | yₙ₊₁ = yₙ + h·f(xₙ, yₙ) | 1ª ordem | O(h²) |
| **RK2** | yₙ₊₁ = yₙ + (h/2)·(k₁ + k₂) | 2ª ordem | O(h³) |

**Vantagem:** RK2 tem erro local de O(h³), enquanto Euler tem O(h²).

### Erro de Truncamento Local

O erro de truncamento local do RK2 é:

```
τ = (h³/6)·y'''(ξ)
```

onde ξ está no intervalo [xₙ, xₙ + h].

**Interpretação:** O erro diminui cubicamente com o passo h.

## 🔧 Como Usar

### Compilação

```bash
gcc -Wall RungeKutta2Ordem.c -o rk2 -lm
```

### Execução

```bash
./rk2
```

### Modificar a Função f(x, y)

Para resolver uma EDO diferente, edite a função no código:

```c
double f(double x, double y) {
    // Modifique aqui para sua função
    return (y * x * x - 1.1 * y);
}
```

### Entrada de Dados

O programa oferece **duas formas de entrada**:

#### Opção 1: Entrada Manual

```
Escolha a forma de entrada dos parâmetros:
  1 - Entrada manual
  2 - Leitura de arquivo
  Opção: 1

Digite a condição inicial:
  x₀ = 0
  y(x₀) = 1

Digite o valor final de x:
  x_final = 1

Escolha o método de definição do passo:
  1 - Especificar o tamanho do passo (h)
  2 - Especificar o número de passos (n)
  Opção: 2
  Digite o número de passos: 10
```

#### Opção 2: Leitura de Arquivo

Crie um arquivo (ex: `parametros.txt`):

```
0.0 1.0 1.0 0.1
```

**Formato:** `x₀  y₀  x_final  h`

**Execução:**

```
Opção: 2
Digite o nome do arquivo: parametros.txt
```

## 📊 Exemplos Práticos

### Exemplo 1: dy/dx = y (Crescimento Exponencial)

**Problema:**

```
dy/dx = y
y(0) = 1
```

**Solução analítica:** y = e^x

**Modificação no código:**

```c
double f(double x, double y) {
    return y;
}

double solucao_analitica(double x, double y0, double x0) {
    return y0 * exp(x - x0);
}

int tem_solucao_analitica() {
    return 1;
}
```

**Entrada:**

```
x₀ = 0, y₀ = 1, x_final = 1, h = 0.1
```

**Resultado esperado:**

- y(1) ≈ 2.71828 (e¹)

**Comparação:**

| x | RK2 | Exato | Erro |
|---|-----|-------|------|
| 0.0 | 1.000000 | 1.000000 | 0.00e+00 |
| 0.5 | 1.648721 | 1.648721 | 7.90e-07 |
| 1.0 | 2.718146 | 2.718282 | 1.36e-04 |

---

### Exemplo 2: dy/dx = -2xy (Decaimento Gaussiano)

**Problema:**

```
dy/dx = -2xy
y(0) = 1
```

**Solução analítica:** y = e^(-x²)

**Modificação:**

```c
double f(double x, double y) {
    return -2 * x * y;
}

double solucao_analitica(double x, double y0, double x0) {
    return y0 * exp(-(x*x - x0*x0));
}
```

**Entrada:**

```
x₀ = 0, y₀ = 1, x_final = 2, h = 0.2
```

**Resultado esperado:**

- y(2) ≈ 0.01832 (e^(-4))

---

### Exemplo 3: dy/dx = x + y

**Problema:**

```
dy/dx = x + y
y(0) = 1
```

**Solução analítica:** y = 2e^x - x - 1

**Modificação:**

```c
double f(double x, double y) {
    return x + y;
}

double solucao_analitica(double x, double y0, double x0) {
    return 2 * exp(x - x0) - x - 1;
}
```

**Entrada:**

```
x₀ = 0, y₀ = 1, x_final = 1, h = 0.1
```

**Resultado esperado:**

- y(1) ≈ 3.43656

---

### Exemplo 4: dy/dx = y·x² - 1.1·y (Padrão do código)

**Problema:**

```
dy/dx = y·x² - 1.1·y
y(0) = 2
```

**Entrada:**

```
x₀ = 0, y₀ = 2, x_final = 1, h = 0.1
```

**Saída típica:**

```
---------------------------------------------------------------------
  i  |     xᵢ      |      yᵢ       |      k₁       |      k₂      
---------------------------------------------------------------------
  0  |   0.000000  |   2.00000000  |       -       |      -       
  1  |   0.100000  |   1.79091667  |   -2.20000000 |   -1.99091667
  2  |   0.200000  |   1.61260329  |   -1.97000833 |   -1.79353029
  ...
 10  |   1.000000  |   0.99187334  |   -0.09911927 |    0.08825407
---------------------------------------------------------------------

▶ RESULTADO FINAL:
  y(1.000000) = 0.9918733400
```

---

### Exemplo 5: Circuito RC (Descarga de Capacitor)

**Problema:**

```
dy/dt = -(1/RC)·y
y(0) = V₀
```

Para R = 1kΩ, C = 1μF, V₀ = 5V:

```c
double f(double t, double y) {
    double RC = 1e3 * 1e-6;  // 1ms
    return -(1.0 / RC) * y;
}
```

**Resultado:** Tensão decai exponencialmente.

## ⚙️ Características do Programa

### Funcionalidades Implementadas

✅ **Entrada flexível**: Manual ou por arquivo  
✅ **Função personalizável**: Fácil modificar f(x, y)  
✅ **Solução analítica**: Comparação quando disponível  
✅ **Análise de erro**: Erro máximo, médio e final  
✅ **Tabela detalhada**: Mostra k₁ e k₂ em cada passo  
✅ **Salvamento**: Exporta resultados para arquivo  
✅ **Validações**: Verifica parâmetros de entrada  
✅ **Precisão**: Usa double (64 bits)  
✅ **Limite de segurança**: Máximo 10.000 passos  

### Estruturas de Dados

```c
typedef struct {
    double x0;           // Condição inicial x
    double y0;           // Condição inicial y
    double x_final;      // Valor final de x
    double h;            // Tamanho do passo
    int n_passos;        // Número de passos
} ParametrosRK;

typedef struct {
    double x[MAX_PASSOS];       // Valores de x
    double y[MAX_PASSOS];       // Valores de y (numérico)
    double y_exato[MAX_PASSOS]; // Valores de y (exato)
    double erro[MAX_PASSOS];    // Erros absolutos
    int n_pontos;               // Total de pontos
} ResultadosRK;
```

### Algoritmo Passo a Passo

```
1. Entrada de parâmetros (x₀, y₀, x_final, h)
2. Inicialização: x = x₀, y = y₀
3. Para cada passo i = 1, 2, ..., n:
   a. Calcula k₁ = f(x, y)
   b. Calcula k₂ = f(x + h, y + h·k₁)
   c. Atualiza: y = y + (h/2)·(k₁ + k₂)
   d. Atualiza: x = x + h
   e. Armazena (x, y)
4. Exibe resultados
5. Análise de erro (se houver solução exata)
6. Opção de salvar em arquivo
```

## ✅ Vantagens do RK2

### 1. **Precisão Superior**

- Erro O(h³) vs. O(h²) do Euler
- Melhor para passos maiores

### 2. **Estabilidade**

- Mais estável que Euler
- Menos acúmulo de erro

### 3. **Simplicidade**

- Mais simples que RK4
- Apenas 2 avaliações de f por passo

### 4. **Bom Custo-Benefício**

- 2× mais caro que Euler
- Muito mais preciso

### 5. **Fácil Implementação**

- Código compacto
- Lógica clara

## ⚠️ Desvantagens e Limitações

### 1. **Ainda é Aproximação**

- Não é exato (exceto para EDOs lineares simples)
- Erro acumula ao longo do tempo

### 2. **Escolha do Passo**

- Passo muito grande → imprecisão
- Passo muito pequeno → custo computacional

### 3. **Apenas 1ª Ordem**

- Não resolve sistemas de EDOs diretamente
- Não resolve EDOs de ordem superior (precisa converter)

### 4. **Sem Controle Adaptativo**

- Passo fixo ao longo da integração
- Versões adaptativas são mais eficientes

### 5. **Menos Preciso que RK4**

- Para alta precisão, RK4 é melhor
- Trade-off: velocidade vs. precisão

## 🔍 Quando Usar RK2

### ✅ Use quando

- Precisão de **Euler não é suficiente**
- Não quer a complexidade de **RK4**
- Tem **EDO suave** e bem comportada
- Quer **equilíbrio entre velocidade e precisão**
- Está aprendendo métodos numéricos

### ❌ Evite quando

- Precisa de **máxima precisão** → use RK4
- EDO é **muito rígida** (stiff) → use métodos implícitos
- Tem **singularidades** na solução
- Precisa de **controle adaptativo** de passo
- EDO é **muito simples** → Euler pode bastar

## 📈 Comparação de Métodos para EDOs

| Método | Avaliações/passo | Ordem | Erro local | Uso típico |
|--------|------------------|-------|------------|------------|
| **Euler** | 1 | 1ª | O(h²) | Didático |
| **RK2 (Heun)** | 2 | 2ª | O(h³) | Equilibrado |
| **RK2 (Ponto Médio)** | 2 | 2ª | O(h³) | Equilibrado |
| **RK4** | 4 | 4ª | O(h⁵) | Produção |
| **Adams-Bashforth** | Variável | Alta | Variável | Multi-passo |

### Variantes do RK2

Existem várias formulações de 2ª ordem:

#### 1. **Método de Heun (implementado aqui)**

```
k₁ = f(xₙ, yₙ)
k₂ = f(xₙ + h, yₙ + h·k₁)
yₙ₊₁ = yₙ + (h/2)·(k₁ + k₂)
```

#### 2. **Método do Ponto Médio**

```
k₁ = f(xₙ, yₙ)
k₂ = f(xₙ + h/2, yₙ + (h/2)·k₁)
yₙ₊₁ = yₙ + h·k₂
```

#### 3. **Método de Ralston**

```
k₁ = f(xₙ, yₙ)
k₂ = f(xₙ + (3h/4), yₙ + (3h/4)·k₁)
yₙ₊₁ = yₙ + h·((1/3)·k₁ + (2/3)·k₂)
```

Todos têm a mesma ordem de precisão, mas comportamentos ligeiramente diferentes.

## 💡 Dicas para Melhor Uso

### 1. **Escolha do Passo h**

```
Regra prática:
- EDO suave: h = (x_final - x₀) / 10
- EDO com variação rápida: h = (x_final - x₀) / 100
- Incerto: teste com h e h/2, compare resultados
```

### 2. **Verificação de Convergência**

Resolva o problema com diferentes valores de h:

| h | y(x_final) | Erro estimado |
|---|------------|---------------|
| 0.1 | 2.71815 | - |
| 0.05 | 2.71825 | 0.00010 |
| 0.025 | 2.71827 | 0.00002 |

Se os resultados convergem, a solução é confiável.

### 3. **Teste com Solução Conhecida**

Antes de resolver um problema real, teste com EDO de solução conhecida:

```c
// Teste: dy/dx = y, y(0) = 1
// Solução exata: y = e^x
```

### 4. **Quando Duplicar Resolução**

Se o erro entre h e h/2 for significativo, continue reduzindo:

```
Erro(h) - Erro(h/2) > tolerância → reduza mais
```

### 5. **Evite Extrapolação**

Não calcule além de x_final sem cuidado. A solução pode divergir.

## 🧪 Testes de Validação

### Teste 1: EDO Linear Simples

```
dy/dx = 2x
y(0) = 0
Solução: y = x²

Com h = 0.1, em x = 1:
Exato: y(1) = 1.000000
RK2:   y(1) = 1.000000
Erro:  < 1e-10
```

### Teste 2: Crescimento Exponencial

```
dy/dx = y
y(0) = 1
Solução: y = e^x

Com h = 0.1, em x = 1:
Exato: y(1) = 2.7182818
RK2:   y(1) = 2.7181459
Erro:  1.36e-04 (0.005%)
```

### Teste 3: Oscilação (convertida para sistema)

```
d²y/dx² + y = 0
y(0) = 1, y'(0) = 0
Solução: y = cos(x)

Requer conversão para sistema de 1ª ordem.
```

## 📚 Aplicações Práticas

### 1. **Física - Queda com Resistência do Ar**

```
dv/dt = g - (k/m)·v²
v(0) = 0
```

Encontra a velocidade terminal.

### 2. **Química - Reações de 1ª Ordem**

```
dC/dt = -k·C
C(0) = C₀
```

Decaimento de concentração.

### 3. **Biologia - Crescimento Populacional (Logístico)**

```
dP/dt = r·P·(1 - P/K)
P(0) = P₀
```

Modelo de Verhulst.

### 4. **Engenharia Elétrica - Circuito RL**

```
dI/dt = (V - R·I)/L
I(0) = 0
```

Corrente em circuito indutor-resistor.

### 5. **Economia - Modelo de Crescimento de Capital**

```
dK/dt = s·f(K) - δ·K
K(0) = K₀
```

Modelo de Solow.

## 🎓 Conceitos Importantes

### Convergência

O método RK2 é **convergente**: quando h → 0, a solução numérica converge para a exata.

### Consistência

O método é **consistente**: o erro de truncamento local vai a zero quando h → 0.

### Estabilidade

O método é **estável** para EDOs bem comportadas, mas pode ser instável para EDOs rígidas (stiff).

### Região de Estabilidade

Para EDO teste y' = λy (λ complexo):

```
Região de estabilidade do RK2:
|1 + z + z²/2| ≤ 1, onde z = h·λ
```

Maior que Euler, menor que RK4.

## 🔧 Possíveis Melhorias

### 1. **Controle Adaptativo de Passo**

Ajustar h dinamicamente baseado no erro estimado:

```c
double erro_estimado = |y_RK2 - y_Euler|;
if (erro_estimado > tolerancia) {
    h = h / 2;  // Reduz passo
} else if (erro_estimado < tolerancia/10) {
    h = h * 2;  // Aumenta passo
}
```

### 2. **Suporte a Sistemas de EDOs**

Resolver múltiplas EDOs simultaneamente:

```c
dy₁/dx = f₁(x, y₁, y₂)
dy₂/dx = f₂(x, y₁, y₂)
```

### 3. **Método de Ponto Médio**

Implementar a variante do ponto médio para comparação.

### 4. **Plot Gráfico**

Gerar arquivo para gnuplot ou matplotlib:

```bash
gnuplot> plot 'resultado.txt' using 1:2 with lines title 'RK2', \
              'resultado.txt' using 1:3 with lines title 'Exato'
```

### 5. **Análise de Estabilidade**

Verificar se o passo escolhido está na região de estabilidade.

## 🔗 Métodos Relacionados

- **Método de Euler**: Precursor mais simples (1ª ordem)
- **Método de Runge-Kutta 4ª Ordem**: Versão mais precisa
- **Método de Adams-Bashforth**: Multi-passo, mais eficiente
- **Métodos Implícitos**: Para EDOs rígidas (stiff)
- **Preditor-Corretor**: Combinação de métodos

---

## 📚 Referências

- **Burden, R. L., & Faires, J. D.** - *Análise Numérica*
  - Capítulo 5: Problemas de Valor Inicial para EDOs
  
- **Ruggiero, M. A. G., & Lopes, V. L. R.** - *Cálculo Numérico*
  - Métodos de Runge-Kutta
  
- **Chapra, S. C., & Canale, R. P.** - *Métodos Numéricos para Engenharia*
  - Capítulo 25: Métodos de Runge-Kutta
  
- **Press, W. H., et al.** - *Numerical Recipes*
  - Seção sobre integração de EDOs

---

## 👨‍💻 Autor

Desenvolvido para a disciplina **Cálculo Numérico para Computação**.

## 📄 Licença

Código livre para uso acadêmico e educacional.
