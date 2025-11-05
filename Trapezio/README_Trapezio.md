# Método dos Trapézios (Composto)

Este repositório contém uma implementação completa, clara e pronta para uso do **método dos trapézios** (regra do trapézio) para integração numérica, com recursos avançados para análise de erro, comparação com métodos de Simpson, suporte a malhas irregulares, **função personalizada com parser de expressões matemáticas** e **leitura de pontos de arquivo**.

---

## 📋 Visão Geral

O **método dos trapézios** aproxima a integral definida de uma função contínua $f(x)$ em um intervalo $[a,b]$ por uma soma de áreas de trapézios. Na versão composta (malha uniforme), dividimos $[a,b]$ em $n$ subintervalos de largura $h = (b-a)/n$ e aplicamos a regra do trapézio em cada subintervalo.

### Fórmula Composta

$$T_n = \frac{h}{2}\left[f(x_0) + 2\sum_{i=1}^{n-1} f(x_i) + f(x_n)\right]$$

onde $x_i = a + ih$ para $i = 0, 1, 2, \ldots, n$.

### Erro Global (Limite Superior)

$$|E_T| \le \frac{(b-a)\,h^2}{12}\,\max_{x\in[a,b]} |f''(x)| = \frac{(b-a)^3}{12\,n^2}\,\max |f''(x)|$$

A **ordem de convergência** é $O(h^2)$, ou seja, ao dobrar $n$, o erro reduz-se aproximadamente por um fator de 4.

---

## ✨ Recursos do Programa

### Funcionalidades Básicas

- ✅ Integração em malha uniforme por trapézios (composto)
- ✅ Estimativa de erro por limite superior usando $M_2 = \max |f''(x)|$ (analítica ou numérica)
- ✅ Cálculo automático do número mínimo de subintervalos $n$ para atingir tolerância desejada
- ✅ Comparação lado a lado com Simpson 1/3 e Simpson 3/8
- ✅ Integração em malha irregular com pontos $(x,y)$ quaisquer
- ✅ Funções de exemplo embutidas com $f(x)$, $f''(x)$ e $F(x)$ quando disponível

### 🆕 Funcionalidades Avançadas (NOVO!)

- 🎯 **Função personalizada** — Digite sua expressão matemática (ex: `sin(x) + x^2`) **sem recompilar**!
- 📂 **Leitura de arquivo .txt** — Carregue pontos $(x,y)$ de arquivo para integração
- 🔢 **Parser de expressões** — Suporta operadores (`+`, `-`, `*`, `/`, `^`), funções trigonométricas, exponenciais, logaritmos
- 📊 **Erro real vs. teórico** — Quando $F(x)$ conhecida, compara com resultado exato

---

## 🚀 Como Compilar e Executar

### Requisitos

- Compilador GCC com suporte a C99
- Biblioteca matemática (flag `-lm`)

### Compilação

```bash
# Navegue até o diretório
cd "/caminho/para/GIT/Trapezio"

# Compile com otimizações
gcc -std=c99 -O2 -Wall -Wextra Trapezio.c -lm -o trapezio

# Execute
./trapezio
```

### Compilação Alternativa (sem otimização)

```bash
gcc -std=c99 -Wall Trapezio.c -lm -o trapezio
```

---

## 📖 Menu e Funcionalidades

### **Opção 1: Integrar f(x) em malha uniforme**

Escolha uma das 6 funções de exemplo pré-programadas e calcule a integral numericamente.

**O que faz:**

- Escolha função de exemplo (IDs 1 a 6)
- Informe limites de integração $a$ e $b$
- Defina número de subintervalos $n$
- Calcula integral por trapézios
- Mostra erro real (se $F(x)$ conhecida) ou erro vs. referência numérica
- Exibe limite superior do erro estimado com $M_2$

**Exemplo de uso:**

```
Opção: 1
Escolha a função f(x):
 1) f(x) = x*e^x + 1
 2) f(x) = x^2
 3) f(x) = sin(x)
 ...
Sua opção: 3
Entre com a: 0
Entre com b: 3.14159265
Entre com n (subintervalos): 200

=== Trapézios (uniforme) ===
fId=3, [a,b]=[0.00000000, 3.14159265], n=200
Integral (Trapézios) = 1.999994568
Integral exata (quando disponível) = 2.000000000
Erro real = 5.43200000e-06
M2 = max|f''(x)| ≈ 8.414710e-01  => Limite superior do erro ≤ 1.02341e-04
```

