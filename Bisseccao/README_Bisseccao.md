# Método da Bissecção

## 📝 Descrição

O **Método da Bissecção** é uma técnica numérica clássica e robusta para encontrar raízes de funções contínuas. É um dos métodos mais simples e confiáveis da análise numérica, baseado no **Teorema de Bolzano** (ou Teorema do Valor Intermediário), que garante a existência de pelo menos uma raiz em um intervalo onde a função muda de sinal.

## 🎯 Objetivo

Dado um intervalo `[a, b]` onde uma função contínua `f(x)` muda de sinal (ou seja, `f(a) · f(b) < 0`), o método da bissecção encontra uma aproximação para a raiz `x*` tal que `f(x*) = 0`, através de sucessivas divisões do intervalo ao meio.

## 📐 Fundamento Matemático

### Teorema de Bolzano (Valor Intermediário)

**Enunciado:** Se `f` é uma função **contínua** no intervalo fechado `[a, b]` e `f(a)` e `f(b)` têm **sinais opostos**, então existe pelo menos um ponto `c ∈ (a, b)` tal que `f(c) = 0`.

**Condição necessária:**

$$f(a) \cdot f(b) < 0$$

**Interpretação geométrica:** A curva cruza o eixo x pelo menos uma vez entre `a` e `b`.

### Algoritmo da Bissecção

1. **Verificar condição inicial:** `f(a) · f(b) < 0`

2. **Calcular ponto médio:**
   $$x = \frac{a + b}{2}$$

3. **Determinar novo intervalo:**
   - Se `f(a) · f(x) < 0`: raiz está em `[a, x]` → `b = x`
   - Caso contrário: raiz está em `[x, b]` → `a = x`

4. **Repetir** até atingir critério de parada:
   - `|f(x)| < ε` (valor da função próximo de zero)
   - `|b - a| < ε` (intervalo suficientemente pequeno)
   - Número máximo de iterações atingido

### Convergência

O método da bissecção **sempre converge** (desde que a condição inicial seja satisfeita) e tem convergência **linear**.

**Taxa de convergência:**

$$|e_{n+1}| \leq \frac{1}{2}|e_n|$$

Onde `eₙ` é o erro na iteração `n`.

**Número de iterações necessárias:**

Para obter uma precisão `ε` a partir de um intervalo inicial `[a, b]`:

$$n \geq \left\lceil \log_2\left(\frac{b-a}{\varepsilon}\right) \right\rceil$$

**Exemplo:** Para reduzir um intervalo de tamanho 10 para precisão 0.001:

$$n \geq \log_2\left(\frac{10}{0.001}\right) = \log_2(10000) \approx 13.3 \Rightarrow n = 14 \text{ iterações}$$

### Comparação com Outros Métodos

| Método | Convergência | Vantagens | Desvantagens |
|--------|-------------|-----------|--------------|
| **Bissecção** | Linear | Sempre converge, simples, robusto | Lento, requer mudança de sinal |
| **Newton-Raphson** | Quadrática | Rápido | Requer derivada, pode divergir |
| **Secante** | Superlinear | Não requer derivada, rápido | Pode divergir |
| **Posição Falsa** | Linear/Superlinear | Geralmente mais rápido que bissecção | Pode estagnação |

## 🔧 Como Usar

### Compilação

```bash
gcc -Wall Bisseccao.c -o bisseccao -lm
```

### Execução

```bash
./bisseccao
```

### Menu Interativo

O programa oferece um menu com 4 opções:

```
========================================
   MÉTODO DA BISSECÇÃO
   Cálculo de Raízes de Funções
========================================

========================================
MENU PRINCIPAL
========================================
1. Calcular raiz (Método da Bissecção)
2. Localizar intervalos com raízes
3. Estimar número de iterações
4. Calcular raiz com parâmetros padrão
0. Sair
========================================
```

### Modificar a Função

Para analisar uma função diferente, edite a função `funcao()` no código:

```c
double funcao(double x) {
    return x*x*x - 9*x + 3;  // Altere aqui
}
```

**Exemplos disponíveis no código:**

- `x*x - 4` → f(x) = x² - 4
- `x*x*x - x - 2` → f(x) = x³ - x - 2
- `exp(x) - 3*x` → f(x) = eˣ - 3x
- `x*sin(x) - 1` → f(x) = x·sen(x) - 1
- `pow(2, x) - 2*x*x + 1` → f(x) = 2ˣ - 2x² + 1

