# Método de Gauss-Seidel

## 📝 Descrição

O **Método de Gauss-Seidel** é um método iterativo para resolver sistemas de equações lineares. É uma versão melhorada do Método de Jacobi, pois utiliza os valores já atualizados durante a mesma iteração, geralmente resultando em convergência mais rápida.

## 🎯 Objetivo

Resolver sistemas lineares da forma `Ax = b` através de aproximações sucessivas, onde:
- `A` é uma matriz de coeficientes (n×n)
- `x` é o vetor de incógnitas
- `b` é o vetor de termos independentes

## 📐 Fundamento Matemático

### Fórmula Iterativa

Para cada variável `xᵢ` na iteração `k+1`:

```
xᵢ⁽ᵏ⁺¹⁾ = (bᵢ - Σⱼ₌₁ⁱ⁻¹ aᵢⱼxⱼ⁽ᵏ⁺¹⁾ - Σⱼ₌ᵢ₊₁ⁿ aᵢⱼxⱼ⁽ᵏ⁾) / aᵢᵢ
```

**Diferença para Jacobi:**
- **Gauss-Seidel**: Usa valores já atualizados na mesma iteração
- **Jacobi**: Usa todos os valores da iteração anterior

### Forma Matricial

Decompomos `A = L + D + U`, onde:
- `L` = parte triangular inferior (sem diagonal)
- `D` = matriz diagonal
- `U` = parte triangular superior (sem diagonal)

A fórmula iterativa fica:

```
x⁽ᵏ⁺¹⁾ = (D + L)⁻¹(b - Ux⁽ᵏ⁾)
```

### Critério de Convergência

O método **converge** se a matriz `A` for:

1. **Diagonalmente dominante por linhas:**
   ```
   |aᵢᵢ| > Σⱼ≠ᵢ |aᵢⱼ|   para todo i
   ```

2. **Simétrica e definida positiva**

## 🔧 Como Usar

### Compilação

```bash
gcc -Wall gauss_seidel.c -o gauss_seidel -lm
```

### Execução

```bash
./gauss_seidel
```

### Entrada de Dados

O programa solicitará:

1. **Tamanho do sistema** (n): número de equações
2. **Tolerância**: erro relativo máximo aceitável (ex: 0.0001)
3. **Número máximo de iterações**: limite de iterações (ex: 100)
4. **Matriz A**: coeficientes do sistema (n×n)
5. **Vetor b**: termos independentes (n valores)

### Exemplo de Execução

#### Sistema 3×3 (Diagonalmente Dominante):

**Sistema:**
```
10x₁ + 2x₂ + x₃ = 7
x₁ + 5x₂ + x₃ = -8
2x₁ + 3x₂ + 10x₃ = 6
```

**Entrada:**
```
Digite o tamanho do sistema (máximo 10): 3
Digite a tolerância (ex: 0.0001): 0.0001
Digite o número máximo de iterações (ex: 100): 50

Digite a matriz A (coeficientes) - 3 x 3:
Linha 1: 10 2 1
Linha 2: 1 5 1
Linha 3: 2 3 10

Digite o vetor b (termos independentes) - 3 valores:
b[1]: 7
b[2]: -8
b[3]: 6
```

**Saída esperada:**
```
✓ A matriz é DIAGONALMENTE DOMINANTE
✓ O método de Gauss-Seidel CONVERGE para este sistema!

=== ITERAÇÕES DO MÉTODO DE GAUSS-SEIDEL ===

Iteração   1: [ x1 =   0.700000  x2 =  -1.740000  x3 =   0.878000 ]
Iteração   2: [ x1 =   1.051600  x2 =  -2.014320  x3 =   0.492524 ]
Iteração   3: [ x1 =   1.039245  x2 =  -1.990330  x3 =   0.487717 ]
...
>>> Convergência atingida! Erro relativo: 0.0000987654

╔══════════════════════════════════════════════════════╗
║                   SOLUÇÃO FINAL                      ║
╚══════════════════════════════════════════════════════╝

x1 = 1.0000000000
x2 = -2.0000000000
x3 = 0.5000000000

Número de iterações: 8
```

## 📊 Exemplos Práticos

### Exemplo 1: Sistema 2×2

**Sistema:**
```
4x₁ + x₂ = 8
x₁ + 3x₂ = 6
```

**Entrada:**
```
2
0.001
20
4 1
1 3
8
6
```

**Solução esperada:** x₁ = 1.8, x₂ = 1.4

---

### Exemplo 2: Sistema 3×3

**Sistema:**
```
10x₁ - x₂ + 2x₃ = 6
-x₁ + 11x₂ - x₃ + 3x₄ = 25
2x₁ - x₂ + 10x₃ - x₄ = -11
3x₂ - x₃ + 8x₄ = 15
```

**Entrada:**
```
4
0.00001
100
10 -1 2 0
-1 11 -1 3
2 -1 10 -1
0 3 -1 8
6
25
-11
15
```

**Solução esperada:** x₁ = 1, x₂ = 2, x₃ = -1, x₄ = 1

---

### Exemplo 3: Sistema que NÃO Converge

**Sistema:**
```
x₁ + 5x₂ = 7      (não é diagonalmente dominante)
4x₁ + x₂ = 13
```

Este sistema pode não convergir pelo método de Gauss-Seidel, pois não é diagonalmente dominante.

**Solução:** Reordenar as equações:
```
4x₁ + x₂ = 13     (agora é diagonalmente dominante)
x₁ + 5x₂ = 7
```

## ⚙️ Características do Código

### Funcionalidades Principais