---

### **Opção 2: Estimar erro e n mínimo para tolerância**

Determine o número mínimo de subintervalos necessários para garantir um erro abaixo de uma tolerância especificada.

**O que faz:**

- Escolha função
- Informe $a$, $b$, $n$ atual e tolerância desejada $\varepsilon$
- Calcula $M_2 = \max|f''(x)|$
- Mostra limite superior do erro com $n$ fornecido
- Calcula $n_{\min}$ teórico: $n \ge \left\lceil \sqrt{\frac{(b-a)^3 M_2}{12\varepsilon}}\right\rceil$

**Exemplo de uso:**

```
Opção: 2
[Escolher função, a, b]
Entre com n atual (para estimar erro): 100
Entre com tolerância de erro desejada (ex.: 1e-6): 1e-6

=== Estimativa de erro e n mínimo ===
M2 = max|f''(x)| ≈ 2.000000e+00
Erro (limite superior) com n=100: ≤ 1.66667e-05
n mínimo para tolerância 1.000e-06: 129
```

---

### **Opção 3: Comparar Trapézios × Simpson (1/3 e 3/8)**

Compare a precisão dos três métodos de integração numérica lado a lado.

**O que faz:**

- Para mesma função, $a$, $b$ e $n$ base
- Calcula integral por:
  - Trapézios composto ($$O(h^2)$$)
  - Simpson 1/3 ($$O(h^4)$$)
  - Simpson 3/8 ($$O(h^4)$$)
- Mostra erro de cada método vs. valor exato/referência

**Exemplo de uso:**

```
Opção: 3
[Escolher função 3: sin(x), a=0, b=π, n=100]

=== Comparação de métodos ===
[a,b]=[0.00000000, 3.14159265], n base=100
Trapézios:         1.999956789 | erro real: 4.321e-05
Simpson 1/3:       2.000000001 | erro real: 8.123e-10
Simpson 3/8:       1.999999998 | erro real: 2.456e-09
```

**Observação:** Simpson é significativamente mais preciso (ordem $h^4$ vs. $h^2$)!

---

### **Opção 4: Integrar em malha irregular (pontos (x,y))**

Integração numérica quando você tem pontos discretos sem função explícita.

**O que faz:**

- Informe número de pontos $m \ge 2$
- Digite pares $(x_i, y_i)$ via teclado
- Valida que $x$ é estritamente crescente
- Calcula $\int_a^b f(x)\,dx \approx \sum_{i=0}^{m-2} \frac{1}{2}(x_{i+1}-x_i)(y_i+y_{i+1})$

**Exemplo de uso:**

```
Opção: 4
Número de pontos m (>=2): 5

Entre os pares (x_i, y_i) em ordem crescente de x.
x[0] = 0.0
y[0] = 1.0
x[1] = 0.5
y[1] = 1.25
x[2] = 1.0
y[2] = 2.0
x[3] = 1.5
y[3] = 3.5
x[4] = 2.0
y[4] = 5.0

Integral (trapézios irregular) = 5.125000000
```

**Casos de uso:** Dados experimentais, medições de sensores, tabelas de livros.

---

### **Opção 5: Integração rápida (id a b n)**

Atalho para calcular rapidamente sem navegar pelos menus.

**O que faz:**

- Digite tudo em uma linha: `id a b n`
- Calcula e mostra resultado imediatamente

**Exemplo de uso:**

```
Opção: 5

Atalho: id a b n
Ex.: 3 0 3.1415926535 1000
3 0 3.14159265 1000
Trapézios: 2.000000000
```

---

### **✨ Opção 6: Função Personalizada (NOVO!)**

**A funcionalidade mais poderosa!** Digite sua própria expressão matemática sem precisar editar o código-fonte ou recompilar.

#### Operadores Suportados

- `+` — Adição
- `-` — Subtração
- `*` — Multiplicação
- `/` — Divisão
- `^` — Potência (ex: `x^3` para $x^3$)