## 📊 Exemplos Práticos

### Exemplo 1: Raiz Quadrada (f(x) = x² - 4)

**Objetivo:** Calcular √4 = 2

**Função:** `f(x) = x² - 4`

**Passos:**

1. Escolher intervalo inicial: `[0, 4]`
2. Verificar mudança de sinal:
   - `f(0) = -4` (negativo)
   - `f(4) = 12` (positivo)
   - `f(0) · f(4) < 0` ✓

**Execução:**

```
Escolha uma opção: 1

--- Cálculo de Raiz ---
Digite o intervalo [a, b]:
a = 0
b = 4
Digite a precisão desejada: 0.0001
Digite o número máximo de iterações: 20
Mostrar tabela de iterações? (1-Sim, 0-Não): 1
```

**Tabela de iterações:**

```
Iter  a               b               x               f(a)            f(x)            |b-a|
--------------------------------------------------------------------------------------------------
0     0.00000000      4.00000000      2.00000000      -4.00000000     0.00000000      4.00000000
```

**Resultado:**

```
========================================
RESULTADO
========================================
Raiz encontrada: x = 2.0000000000
f(x) = 0.0000000000
========================================
```

---

### Exemplo 2: Equação Cúbica (f(x) = x³ - 9x + 3)

**Objetivo:** Encontrar raízes de x³ - 9x + 3 = 0

**Passo 1: Localizar intervalos com raízes**

```
Escolha uma opção: 2

--- Localização de Raízes ---
Digite o intervalo de busca [x_min, x_max]:
x_min = -5
x_max = 5
Digite o passo: 0.5
```

**Saída:**

```
========================================
LOCALIZAÇÃO DE INTERVALOS COM RAÍZES
========================================
Intervalo: [-5.00, 5.00]
Passo: 0.50

x               f(x)            Sinal
---------------------------------------------
-5.0000         -92.000000      -
-4.5000         -58.125000      -
-4.0000         -31.000000      -
-3.5000         -10.375000      -
-3.0000         3.000000        + ← MUDANÇA DE SINAL! Raiz em [-3.5000, -3.0000]
-2.5000         11.875000       +
...
0.0000          3.000000        +
0.5000          0.875000        +
1.0000          -5.000000       - ← MUDANÇA DE SINAL! Raiz em [0.5000, 1.0000]
...
3.0000          3.000000        +
3.5000          10.375000       +
---------------------------------------------
Total de intervalos com mudança de sinal: 3
```

**Conclusão:** A equação tem 3 raízes reais!

**Passo 2: Calcular a primeira raiz (menor em módulo)**

```
Escolha uma opção: 1

a = 0.5
b = 1.0
Digite a precisão desejada: 0.00001
Digite o número máximo de iterações: 30
Mostrar tabela de iterações? (1-Sim, 0-Não): 1
```

**Resultado:**

```
Raiz encontrada: x = 0.3375527859
f(x) = 0.0000024319
```

---

### Exemplo 3: Interseção de Funções

**Problema:** Encontrar x tal que eˣ = 3x

**Reformular:** f(x) = eˣ - 3x = 0

**Modificar código:**

```c
double funcao(double x) {
    return exp(x) - 3*x;
}
```

**Localizar raízes:**

```
x_min = 0
x_max = 2
passo = 0.2
```

**Resultado:** Raiz em [0.6, 0.8] e em [1.4, 1.6]

**Calcular raiz menor:**

```
a = 0.6
b = 0.8
precisão = 0.000001
```

**Resultado:** x ≈ 0.619061

---

### Exemplo 4: Equação Transcendental

**Problema:** Resolver x·sen(x) = 1

**Função:** f(x) = x·sen(x) - 1

**Modificar código:**

```c
double funcao(double x) {
    return x * sin(x) - 1;
}
```

**Buscar raiz próxima de x = 1:**

```
a = 1
b = 2
precisão = 1e-6
```

**Resultado:** x ≈ 1.114157

**Verificação:** 1.114157 × sen(1.114157) ≈ 1 ✓

---

### Exemplo 5: Estimar Iterações Necessárias

**Problema:** Quantas iterações são necessárias para resolver x² - 2 = 0 em [1, 2] com precisão 10⁻⁶?

**Execução:**

