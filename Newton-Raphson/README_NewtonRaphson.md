# Método de Newton-Raphson

## 📝 Descrição

O **Método de Newton-Raphson** (ou simplesmente Método de Newton) é um método numérico iterativo para encontrar raízes de funções reais. É um dos métodos mais eficientes e amplamente utilizados, com convergência quadrática quando bem aplicado.

## 🎯 Objetivo

Encontrar valores de `x` tais que `f(x) = 0`, onde `f` é uma função diferenciável.

## 📐 Fundamento Matemático

O método utiliza a reta tangente à curva no ponto atual para estimar a próxima aproximação da raiz. A fórmula iterativa é:

```
x_{n+1} = x_n - f(x_n) / f'(x_n)
```

Onde:

- `x_n` é a aproximação atual
- `x_{n+1}` é a próxima aproximação
- `f(x_n)` é o valor da função no ponto `x_n`
- `f'(x_n)` é o valor da derivada no ponto `x_n`

## 🔧 Como Usar

### Compilação (Linux)

```bash
gcc -Wall -O2 NewtonRaphson.c -lm -o newton
```

### Execução

```bash
./newton
```

### Entrada de Dados

O programa solicitará:

1. **Aproximação inicial** (`x0`): Um valor próximo da raiz esperada
2. **Primeira precisão**: Tolerância para `|f(x)|`
3. **Segunda precisão**: Tolerância para `|x_{n+1} - x_n|`
4. **Número máximo de iterações**: Limite de iterações

### Exemplo de Execução

```
Entre com a aproximacao inicial: 1.5
Entre com a primeira precisao: 0.0001
Entre com a segunda precisao: 0.0001
Digite a quantidade de iteracoes: 20

Raiz encontrada em: 1.618034
Quantidade de Iteracoes: 5
```

## ✏️ Modificando a Função

Para usar o método com outra função, basta alterar as funções `funcao()` e `derivada()`:

### Exemplo 1: f(x) = x² - 4

```c
double funcao(double x){
    return x*x - 4;
}

double derivada(double x){
    return 2*x;
}
```

**Raízes esperadas:** x = ±2

### Exemplo 2: f(x) = x³ - 6x² + 11x - 6

```c
double funcao(double x){
    return x*x*x - 6*x*x + 11*x - 6;
}

double derivada(double x){
    return 3*x*x - 12*x + 11;
}
```

**Raízes esperadas:** x = 1, 2, 3

### Exemplo 3: f(x) = cos(x) - x

```c
double funcao(double x){
    return cos(x) - x;
}

double derivada(double x){
    return -sin(x) - 1;
}
```

**Raiz esperada:** x ≈ 0.739085

### Exemplo 4: f(x) = e^x - 3

```c
double funcao(double x){
    return exp(x) - 3;
}

double derivada(double x){
    return exp(x);
}
```

**Raiz esperada:** x = ln(3) ≈ 1.098612

## ⚙️ Critérios de Parada

O algoritmo para quando **qualquer** uma das condições é satisfeita:

1. `|x_{n+1} - x_n| < precisao2` (convergência da variável)
2. `|f(x_n)| < precisao1` (função próxima de zero)
3. `|f(x_{n+1})| < precisao1` (função próxima de zero na próxima iteração)
4. Número máximo de iterações atingido

## ✅ Vantagens

- **Convergência rápida**: Quadrática quando próximo da raiz
- **Simples de implementar**: Requer apenas a função e sua derivada
- **Eficiente**: Geralmente requer poucas iterações

## ⚠️ Desvantagens e Cuidados

1. **Derivada nula**: Se `f'(x_n) = 0` ou muito pequena, o método falha (divisão por zero ou valor muito grande)
2. **Escolha do x₀**: Uma má escolha inicial pode:
   - Não convergir
   - Convergir para outra raiz
   - Divergir
3. **Ciclos**: Em alguns casos raros, pode entrar em ciclos infinitos
4. **Necessita da derivada**: Deve-se conhecer e calcular `f'(x)` analiticamente

## 📊 Ordem de Convergência

- **Convergência quadrática**: Próximo da raiz, o erro aproximadamente quadruplica a cada iteração
- Isso significa que se o erro em uma iteração é `10^-2`, na próxima será aproximadamente `10^-4`, depois `10^-8`, etc.

## 🔍 Dicas para Melhor Uso

1. **Escolha um bom x₀**: Use métodos gráficos ou da bissecção para encontrar uma aproximação inicial
2. **Verifique f'(x)**: Certifique-se de que a derivada não se anula próximo à raiz
3. **Use precisões adequadas**: Não exija precisão maior que a capacidade da máquina (tipicamente `~10^-15` para double)
4. **Limite iterações**: Sempre defina um número máximo de iterações para evitar loops infinitos

---

## 📚 Referências

- **Burden, R. L., & Faires, J. D.** - *Análise Numérica*
- **Ruggiero, M. A. G., & Lopes, V. L. R.** - *Cálculo Numérico: Aspectos Teóricos e Computacionais*
- **Chapra, S. C., & Canale, R. P.** - *Métodos Numéricos para Engenharia*

---

## 👨‍💻 Autor

Desenvolvido para a disciplina **Cálculo Numérico para Computação**.

## 📄 Licença

Código livre para uso acadêmico e educacional.