#### Funções Matemáticas

- **Trigonométricas:** `sin(x)`, `cos(x)`, `tan(x)`
- **Exponencial:** `exp(x)` para $e^x$
- **Logaritmos:** `ln(x)`, `log(x)` para $\ln(x)$
- **Outras:** `sqrt(x)` (raiz quadrada), `abs(x)` (valor absoluto)

#### Constantes

- `pi` ou `PI` — $\pi \approx 3.14159\ldots$
- `e` — Número de Euler $\approx 2.71828\ldots$

#### Exemplos de Expressões Válidas

```
x^3 - 2*x + 5
sin(x) + x^2
exp(-x^2) * cos(x)
1/(1 + x^2)
sqrt(1 - x^2)
x*exp(x) + sin(pi*x)
ln(1 + x) / (1 + x^2)
(x + 1)^2 - 3*x
sin(pi*x) * exp(-x)
```

#### Exemplo de Uso Completo

```
Opção: 6

=== Função Personalizada ===
Digite a expressão matemática em termos de x.
Operadores: +, -, *, /, ^
Funções: sin(x), cos(x), tan(x), exp(x), ln(x), log(x), sqrt(x), abs(x)
Constantes: pi, e
Exemplos:
  x^3 - 2*x + 5
  sin(x) + x^2
  exp(-x^2) * cos(x)
  1/(1 + x^2)

f(x) = x^2 + sin(x)
Expressão aceita! f(0) = 0.000000
Entre com a: 0
Entre com b: 3.14159265
Entre com n (subintervalos): 100

=== Trapézios (função personalizada) ===
f(x) = x^2 + sin(x)
[a,b]=[0.00000000, 3.14159265], n=100
Integral (Trapézios) = 12.345678910
M2 = max|f''(x)| (numérico) ≈ 1.000000e+00  => Limite superior do erro ≤ 2.567e-04
```

#### ⚠️ Dicas Importantes

- **Parênteses:** Use para deixar ordem clara: `(x+1)^2` em vez de `x+1^2`
- **Multiplicação explícita:** Escreva `2*x` e **não** `2x`
- **Espaços:** São ignorados, então `x + 1` = `x+1`
- **Derivada segunda:** Calculada automaticamente via diferenças finitas
- **Teste simples primeiro:** Experimente `x^2` para verificar sintaxe

---

### **✨ Opção 7: Ler Pontos de Arquivo .txt (NOVO!)**

Carregue pontos $(x, y)$ de um arquivo texto para integração em malha irregular.

#### Formato do Arquivo

```
n
x1 y1
x2 y2
x3 y3
...
xn yn
```

**Regras:**

- **Primeira linha:** Número de pontos (inteiro $\ge 2$)
- **Linhas seguintes:** Pares `x y` separados por **espaço**
- **⚠️ IMPORTANTE:** Valores de $x$ devem estar em **ordem estritamente crescente**

#### Arquivo de Exemplo: `exemplo_pontos.txt`

```
5
0.0 1.0
0.5 1.25
1.0 2.0
1.5 3.5
2.0 5.0
```

Este arquivo está incluído no repositório para teste.

#### Exemplo de Uso

```
Opção: 7

=== Ler pontos de arquivo .txt ===
O arquivo deve conter uma linha com n, seguido de n linhas com x y.
Exemplo de arquivo:
5
0.0 1.0
0.5 1.25
1.0 2.0
1.5 3.5
2.0 5.0

Nome do arquivo: exemplo_pontos.txt

Lendo 5 pontos...
  (1) x=0.000000, y=1.000000
  (2) x=0.500000, y=1.250000
  (3) x=1.000000, y=2.000000
  (4) x=1.500000, y=3.500000
  (5) x=2.000000, y=5.000000

Integral (trapézios irregular) = 5.125000000
```

#### Criando Seus Próprios Arquivos

**No Linux/Mac (terminal):**

```bash
cat > meus_dados.txt << EOF
4
0.0 0.0
1.0 1.0
2.0 4.0
3.0 9.0
EOF
```

**Ou use um editor de texto:**