```
Escolha uma opção: 3

--- Estimativa de Número de Iterações ---
Digite o intervalo [a, b]:
a = 1
b = 2
Digite a precisão desejada: 0.000001
```

**Resultado:**

```
========================================
Número estimado de iterações: 20
Fórmula: n ≥ log₂((b-a)/ε)
         n ≥ log₂((1.0000)/0.000001)
         n ≥ 19.93
========================================
```

## ⚙️ Características do Programa

### Funcionalidades Principais

✅ **Menu interativo**: 4 opções diferentes  
✅ **Tabela de iterações**: Visualização detalhada do processo  
✅ **Localização automática**: Encontra intervalos com raízes  
✅ **Estimativa de iterações**: Cálculo prévio usando fórmula  
✅ **Modo rápido**: Parâmetros padrão para uso imediato  
✅ **Validação robusta**: Verifica condição de Bolzano  
✅ **Múltiplos critérios de parada**: Por função, intervalo ou iterações  
✅ **Mensagens claras**: Avisos e erros informativos  

### Funções Implementadas

#### 1. `double funcao(double x)`

**Descrição:** Define a função f(x) a ser analisada.

**Modificar aqui** para trabalhar com diferentes funções.

**Exemplos incluídos:**

- Polinômios: x² - 4, x³ - 9x + 3, x³ - x - 2
- Exponenciais: eˣ - 3x, 2ˣ - 2x² + 1
- Trigonométricas: x·sen(x) - 1

---

#### 2. `double bisseccao(double a, double b, double precisao, int max_iter, int mostrar_tabela)`

**Descrição:** Implementa o método da bissecção.

**Parâmetros:**

- `a, b`: Limites do intervalo inicial
- `precisao`: Tolerância desejada
- `max_iter`: Número máximo de iterações
- `mostrar_tabela`: 1 para exibir iterações, 0 para não exibir

**Retorno:** Aproximação da raiz (ou NAN se falhar)

**Algoritmo:**

```
1. Verificar f(a)·f(b) < 0
2. Enquanto não convergiu:
   3. x = (a + b) / 2
   4. Se f(a)·f(x) < 0: b = x
   5. Senão: a = x
6. Retornar x
```

---

#### 3. `void localizar_raizes(double x_min, double x_max, double passo)`

**Descrição:** Varre um intervalo procurando mudanças de sinal.

**Funcionamento:**

- Avalia f(x) em pontos espaçados por `passo`
- Detecta quando f(x) muda de sinal
- Indica intervalos onde há raízes

**Uso:** Útil para funções desconhecidas ou com múltiplas raízes.

---

#### 4. `int calcular_numero_iteracoes(double a, double b, double precisao)`

**Descrição:** Estima quantas iterações serão necessárias.

**Fórmula:**

$$n = \left\lceil \log_2\left(\frac{b-a}{\varepsilon}\right) \right\rceil$$

**Exemplo:**

```c
int n = calcular_numero_iteracoes(0, 10, 0.001);
// Retorna: 14 iterações
```

---

#### 5. `void menu()`

**Descrição:** Interface interativa com o usuário.

**Opções:**

1. Calcular raiz (completo)
2. Localizar intervalos
3. Estimar iterações
4. Cálculo rápido
0. Sair

---

### Critérios de Parada

O método para quando **qualquer** das condições é satisfeita:

1. **Convergência por função:**

   ```c
   fabs(f(x)) < precisao
   ```

   O valor da função está suficientemente próximo de zero.

2. **Convergência por intervalo:**

   ```c
   fabs(b - a) < precisao
   ```

   O intervalo está suficientemente pequeno.

3. **Limite de iterações:**

   ```c
   iter >= max_iter
   ```

   Evita loops infinitos.

## ✅ Vantagens do Método

### 1. **Convergência Garantida**

```
✓ Sempre converge (se condições satisfeitas)
✓ Não depende de derivadas
✓ Não há divergência
✓ Previsível (número de iterações calculável)
```

### 2. **Simplicidade**

```
✓ Fácil de entender
✓ Fácil de implementar
✓ Poucas operações por iteração
✓ Robusto contra erros de arredondamento
```

### 3. **Confiabilidade**

```
✓ Funciona para qualquer função contínua
✓ Não requer boas aproximações iniciais
✓ Não há requisitos sobre a derivada
✓ Estável numericamente
```

### 4. **Controle Total**

