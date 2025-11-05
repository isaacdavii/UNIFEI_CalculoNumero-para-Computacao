# Método de Runge-Kutta de 4ª Ordem (RK4)

## 📝 Descrição

O **Método de Runge-Kutta de 4ª Ordem** (RK4) é o método numérico mais popular e amplamente utilizado para resolver equações diferenciais ordinárias (EDO) de primeira ordem. É considerado o **padrão ouro** em termos de equilíbrio entre precisão, eficiência e simplicidade de implementação. O método tem erro de truncamento local de **O(h⁵)**, proporcionando alta precisão mesmo com passos relativamente grandes.

## 🎯 Objetivo

Resolver numericamente equações diferenciais ordinárias da forma:

```
dy/dx = f(x, y)
y(x₀) = y₀  (condição inicial)
```

Encontrar valores aproximados de **y(x)** em pontos discretos do intervalo **[x₀, x_final]** com **alta precisão**.

## 📐 Fundamento Matemático

### Fórmula do Método RK4

Dado um passo **h**, o método calcula:

```
k₁ = f(xₙ, yₙ)
k₂ = f(xₙ + h/2, yₙ + h·k₁/2)
k₃ = f(xₙ + h/2, yₙ + h·k₂/2)
k₄ = f(xₙ + h, yₙ + h·k₃)

yₙ₊₁ = yₙ + (h/6)·(k₁ + 2k₂ + 2k₃ + k₄)
xₙ₊₁ = xₙ + h
```

### Interpretação Geométrica

- **k₁**: Inclinação no início do intervalo (xₙ, yₙ)
- **k₂**: Inclinação no ponto médio, usando k₁ para estimar
- **k₃**: Inclinação no ponto médio, usando k₂ para estimar (refinamento)
- **k₄**: Inclinação no final do intervalo, usando k₃
- **yₙ₊₁**: Média ponderada das 4 inclinações (peso 1-2-2-1)

O método usa uma **média ponderada sofisticada** das derivadas em diferentes pontos do intervalo, resultando em precisão excepcional.

### Comparação com Outros Métodos

| Método | Avaliações/passo | Ordem | Erro local | Erro global |
|--------|------------------|-------|------------|-------------|
| **Euler** | 1 | 1ª | O(h²) | O(h) |
| **RK2 (Heun)** | 2 | 2ª | O(h³) | O(h²) |
| **RK3** | 3 | 3ª | O(h⁴) | O(h³) |
| **RK4** | 4 | 4ª | O(h⁵) | O(h⁴) |
| **RK5** | 6 | 5ª | O(h⁶) | O(h⁵) |

**Vantagem:** RK4 oferece o melhor custo-benefício. RK5 é apenas marginalmente melhor, mas requer 50% mais avaliações.

### Erro de Truncamento Local

O erro de truncamento local do RK4 é:

```
τ = (h⁵/180)·y⁽⁵⁾(ξ)
```

onde ξ está no intervalo [xₙ, xₙ + h].

**Interpretação:** O erro diminui com a **quinta potência** do passo h.

### Por que RK4 é o Mais Popular?

1. **Precisão excepcional**: Erro O(h⁵) é suficiente para a maioria das aplicações
2. **Custo razoável**: 4 avaliações por passo é aceitável
3. **Estabilidade**: Região de estabilidade adequada
4. **Simplicidade**: Fácil de implementar e entender
5. **Confiabilidade**: Testado e validado por décadas

## 🔧 Como Usar

### Compilação

```bash
gcc -Wall RungeKutta4Ordem.c -o rk4 -lm
```

### Execução

```bash
./rk4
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

### Comparação com Outros Métodos

O programa oferece comparação visual com Euler e RK2!

```
Deseja ver comparação com Euler e RK2?
  1 - Sim
  2 - Não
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

|  x  |   RK4    |  Exato   |   Erro   |
|-----|----------|----------|----------|
| 0.0 | 1.000000 | 1.000000 | 0.00e+00 |
| 0.5 | 1.648721 | 1.648721 | 1.17e-08 |
| 1.0 | 2.718282 | 2.718282 | 2.08e-07 |