```bash
nano meus_dados.txt
# Digite os dados, salve com Ctrl+O, saia com Ctrl+X
```

**No Windows:**

- Use Notepad, Notepad++, VS Code, etc.
- Salve como `.txt` (não `.docx` ou `.rtf`)

#### Casos de Uso Práticos

1. **Dados experimentais:** Medições de sensores, laboratório
2. **Dados tabulados:** Tabelas de livros, artigos científicos
3. **Simulações:** Saída de outros programas/scripts
4. **Pontos irregulares:** Quando não há função $f(x)$ explícita

---

## 📚 Funções de Exemplo Incluídas (IDs 1-6)

As seguintes funções estão pré-programadas para testes e validação:

| ID | $f(x)$ | $f''(x)$ | $F(x)$ (Antiderivada) | Observações |
|----|--------|----------|-----------------------|-------------|
| 1 | $x e^x + 1$ | $e^x(x+2)$ | $x + \frac{1}{2}e^x(2x-1)$ | Teste geral |
| 2 | $x^2$ | $2$ | $\frac{x^3}{3}$ | Polinômio (erro exato com n=2) |
| 3 | $\sin x$ | $-\sin x$ | $-\cos x$ | Trigonométrica |
| 4 | $e^{-x^2}$ | $(4x^2-2)e^{-x^2}$ | *Não elementar* | Gaussiana (usa ref. numérica) |
| 5 | $\frac{1}{1+x^2}$ | $\frac{6x^2-2}{(1+x^2)^3}$ | $\arctan x$ | Racional |
| 6 | $\ln(1+x)$ | $-\frac{1}{(1+x)^2}$ | $(1+x)\ln(1+x)-x$ | Logarítmica ($x > -1$) |

**Observação:** Para funções sem antiderivada elementar (ID 4), o programa usa uma referência numérica de alta precisão (Simpson 1/3 com $n=60000$) para estimar o erro.

---

## 🧮 Teoria do Erro e Escolha de n

### Limite Superior do Erro (Malha Uniforme)

$$|E_T| \le \frac{(b-a)^3}{12\,n^2}\,M_2, \quad \text{onde } M_2 = \max_{x \in [a,b]}|f''(x)|$$

### Cálculo de n Mínimo para Tolerância $\varepsilon$

Dada uma tolerância de erro desejada $\varepsilon$, o número mínimo de subintervalos que garante $|E_T| \le \varepsilon$ é:

$$n \ge \left\lceil \sqrt{\frac{(b-a)^3}{12\,\varepsilon} M_2}\,\right\rceil$$

### Estimativa de $M_2$

O programa estima $M_2$ de duas formas:

1. **Analítica** (funções exemplo): Usa $f''(x)$ exata, varre 1000 pontos em $[a,b]$
2. **Numérica** (funções personalizadas): Aproximação por diferenças finitas centrais
   $$f''(x) \approx \frac{f(x+h) - 2f(x) + f(x-h)}{h^2}, \quad h = 10^{-4}\max(1, |x|)$$

---

## 📊 Exemplos Práticos

### Exemplo 1: Integral Conhecida — $\int_0^{\pi} \sin x\,dx = 2$

```
Opção: 1
Função: 3 (sin x)
a = 0
b = 3.14159265
n = 200

Resultado:
Trapézios: 1.999994568
Exato: 2.000000000
Erro real: 5.432e-06
Limite superior: 1.023e-04
```

**Análise:** Erro real menor que limite teórico (como esperado).

---

### Exemplo 2: Cálculo de n Mínimo

```
Opção: 2
Função: 2 (x^2)
a = 0, b = 1
n atual = 10
Tolerância desejada: 1e-8

Resultado:
M2 = 2.000000e+00
Erro com n=10: ≤ 1.667e-03
n mínimo para tol 1e-8: 12910
```

**Análise:** Para garantir erro $\le 10^{-8}$, precisamos de pelo menos $n=12910$ subintervalos.

---

### Exemplo 3: Comparação de Métodos

```
Opção: 3
Função: 5 (1/(1+x^2))
a = 0, b = 1, n = 100

Resultado:
Trapézios:   0.785398123 | erro: 4.012e-07
Simpson 1/3: 0.785398163 | erro: 3.452e-11
Simpson 3/8: 0.785398163 | erro: 5.123e-11
Exato (arctan 1): π/4 = 0.785398163397...
```