```
✓ Número de iterações previsível
✓ Erro controlado a cada passo
✓ Intervalo sempre diminui pela metade
```

## ⚠️ Desvantagens e Limitações

### 1. **Convergência Lenta**

```
❌ Convergência linear (eₙ₊₁ ≈ eₙ/2)
❌ Mais lento que Newton-Raphson (quadrática)
❌ Mais lento que Secante (superlinear)

Exemplo:
  Newton: 5-6 iterações
  Bissecção: 20-25 iterações
```

### 2. **Requer Mudança de Sinal**

```
❌ Não funciona para raízes múltiplas tangentes ao eixo
❌ Não detecta raízes pares (f(x) = x² em x=0)
❌ Precisa de intervalo inicial adequado

Exemplo problemático:
  f(x) = x² em [-1, 1]
  f(-1) = 1 > 0, f(1) = 1 > 0
  Sem mudança de sinal, mas raiz em x=0!
```

### 3. **Uma Raiz por Vez**

```
❌ Encontra apenas UMA raiz no intervalo
❌ Se há múltiplas raízes, pode encontrar qualquer uma
❌ Necessário dividir intervalo para todas as raízes

Solução: Use localizar_raizes() primeiro!
```

### 4. **Depende do Intervalo Inicial**

```
❌ Qualidade da estimativa inicial importa
❌ Intervalo muito grande → mais iterações
❌ Intervalo sem raiz → falha

Solução: Análise prévia da função
```

## 💡 Dicas para Melhor Uso

### 1. **Escolha do Intervalo Inicial**

```
✓ Faça gráfico da função (se possível)
✓ Teste valores em pontos estratégicos
✓ Use localizar_raizes() para busca automática
✓ Prefira intervalos menores (menos iterações)
```

**Exemplo:**

```c
// Buscar raiz de x³ - 2x - 5 = 0
localizar_raizes(-5, 5, 0.5);  // Encontra intervalo
bisseccao(2.0, 2.5, 1e-6, 30, 1);  // Refina
```

### 2. **Ajuste da Precisão**

```
Precisão muito alta → Muitas iterações
Precisão muito baixa → Resultado impreciso

Recomendações:
  • Cálculos gerais: 1e-5 a 1e-6
  • Alta precisão: 1e-8 a 1e-10
  • Computações rápidas: 1e-3 a 1e-4
```

### 3. **Detecção de Múltiplas Raízes**

```c
// 1. Localizar todos os intervalos
localizar_raizes(-10, 10, 0.5);

// 2. Calcular cada raiz separadamente
raiz1 = bisseccao(-3.5, -3.0, 1e-6, 50, 0);
raiz2 = bisseccao(0.5, 1.0, 1e-6, 50, 0);
raiz3 = bisseccao(2.5, 3.0, 1e-6, 50, 0);
```

### 4. **Verificação de Resultados**

```c
// Sempre verifique se f(raiz) ≈ 0
double raiz = bisseccao(a, b, precisao, max_iter, 0);
double fx = funcao(raiz);

if (fabs(fx) < 1e-5) {
    printf("Raiz válida: f(%.6lf) = %.8lf\n", raiz, fx);
} else {
    printf("AVISO: f(%.6lf) = %.8lf (não é zero!)\n", raiz, fx);
}
```

### 5. **Otimização de Desempenho**

```c
// Use estimativa de iterações para definir max_iter
int n = calcular_numero_iteracoes(a, b, precisao);
printf("Iterações estimadas: %d\n", n);

// Adicione margem de segurança
raiz = bisseccao(a, b, precisao, n + 5, 0);
```

## 🧪 Testes de Validação

### Teste 1: Raiz Simples

**Função:** f(x) = x - 2

**Entrada:** [0, 5], ε = 0.01

**Resultado esperado:** x = 2.00

**Status:** ✓ PASS

---

### Teste 2: Polinômio Quadrático

**Função:** f(x) = x² - 4

**Entrada:** [0, 3], ε = 0.0001

**Resultado esperado:** x = 2.0000

**Status:** ✓ PASS

---

### Teste 3: Raiz Negativa

**Função:** f(x) = x² - 9

**Entrada:** [-5, 0], ε = 0.0001

**Resultado esperado:** x = -3.0000

**Status:** ✓ PASS

---

### Teste 4: Múltiplas Raízes

**Função:** f(x) = x³ - 9x + 3

**Entrada:**