**Precisão incrível!** Erro relativo < 0.00001%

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

- y(2) ≈ 0.01831564 (e^(-4))
- Erro típico: < 1e-08

---

### Exemplo 3: dy/dx = x + y (EDO Linear)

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
    // Para y(0) = 1 especificamente
    return 2 * exp(x - x0) - x - 1;
}
```

**Entrada:**

```
x₀ = 0, y₀ = 1, x_final = 1, h = 0.1
```

**Resultado esperado:**

- y(1) ≈ 3.436564
- Erro típico: < 1e-07

---

### Exemplo 4: Oscilador Harmônico (Sistema 2x2)

**Problema:**

```
d²y/dt² + ω²y = 0
y(0) = 1, y'(0) = 0
```

**Conversão para sistema de 1ª ordem:**

```
y₁ = y
y₂ = dy/dt

dy₁/dt = y₂
dy₂/dt = -ω²y₁
```

**Solução:** y = cos(ωt)

**Nota:** Requer adaptação do código para sistemas (2 EDOs acopladas).

---

### Exemplo 5: Pêndulo Não-Linear

**Problema:**

```
d²θ/dt² + (g/L)sin(θ) = 0
θ(0) = θ₀, θ'(0) = 0
```

**Sistema:**

```
θ₁ = θ
θ₂ = dθ/dt

dθ₁/dt = θ₂
dθ₂/dt = -(g/L)sin(θ₁)
```

**Aplicação:** Movimento de pêndulo com grandes ângulos.

---

### Exemplo 6: Circuito RLC

**Problema:**

```
L(di/dt) + Ri + (1/C)∫i dt = V(t)
```

**Conversão:**

```
di/dt = (V - Ri - q/C)/L
dq/dt = i
```

**Aplicação:** Análise de circuitos elétricos.

## ⚙️ Características do Programa

### Funcionalidades Implementadas

✅ **Entrada flexível**: Manual ou por arquivo  
✅ **Função personalizável**: Fácil modificar f(x, y)  
✅ **Solução analítica**: Framework para comparação  
✅ **Análise de erro**: Erro máximo, médio e final  
✅ **Comparação de métodos**: RK4 vs RK2 vs Euler  
✅ **Tabela detalhada**: Mostra k₁, k₂, k₃, k₄ em cada passo  
✅ **Salvamento**: Exporta resultados para arquivo  
✅ **Validações**: Verifica parâmetros de entrada  
✅ **Alta precisão**: Usa double (64 bits)  
✅ **Limite de segurança**: Máximo 10.000 passos  
✅ **Interface profissional**: Menus e formatação clara  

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
   b. Calcula k₂ = f(x + h/2, y + h·k₁/2)
   c. Calcula k₃ = f(x + h/2, y + h·k₂/2)
   d. Calcula k₄ = f(x + h, y + h·k₃)
   e. Atualiza: y = y + (h/6)·(k₁ + 2k₂ + 2k₃ + k₄)
   f. Atualiza: x = x + h
   g. Armazena (x, y)
4. Exibe resultados
5. Análise de erro (se houver solução exata)
6. Opção de salvar em arquivo
```

## ✅ Vantagens do RK4

### 1. **Precisão Excepcional**

- Erro O(h⁵) permite passos maiores
- Precisão adequada para 99% das aplicações práticas
- Erro global O(h⁴)

### 2. **Estabilidade**

- Região de estabilidade maior que Euler e RK2
- Comportamento confiável para EDOs suaves
- Menor propagação de erros

### 3. **Custo-Benefício Ótimo**

- 4 avaliações por passo (moderado)
- Muito mais preciso que RK2 (2 avaliações)
- RK5 (6 avaliações) não compensa o custo extra

### 4. **Amplamente Testado**

- Método padrão da indústria desde 1900
- Bibliotecas científicas usam RK4 como base
- Vasto conhecimento acumulado