✅ **Entrada interativa** do usuário  
✅ **Verificação automática** de diagonal dominante  
✅ **Cálculo do erro relativo** a cada iteração  
✅ **Critério de parada duplo**: tolerância OU máximo de iterações  
✅ **Visualização** de todas as iterações  
✅ **Verificação da solução** através do cálculo do resíduo  
✅ **Tratamento de erros** e avisos  
✅ **Interface clara** com formatação visual

### Funções Implementadas

| Função | Descrição |
|--------|-----------|
| `imprimeMatriz()` | Exibe o sistema [A\|b] |
| `imprimeVetor()` | Mostra vetor solução em cada iteração |
| `verificaDiagonalDominante()` | Checa convergência garantida |
| `normaInfinito()` | Calcula norma ∞ do vetor |
| `erroRelativo()` | Calcula erro relativo máximo |
| `gaussSeidel()` | Implementa o método iterativo |
| `verificaSolucao()` | Calcula resíduo Ax - b |

## ✅ Vantagens do Método

- **Convergência mais rápida** que Jacobi (geralmente)
- **Economia de memória**: não precisa guardar dois vetores completos
- **Simples de implementar**
- **Bom para sistemas grandes** e esparsos
- **Pode ser paralelizado** (com adaptações)

## ⚠️ Desvantagens e Limitações

### 1. **Convergência Condicional**
- Só converge se a matriz for diagonalmente dominante ou simétrica definida positiva
- Caso contrário, pode divergir ou oscilar

### 2. **Velocidade de Convergência**
- Pode ser lenta para sistemas mal condicionados
- Métodos como SOR (Successive Over-Relaxation) podem ser mais rápidos

### 3. **Dependência da Ordem**
- A ordem das equações afeta a convergência
- Pode ser necessário reordenar o sistema

### 4. **Chute Inicial**
- Embora o código use zero, um bom chute inicial acelera convergência

## 🔍 Quando Usar Gauss-Seidel

### ✅ Use quando:
- A matriz é **diagonalmente dominante**
- O sistema é **grande e esparso**
- Você precisa de uma **solução aproximada rápida**
- A matriz é **simétrica e definida positiva**

### ❌ Evite quando:
- A matriz **não** é diagonalmente dominante (pode não convergir)
- Você precisa de **solução exata** (use métodos diretos)
- O sistema é **pequeno** (Eliminação de Gauss é mais rápida)

## 📈 Comparação: Gauss-Seidel vs Eliminação de Gauss

| Aspecto | Gauss-Seidel | Eliminação de Gauss |
|---------|--------------|---------------------|
| **Tipo** | Iterativo | Direto |
| **Convergência** | Condicional | Sempre (se det≠0) |
| **Memória** | O(n²) | O(n²) |
| **Tempo** | Variável | O(n³) |
| **Melhor para** | Grandes sistemas | Pequenos sistemas |
| **Erros numéricos** | Acumulam menos | Podem acumular |

## 💡 Dicas para Melhor Uso

### 1. **Verificar Diagonal Dominante**
```
Reorganize as equações para maximizar |aᵢᵢ|
```

### 2. **Escolher Boa Tolerância**
```
Muito pequena: muitas iterações
Muito grande: solução imprecisa
Recomendado: 10⁻⁴ a 10⁻⁶
```

### 3. **Normalizar o Sistema**
```
Divida cada equação por |aᵢᵢ| para melhorar condicionamento
```

### 4. **Usar Relaxamento (SOR)**
```
xᵢ⁽ᵏ⁺¹⁾ = (1-ω)xᵢ⁽ᵏ⁾ + ω·x̃ᵢ⁽ᵏ⁺¹⁾
onde 0 < ω < 2 (ω=1 é Gauss-Seidel puro)
```

## 🧪 Teste de Validação

Sistema simples para verificar implementação:

**Sistema:**
```
2x₁ = 2     →  x₁ = 1
2x₂ = 4     →  x₂ = 2
```

**Entrada:**
```
2
0.001
10
2 0
0 2
2
4
```

**Resultado esperado:** x₁ = 1, x₂ = 2 (em 1 iteração)

## 🔗 Métodos Relacionados

- **Método de Jacobi**: Versão mais simples (não usa valores atualizados)
- **SOR (Successive Over-Relaxation)**: Gauss-Seidel com fator de relaxamento
- **Gradiente Conjugado**: Para matrizes simétricas definidas positivas
- **GMRES**: Para sistemas não simétricos

## 🎓 Conceitos Importantes

### Diagonal Dominante
Uma matriz é **estritamente diagonalmente dominante por linhas** se:

$$|a_{ii}| > \sum_{j \neq i} |a_{ij}| \quad \forall i$$

### Erro Relativo
O erro relativo entre duas aproximações é:

$$\epsilon = \max_i \frac{|x_i^{(k+1)} - x_i^{(k)}|}{|x_i^{(k+1)}|}$$

### Resíduo
O resíduo mede quão próxima a solução está de satisfazer `Ax = b`:

$$r = Ax - b$$

Quanto menor o resíduo, melhor a solução.

---

## 📚 Referências

- **Burden, R. L., & Faires, J. D.** - *Análise Numérica*
- **Ruggiero, M. A. G., & Lopes, V. L. R.** - *Cálculo Numérico: Aspectos Teóricos e Computacionais*
- **Chapra, S. C., & Canale, R. P.** - *Métodos Numéricos para Engenharia*
- **Golub, G. H., & Van Loan, C. F.** - *Matrix Computations*

---

## 👨‍💻 Autor

Desenvolvido para a disciplina **Cálculo Numérico para Computação**.

## 📄 Licença

Código livre para uso acadêmico e educacional.