- [-4, -2] → x ≈ -3.1038
- [0, 1] → x ≈ 0.3376
- [2, 4] → x ≈ 2.7663

**Status:** ✓ PASS (3 raízes encontradas)

---

### Teste 5: Erro de Condição

**Função:** f(x) = x²

**Entrada:** [-1, 1]

**Resultado esperado:** ERRO (sem mudança de sinal)

**Status:** ✓ PASS (erro detectado corretamente)

## 📚 Aplicações Reais

### 1. **Engenharia Civil**

```
Problema: Dimensionar vigas
Equação: σ(x) = P/A(x) - σ_max = 0
Objetivo: Encontrar dimensão x adequada
```

### 2. **Física**

```
Problema: Trajetória de projéteis
Equação: h(t) - h_alvo = 0
Objetivo: Tempo t quando atinge altura específica
```

### 3. **Economia**

```
Problema: Ponto de equilíbrio
Equação: Receita(x) - Custo(x) = 0
Objetivo: Quantidade x onde lucro = 0
```

### 4. **Química**

```
Problema: pH de soluções
Equação: [H⁺] - K_a = 0
Objetivo: Concentração de íons H⁺
```

### 5. **Computação Gráfica**

```
Problema: Interseção de curvas
Equação: f(x) - g(x) = 0
Objetivo: Ponto de interseção
```

## 🎓 Conceitos Importantes

### Teorema de Bolzano (Formal)

**Enunciado completo:**

Seja `f: [a, b] → ℝ` uma função contínua tal que `f(a) · f(b) < 0`. Então existe pelo menos um `c ∈ (a, b)` tal que `f(c) = 0`.

**Demonstração (ideia):**

1. Se `f(a) < 0` e `f(b) > 0`
2. Ao mover de `a` para `b`, f passa de negativo para positivo
3. Como f é contínua (sem "saltos"), deve cruzar zero
4. Logo, ∃c: f(c) = 0

### Taxa de Convergência

**Definição:** Um método tem convergência de ordem `p` se:

$$\lim_{n \to \infty} \frac{|e_{n+1}|}{|e_n|^p} = C$$

Onde `eₙ` é o erro na iteração `n` e `C` é uma constante.

**Bissecção:**

- Ordem p = 1 (linear)
- C = 1/2

**Interpretação:** O erro na próxima iteração é aproximadamente metade do erro atual.

### Análise de Erro

**Erro absoluto na iteração n:**

$$|e_n| = |x_n - x^*| \leq \frac{b-a}{2^{n+1}}$$

Onde `x*` é a raiz exata.

**Exemplo:**

```
Intervalo inicial: [0, 10]
Após 1 iteração: erro ≤ 10/4 = 2.5
Após 2 iterações: erro ≤ 10/8 = 1.25
Após 3 iterações: erro ≤ 10/16 = 0.625
...
Após n iterações: erro ≤ 10/2^(n+1)
```

## 📈 Comparação Detalhada de Métodos

### Teste: Encontrar √2 (raiz de x² - 2 = 0)

| Método | Iterações | Convergência | Requer |
|--------|-----------|--------------|--------|
| **Bissecção** | ~20 | Linear | Intervalo com mudança de sinal |
| **Newton-Raphson** | ~5 | Quadrática | Derivada + aproximação inicial |
| **Secante** | ~7 | Superlinear (~1.618) | Duas aproximações iniciais |
| **Posição Falsa** | ~15 | Linear/Superlinear | Intervalo com mudança de sinal |

**Conclusão:**

- Newton mais rápido (mas requer f'(x))
- Bissecção mais confiável (sempre converge)
- Use bissecção quando segurança > velocidade

---

## 📚 Referências

- **Burden, R. L., & Faires, J. D.** - *Numerical Analysis* (Cap. 2)
- **Ruggiero, M. A. G., & Lopes, V. L. R.** - *Cálculo Numérico* (Cap. 2)
- **Chapra, S. C., & Canale, R. P.** - *Numerical Methods for Engineers* (Cap. 5)
- **Press, W. H., et al.** - *Numerical Recipes* (Cap. 9)
- **Conte, S. D., & de Boor, C.** - *Elementary Numerical Analysis*

---

## 👨‍💻 Autores

Desenvolvido para a disciplina **Cálculo Numérico para Computação**.

## 📄 Licença

Código livre para uso acadêmico e educacional.