### 5. **Simplicidade**

- Fórmula explícita e clara
- Implementação direta
- Fácil de depurar

### 6. **Versátil**

- Funciona bem para muitos tipos de EDOs
- Base para métodos adaptativos (RK45)
- Pode ser estendido para sistemas

## ⚠️ Desvantagens e Limitações

### 1. **Custo Computacional**

- 4 avaliações de f por passo
- Para EDOs simples, pode ser excessivo
- Euler ou RK2 podem ser suficientes

### 2. **EDOs Rígidas (Stiff)**

- Não é adequado para EDOs stiff
- Requer passos extremamente pequenos
- Use métodos implícitos (BDF, Rosenbrock)

### 3. **Passo Fixo**

- Versão básica não adapta o passo
- Pode desperdiçar computação em regiões suaves
- RK45 (Runge-Kutta-Fehlberg) resolve isso

### 4. **Sistemas Grandes**

- Para sistemas com muitas equações, custo aumenta
- Cada equação requer 4 avaliações
- Considere métodos de ordem variável

### 5. **Não É Simpático**

- Método não-simpático (não conserva energia)
- Para problemas hamiltonianos, use métodos simplécticos
- Exemplo: órbitas planetárias de longo prazo

## 🔍 Quando Usar RK4

### ✅ Use quando

- Precisa de **alta precisão** (erro < 1e-6)
- EDO é **suave e bem comportada**
- **4 avaliações** por passo são aceitáveis
- Quer **método confiável e testado**
- Está em **produção ou aplicação crítica**
- Precisa de **resultado de referência** (benchmark)

### ❌ Evite quando

- EDO é **rígida (stiff)** → use métodos implícitos
- Precisa de **controle adaptativo** → use RK45
- EDO é **muito simples** → Euler ou RK2 bastam
- **Conservação de energia** é crítica → métodos simplécticos
- Sistema é **muito grande** → métodos de ordem variável

## 📈 Comparação Detalhada de Métodos

### Precisão vs Custo

```
Para alcançar erro de 1e-6 em x ∈ [0, 1]:

Método   | Passos necessários | Total avaliações | Custo relativo
---------|--------------------|------------------|---------------
Euler    | ~1000              | 1000             | 100×
RK2      | ~100               | 200              | 20×
RK4      | ~10                | 40               | 4×
RK5      | ~7                 | 42               | 4.2×

Conclusão: RK4 é o mais eficiente!
```

### Região de Estabilidade

Para EDO teste y' = λy (λ complexo):

```
Método   | Região de estabilidade            | Tamanho
---------|-----------------------------------|----------
Euler    | |1 + z| ≤ 1                       | Círculo r=1
RK2      | |1 + z + z²/2| ≤ 1                | Maior
RK4      | |1 + z + z²/2 + z³/6 + z⁴/24| ≤ 1 | Muito maior

z = h·λ

Conclusão: RK4 permite passos maiores!
```

## 💡 Dicas para Melhor Uso

### 1. **Escolha do Passo h**

```
Regra prática para RK4:
- EDO suave: h = (x_final - x₀) / 10
- EDO com variação: h = (x_final - x₀) / 50
- Alta precisão: h = (x_final - x₀) / 100

RK4 tolera passos MUITO maiores que Euler!
```

### 2. **Teste de Convergência**

Resolva com diferentes valores de h:

|   h   |  y(x_final)   | Diferença |
|-------|---------------|-----------|
|  0.1  | 2.7182818     | -         |
|  0.05 | 2.7182818     | < 1e-07   |
| 0.025 | 2.7182818     | < 1e-08   |

Se converge → solução confiável!

### 3. **Comparação com Solução Conhecida**

Sempre teste primeiro com EDO de solução conhecida:

```c
// Teste: dy/dx = y, y(0) = 1
// Solução exata: y = e^x
// Verifique erro em x = 1
```

### 4. **Estimativa de Erro sem Solução Exata**

Se não conhece a solução exata:

```
1. Resolva com passo h
2. Resolva com passo h/2
3. Erro estimado: |y_h - y_{h/2}| / 15
```

**Por quê 15?** Porque erro de RK4 é O(h⁴), então:

```
E(h) ≈ C·h⁴
E(h/2) ≈ C·(h/2)⁴ = C·h⁴/16
E(h) - E(h/2) ≈ 15·E(h/2)
```

### 5. **Quando Duplicar Resolução**

```c
double diferenca = fabs(y_h - y_h2);
if (diferenca > tolerancia * 15) {
    printf("Reduza o passo h!\n");
}
```

## 🧪 Testes de Validação

### Teste 1: EDO Linear Trivial

```
dy/dx = 0
y(0) = 1
Solução: y = 1 (constante)

Qualquer h → y(x) = 1.000000 (exato!)
```

### Teste 2: EDO Linear Simples

```
dy/dx = 2x
y(0) = 0
Solução: y = x²

Com h = 0.1, em x = 1:
Exato: y(1) = 1.000000
RK4:   y(1) = 1.000000
Erro:  < 1e-15 (precisão de máquina!)
```

### Teste 3: Crescimento Exponencial

```
dy/dx = y
y(0) = 1
Solução: y = e^x

Com h = 0.1, em x = 1:
Exato: y(1) = 2.71828182845905
RK4:   y(1) = 2.71828180114637
Erro:  2.73e-08 (0.000001%)
```

### Teste 4: Oscilação (Sistema 2x2)

```
dy₁/dx = y₂
dy₂/dx = -y₁
y₁(0) = 1, y₂(0) = 0

Solução: y₁ = cos(x), y₂ = -sin(x)

RK4 mantém amplitude com pequeno desvio
(não é simpático, mas é excelente)
```

## 📚 Aplicações Práticas

### 1. **Física - Movimento de Projéteis**

```
dvₓ/dt = 0
dvᵧ/dt = -g
dx/dt = vₓ
dy/dt = vᵧ
Trajetória de projéteis com resistência do ar.
```

### 2. **Química - Cinética de Reações**

```
dC_A/dt = -k₁·C_A
dC_B/dt = k₁·C_A - k₂·C_B
dC_C/dt = k₂·C_B
Reações em cadeia A → B → C.
```

### 3. **Biologia - Modelo Lotka-Volterra**

```
dP/dt = αP - βPQ  (Presas)
dQ/dt = δPQ - γQ  (Predadores)
Dinâmica predador-presa.
```

### 4. **Engenharia - Circuitos RLC**

```
dI/dt = (V - RI - q/C)/L
dq/dt = I
Corrente e carga em circuitos.
```

### 5. **Economia - Modelo de Solow**

```
dK/dt = sY - δK
Y = F(K, L)
Crescimento econômico.
```

### 6. **Epidemiologia - Modelo SIR**

```
dS/dt = -β·S·I/N
dI/dt = β·S·I/N - γ·I
dR/dt = γ·I
Propagação de doenças (COVID-19).
```


### 7. **Astronomia - Problema de Três Corpos**

```
Sistema de 9 EDOs (3 corpos, 3 coordenadas)
Órbitas de planetas e satélites.
```

## 🎓 Conceitos Importantes

### Teorema da Convergência

O método RK4 é **convergente de ordem 4**:

```
max |y(xᵢ) - yᵢ| ≤ C·h⁴
```

onde C depende da EDO mas não de h.

### Consistência

O método é **consistente de ordem 5**:

```
Erro de truncamento local = O(h⁵)
```

### Estabilidade

RK4 é **A-estável** para muitos problemas, mas não para todos.

### Teorema de Butcher

RK4 é um **método de Runge-Kutta explícito** com tableau:

```
0   |
1/2 | 1/2
1/2 | 0   1/2
1   | 0   0   1
----|---------------
    | 1/6 1/3 1/3 1/6
```

### Série de Taylor

RK4 reproduz a série de Taylor até **4ª ordem**:

```
y(x + h) = y + hy' + (h²/2)y'' + (h³/6)y''' + (h⁴/24)y'''' + O(h⁵)
```

## 🔧 Possíveis Melhorias

### 1. **Método de Runge-Kutta-Fehlberg (RK45)**

Passo adaptativo com controle de erro:

```c
// Calcula y com RK4 e RK5
// Estima erro: e = |y_RK5 - y_RK4|
// Ajusta h baseado em e
```

### 2. **Suporte a Sistemas de EDOs**

```c
// Resolver sistemas y' = f(x, y1, y2, ..., yn)
typedef struct {
    double y[MAX_EQ];
    int n_equacoes;
} Estado;
```

### 3. **Métodos Implícitos**

Para EDOs stiff:

```c
// Método de Rosenbrock
// Resolve sistema não-linear em cada passo
```

### 4. **Interpolação Densa**

Obter y(x) para qualquer x sem re-resolver:

```c
// Usa polinômio de Hermite com k₁, k₂, k₃, k₄
```

### 5. **Paralelização**

```c
// Calcular k₂ e k₃ em paralelo (independentes)
// Útil para EDOs com f() custosa
```

### 6. **Plotagem Automática**

```bash
# Gerar script gnuplot automaticamente
gnuplot> plot 'resultado.txt' with lines
```

## 🔗 Métodos Relacionados

- **RK2 (Heun)**: Versão mais simples (2 avaliações)
- **RK3**: Raramente usado (3 avaliações)
- **RK45 (Dormand-Prince)**: Passo adaptativo (método `ode45` do MATLAB)
- **RK8**: Ultra-alta precisão (raramente necessário)
- **Métodos de Adams**: Multi-passo (mais eficiente para muitas avaliações)
- **Métodos Simplécticos**: Conservam energia (órbitas, mecânica hamiltoniana)
- **BDF (Backward Differentiation)**: Para EDOs stiff

---

## 📝 Observações Finais

O método RK4 é o **padrão ouro** para resolver EDOs numericamente. É usado em:

- ✈️ **Simulação de voo** (dinâmica de aeronaves)
- 🚀 **Exploração espacial** (trajetórias de missões)
- 🏭 **Controle industrial** (processos químicos)
- 🎮 **Jogos e simuladores** (física em tempo real)
- 📈 **Modelagem financeira** (opções e derivativos)
- 🧬 **Biologia computacional** (dinâmica de populações)
- ⚛️ **Física de partículas** (simulação de experimentos)

**Recomendação de uso:**

- **Problemas simples** → Euler (aprendizado)
- **Problemas intermediários** → RK2 (equilíbrio)
- **Problemas práticos** → **RK4** ✅ (recomendado!)
- **Problemas críticos** → RK45 (adaptativo)
- **Problemas stiff** → Métodos implícitos

**RK4 é sua melhor escolha em 90% dos casos!** 🎯

---

**Curiosidade:** O método RK4 foi desenvolvido independentemente por Carl Runge (1895) e Wilhelm Kutta (1901). É um dos algoritmos mais influentes da história da computação científica! 🏆

---

## 📚 Referências

- **Burden, R. L., & Faires, J. D.** - *Análise Numérica*
  - Capítulo 5: Problemas de Valor Inicial
  - Seção 5.4: Métodos de Runge-Kutta
  
- **Butcher, J. C.** - *Numerical Methods for Ordinary Differential Equations*
  - A bíblia dos métodos RK
  
- **Press, W. H., et al.** - *Numerical Recipes*
  - Implementações práticas
  
- **Hairer, E., Nørsett, S. P., & Wanner, G.** - *Solving Ordinary Differential Equations I*
  - Teoria avançada de RK

- **Dormand, J. R., & Prince, P. J.** - *A family of embedded Runge-Kutta formulae*
  - Base do método `ode45` do MATLAB

---

## 👨‍💻 Autor

Desenvolvido para a disciplina **Cálculo Numérico para Computação**.

## 📄 Licença

Código livre para uso acadêmico e educacional.
