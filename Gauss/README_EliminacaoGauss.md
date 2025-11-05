# Método de Eliminação de Gauss

## 📝 Descrição

O **Método de Eliminação de Gauss** é um algoritmo clássico da álgebra linear para resolver sistemas de equações lineares. O método transforma o sistema em uma forma triangular superior através de operações elementares sobre as linhas da matriz, e então aplica substituição regressiva para encontrar a solução.

## 🎯 Objetivo

Resolver sistemas lineares da forma `Ax = b`, onde:

- `A` é uma matriz de coeficientes (n×n)
- `x` é o vetor de incógnitas
- `b` é o vetor de termos independentes

## 📐 Fundamento Matemático

### Etapas do Método

**1. Eliminação (Triangularização):**

Para cada coluna `k` (de 0 até n - 2):

- Calcula o multiplicador: `m = A[i][k] / A[k][k]`
- Aplica a operação: `L[i] = L[i] - m × L[k]` para cada linha `i > k`

Resultado: matriz triangular superior

**2. Substituição Regressiva:**

```
x[n - 1] = A[n - 1][n] / A[n - 1][n - 1]

Para i = n - 2 até 0:
    x[i] = (A[i][n] - Σ(A[i][j] × x[j])) / A[i][i]
```

### Pivotamento Parcial

Para aumentar a estabilidade numérica, antes de cada eliminação:

- Encontra a linha `p` com o maior `|A[p][k]|` (em módulo) abaixo da posição atual
- Troca as linhas `k` e `p` se necessário
- Reduz erros de arredondamento e evita divisão por números muito pequenos

## 🔧 Arquivos Disponíveis

### 1. `gauss.c` - Versão Completa com Comparação

**Características:**

- ✅ Entrada interativa do usuário
- ✅ Resolve **com** e **sem** pivotamento parcial
- ✅ Compara os dois métodos lado a lado
- ✅ Mostra todas as etapas detalhadamente
- ✅ Verifica a solução calculando `Ax ≈ b`

**Quando usar:** Para estudar e comparar os efeitos do pivotamento.

### 2. `gauss_interativo.c` - Versão Simplificada

**Características:**

- ✅ Entrada interativa do usuário
- ✅ Apenas eliminação **sem** pivotamento
- ✅ Código mais simples e didático
- ✅ Ideal para aprendizado inicial

**Quando usar:** Para entender o método básico sem complicações adicionais.

## 🚀 Como Usar

### Compilação

**Para `gauss.c`:**

```bash
gcc -Wall gauss.c -o gauss -lm
```

**Para `gauss_interativo.c`:**

```bash
gcc -Wall gauss_interativo.c -o gauss_interativo -lm
```

### Execução

**Modo interativo:**

```bash
./gauss
```

**Com arquivo de entrada:**

```bash
./gauss < entrada.txt
```

### Entrada de Dados

O programa solicita:

1. **Tamanho do sistema** (n): número de equações e variáveis
2. **Matriz aumentada [A|b]**: cada linha contém n+1 valores

### Exemplo de Execução

#### Sistema 3×3

```
2x₁ + 1x₂ - 1x₃ = 8
-3x₁ - 1x₂ + 2x₃ = -11
-2x₁ + 1x₂ + 2x₃ = -3
```

**Entrada:**

```
=== ELIMINAÇÃO DE GAUSS - ENTRADA DE DADOS ===

Digite o tamanho do sistema (máximo 4): 3

Digite a matriz aumentada [A|b] (3 linhas x 4 colunas):
Formato: cada linha deve conter 4 valores separados por espaço

Linha 1: 2 1 -1 8
Linha 2: -3 -1 2 -11
Linha 3: -2 1 2 -3
```

**Saída esperada:**

```
Solução final:
x1 = 2.000000
x2 = 3.000000
x3 = -1.000000
```

## 📄 Formato de Arquivo de Entrada

Crie um arquivo `entrada.txt`:

```
3
2 1 -1 8
-3 -1 2 -11
-2 1 2 -3
```

Execute:

```bash
./gauss < entrada.txt
```

## 📊 Exemplos Práticos

### Exemplo 1: Sistema 2×2

**Sistema:**

```
3x₁ + 2x₂ = 7
x₁ + 4x₂ = 11
```

**Entrada:**

```
2
3 2 7
1 4 11
```

**Solução:** x₁ = 1, x₂ = 2.5

### Exemplo 2: Sistema 3×3

**Sistema:**

```
x₁ + 2x₂ + 3x₃ = 14
2x₁ + 5x₂ + 2x₃ = 18
3x₁ + x₂ + 5x₃ = 20
```

**Entrada:**

```
3
1 2 3 14
2 5 2 18
3 1 5 20
```