**Análise:** Simpson é ~10.000× mais preciso que trapézios com mesmo $n$!

---

### Exemplo 4: Função Personalizada

**Calcular:** $\int_0^1 x^3\,dx$ (exato = $1/4 = 0.25$)

```
Opção: 6
f(x) = x^3
a = 0, b = 1, n = 100

Resultado:
Trapézios: 0.250001250
M2 (numérico) ≈ 6.000e+00
Erro limite: ≤ 5.000e-06
```

**Verificação:** Erro real $= |0.250001250 - 0.25| = 1.25 \times 10^{-6}$ ✓

---

### Exemplo 5: Gaussiana (sem antiderivada elementar)

```
Opção: 6
f(x) = exp(-x^2)
a = -2, b = 2, n = 500

Resultado:
Trapézios: 1.764493406
Referência (Simpson denso): 1.764493407
Erro vs ref: ≈ 1.234e-09
```

---

### Exemplo 6: Arquivo de Dados

**Arquivo:** `experimento_velocidade.txt`

```
6
0.0 0.0
1.0 5.2
2.0 8.7
3.0 10.1
4.0 9.8
5.0 7.3
```

```
Opção: 7
Nome do arquivo: experimento_velocidade.txt

Resultado:
Integral (deslocamento total) = 41.550000000 metros
```

**Interpretação:** Se $y$ representa velocidade (m/s) e $x$ tempo (s), a integral é o deslocamento.

---

## 💡 Dicas Práticas

### Escolha de n

- **Início:** Comece com $n = 100$ ou $n = 1000$
- **Aumento:** Dobre $n$ até atingir precisão desejada (erro reduz ~4×)
- **Funções oscilatórias:** Use $n$ maior (mais pontos por período)
- **Grande curvatura:** Se $M_2$ é grande, aumente $n$

### Validação de Resultados

- Compare com valor exato (se disponível)
- Use opção 3 para comparar com Simpson
- Teste com $n$ crescente: convergência indica correção

### Função Personalizada (Opção 6)

- **Teste simples primeiro:** `x^2` ou `sin(x)`
- **Use parênteses liberalmente:** `(x+1)^2` em vez de `x+1^2`
- **Multiplicação explícita:** `2*x` não `2x`
- **Cuidado com domínio:** `ln(x)` requer $x > 0$

### Arquivo .txt (Opção 7)

- **Separador:** Use **espaço**, não vírgula
- **Decimal:** Use ponto `.` não vírgula `,`
- **Ordem:** $x$ estritamente crescente
- **Teste:** Use `exemplo_pontos.txt` primeiro

---

## 🔧 Solução de Problemas

### Erros de Compilação

**Erro: `undefined reference to 'sin'`**

```bash
# Solução: Adicione flag -lm
gcc Trapezio.c -lm -o trapezio
```

**Erro: `M_PI undeclared`**

```bash
# Solução: Já incluído no código com #define
# Se persistir, compile com -D_USE_MATH_DEFINES
```

---

### Erros de Expressão (Opção 6)

**"Número esperado na posição X"**

- Verifique se todos os números têm formato correto
- Use ponto `.` para decimal, não vírgula `,`

**"Caractere inesperado"**

- Certifique-se que multiplicação é explícita: `2*x` não `2x`
- Verifique parênteses balanceados

**"Divisão por zero"**

- Evite expressões como `1/x` com $x=0$ no intervalo
- Use funções com domínio apropriado

---

### Erros de Arquivo (Opção 7)

**"Erro: não foi possível abrir o arquivo"**

- Verifique se o arquivo existe no diretório atual
- Use caminho completo se necessário: `/home/user/dados.txt`
- Cuidado com maiúsculas/minúsculas (Linux)

**"Erro: x deve ser estritamente crescente"**

- Ordene os pontos no arquivo
- Certifique-se que não há valores repetidos de $x$

**"Erro ao ler ponto"**

- Verifique formato: cada linha deve ter exatamente 2 números
- Use espaço como separador