**Solução:** x₁ = 1, x₂ = 2, x₃ = 3

### Exemplo 3: Sistema 4×4

**Sistema:**

```
4x₁ - 2x₂ - 3x₃ + 6x₄ = 12
-6x₁ + 7x₂ + 6.5x₃ - 6x₄ = -6.5
x₁ + 7.5x₂ + 6.25x₃ + 5.5x₄ = 16
-12x₁ + 22x₂ + 15.5x₃ - x₄ = 17
```

**Entrada:**

```
4
4 -2 -3 6 12
-6 7 6.5 -6 -6.5
1 7.5 6.25 5.5 16
-12 22 15.5 -1 17
```

## ⚙️ Diferenças Entre as Versões

| Recurso | gauss.c | gauss_interativo.c |
|---------|---------|-------------------|
| **Pivotamento** | Com e sem | Apenas sem |
| **Comparação** | Sim | Não |
| **Tamanho máx** | 4×4 | 100×100 |
| **Verificação Ax=b** | Sim | Não |
| **Complexidade** | Média | Baixa |
| **Didático** | ★★★★★ | ★★★☆☆ |

## ✅ Vantagens do Método

- **Simples de implementar**: Algoritmo direto e intuitivo
- **Eficiente**: Complexidade O(n³) - adequado para sistemas de tamanho moderado
- **Determinístico**: Sempre produz a mesma solução (se existir)
- **Base para outros métodos**: Decomposição LU, cálculo de determinantes, inversão de matrizes

## ⚠️ Limitações e Cuidados

### 1. **Pivô Nulo ou Muito Pequeno**

- Se `A[k][k] ≈ 0`, o método falha ou gera erros numéricos grandes
- **Solução:** Use pivotamento parcial (arquivo `gauss.c`)

### 2. **Sistemas Singulares**

- Matriz não invertível (determinante = 0)
- Sistema sem solução ou com infinitas soluções
- O programa detecta e informa o erro

### 3. **Erros de Arredondamento**

- Operações com números muito diferentes em magnitude causam perda de precisão
- **Solução:** Pivotamento reduz este problema

### 4. **Sistemas Mal Condicionados**

- Pequenas mudanças nos dados geram grandes mudanças na solução
- Verificação `Ax ≈ b` ajuda a detectar problemas

## 🔍 Como Escolher Entre as Versões

### Use `gauss.c` quando

- ✅ Quiser comparar com e sem pivotamento
- ✅ Precisar de verificação da solução
- ✅ Estiver estudando estabilidade numérica
- ✅ Sistema apresentar problemas numéricos

### Use `gauss_interativo.c` quando

- ✅ Quiser código mais simples para aprender
- ✅ Sistema for bem comportado
- ✅ Não precisar de pivotamento
- ✅ Trabalhar com sistemas grandes (até 100×100)

## 📈 Complexidade Computacional

- **Eliminação:** ~n³/3 operações
- **Substituição regressiva:** ~n²/2 operações
- **Total:** O(n³)

Para n = 1000, são necessárias aproximadamente 333 milhões de operações.

## 💡 Dicas para Melhor Uso

1. **Escalonamento:** Se os coeficientes têm magnitudes muito diferentes, considere normalizar as equações
2. **Pivotamento:** Sempre prefira usar pivotamento para maior estabilidade
3. **Verificação:** Sempre confira se `Ax ≈ b` após calcular a solução
4. **Arquivo de entrada:** Use redirecionamento para testar rapidamente vários casos
5. **Saída para arquivo:** Use `./gauss > saida.txt` para salvar resultados detalhados

## 🧪 Teste de Validação

Sistema simples para verificar se o programa funciona corretamente:

```
2
1 0 1
0 1 2
```

**Solução esperada:** x₁ = 1, x₂ = 2

## 🔗 Métodos Relacionados

- **Decomposição LU:** Variação eficiente da Eliminação de Gauss
- **Gauss-Jordan:** Extensão que produz matriz identidade
- **Gauss-Seidel:** Método iterativo para sistemas grandes
- **Jacobi:** Outro método iterativo

---

## 📚 Referências

- **Burden, R. L., & Faires, J. D.** - *Análise Numérica*
- **Ruggiero, M. A. G., & Lopes, V. L. R.** - *Cálculo Numérico: Aspectos Teóricos e Computacionais*
- **Chapra, S. C., & Canale, R. P.** - *Métodos Numéricos para Engenharia*
- **Golub, G. H., & Van Loan, C. F.** - *Matrix Computations*

---

## 👨‍💻 Autores

Desenvolvido para a disciplina **Cálculo Numérico para Computação**.

## 📄 Licença

Código livre para uso acadêmico e educacional.