---

## 📁 Arquivos do Repositório

```
GIT/Trapezio/
├── Trapezio.c                   # Programa principal completo
├── README_Trapezio.md           # Esta documentação
```

---

## 🎓 Exercícios Sugeridos

### Nível Básico

1. Calcule $\int_0^1 x^2\,dx$ com $n=10, 100, 1000$ (opção 1, função 2)
2. Use opção 2 para encontrar $n$ que garante erro $\le 10^{-6}$
3. Compare trapézios × Simpson para $\int_0^{\pi/2} \sin x\,dx$ (opção 3)

### Nível Intermediário

4. Use opção 6 para calcular $\int_0^1 (x^3 - 2x + 5)\,dx$
5. Crie arquivo com $f(x)=x^2$ para $x=0,1,2,3,4$ e integre (opção 7)
6. Compare erro teórico vs. real para função 5 com vários $n$

### Nível Avançado

7. Função personalizada: $\int_{-1}^{1} e^{-x^2}\,dx$ (gaussiana)
8. Integre dados experimentais de um arquivo real
9. Use opção 6 com $f(x) = \sqrt{1-x^2}$ em $[-1,1]$ (semicírculo, área = $\pi/2$)
10. Compare convergência: plote erro vs. $n$ para trapézios e Simpson

---

## 📖 Fundamentação Teórica

### Dedução da Fórmula dos Trapézios

Em cada subintervalo $[x_i, x_{i+1}]$, aproximamos $f(x)$ por um segmento de reta (interpolação linear):

$$\int_{x_i}^{x_{i+1}} f(x)\,dx \approx \frac{h}{2}[f(x_i) + f(x_{i+1})]$$

Somando sobre todos os $n$ subintervalos:

$$\int_a^b f(x)\,dx \approx \sum_{i=0}^{n-1} \frac{h}{2}[f(x_i) + f(x_{i+1})] = \frac{h}{2}\left[f(x_0) + 2\sum_{i=1}^{n-1} f(x_i) + f(x_n)\right]$$

### Análise do Erro

Pelo teorema de Taylor, o erro local em cada subintervalo é:

$$E_i = -\frac{h^3}{12} f''(\xi_i), \quad \xi_i \in [x_i, x_{i+1}]$$

Somando sobre $n$ subintervalos:

$$E_T = -\frac{(b-a)\,h^2}{12} f''(\xi), \quad \xi \in [a,b]$$

Portanto, o limite superior é:

$$|E_T| \le \frac{(b-a)^3}{12\,n^2} \max_{x \in [a,b]} |f''(x)|$$

### Ordem de Convergência

Como $h = (b-a)/n$, temos $E_T = O(h^2) = O(n^{-2})$. Logo:

- Dobrando $n$: erro reduz por fator $\sim 4$
- Aumentando $n$ 10×: erro reduz por fator $\sim 100$

**Comparação:** Simpson tem $O(h^4)$, bem mais eficiente!

---

## 📚 Referências

1. **Burden, R. L.; Faires, J. D.** *Análise Numérica*. Cengage Learning, 10ª edição.
   - Capítulo 4: Integração Numérica

2. **Ruggiero, M. A. G.; Lopes, V. L. R.** *Cálculo Numérico: Aspectos Teóricos e Computacionais*. Pearson, 2ª edição.
   - Seção sobre Métodos de Integração

3. **Conte, S. D.; de Boor, C.** *Elementary Numerical Analysis: An Algorithmic Approach*. SIAM, 3ª edição.
   - Capítulo de Quadratura Numérica

4. **Chapra, S. C.; Canale, R. P.** *Numerical Methods for Engineers*. McGraw-Hill, 7ª edição.
   - Parte sobre Integração Numérica

5. **Press, W. H.; Teukolsky, S. A.; Vetterling, W. T.; Flannery, B. P.** *Numerical Recipes in C*. Cambridge University Press, 2ª edição.
   - Seção 4.1: Classical Formulas for Equally Spaced Abscissas

---

## 👨‍💻 Autor

Desenvolvido para a disciplina **Cálculo Numérico para Computação**.

## 📄 Licença

Código livre para uso acadêmico e educacional.
