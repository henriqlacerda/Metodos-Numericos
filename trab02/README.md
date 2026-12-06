# Métodos Numéricos I — Trabalho 02

## Tema 1 — Deslocamentos de um foguete espacial

Sistema em C++17 para resolver sistemas lineares `Ad = f` por fatoração LU e LDP e avaliar os deslocamentos das partes de um foguete, em centímetros.

O foguete explode, segundo o modelo do enunciado, quando pelo menos um deslocamento tem módulo superior a 2 cm. Um deslocamento de exatamente 2 cm não provoca explosão, mas deixa margem de segurança nula.

## Compilação e execução

Requisitos: compilador `g++` com suporte a C++17, GNU Make e bibliotecas estáticas disponíveis (Linux ou WSL).

```bash
make
./foguete
```

O programa permite escolher os dados padrão (opção 1) ou inserir manualmente `n`, `A` e `f` (opção 2). Em seguida, escolha LU (1) ou LDP (2). A entrada aceita ponto ou vírgula decimal e frações. A dimensão aceita é de 1 a 100.

A saída apresenta os deslocamentos com seis casas decimais, seus módulos, alertas, margem de segurança quando aplicável e resíduo máximo.

```bash
make run-teste  # executa as 13 verificações do gabarito
make verificar  # verifica a ligação estática (Linux)
make clean      # remove os executáveis
```

Sem Makefile, compile diretamente:

```bash
g++ -std=c++17 -Wall -Wextra -O2 -static main.cpp matriz.cpp lu.cpp ldp.cpp entrada_saida.cpp -o foguete
```

### Exemplo 1 — Sistema padrão

Execute `./foguete` e informe `1` para carregar os dados do enunciado. Depois, informe `1` para LU ou `2` para LDP. Ambos retornam os deslocamentos aproximados (1,833333; -1,166667; 0,166667) cm.

### Exemplo 2 — Sistema personalizado

Considere o sistema de duas incógnitas:

```text
A = [ 2  4 ]    f = [ 10 ]
    [ 3  9 ]        [ 21 ]
```

Execute `./foguete` e digite os valores abaixo na ordem solicitada, pressionando Enter após cada valor. A matriz é preenchida linha por linha; depois, informe as componentes de f.

```text
Dados: 1 = padrão do enunciado, 2 = digitar
Opção = 2
n (número de deslocamentos) = 2
A[1][1] = 2
A[1][2] = 4
A[2][1] = 3
A[2][2] = 9
f[1] = 10
f[2] = 21
```

O programa exibe o sistema informado. Em seguida, escolha o método:

```text
Método (1 = LU, 2 = LDP): 2
```

Resultado esperado (também válido para LU):

```text
d1 = 1.000000 cm   |d1| = 1.000000 cm
d2 = 2.000000 cm   |d2| = 2.000000 cm
[SEGURO] margem de 0.00%
maior |d_i| = 2 cm
resíduo max|Ad - f| = 0
```

O segundo deslocamento está exatamente no limite. Para executar outro sistema ou comparar os métodos, rode `./foguete` novamente.

Também é possível fornecer a mesma entrada diretamente pelo terminal, sem digitar cada valor interativamente:

```bash
printf '2\n2\n2\n4\n3\n9\n10\n21\n2\n' | ./foguete
```

A sequência contém a opção de entrada manual, n, os quatro coeficientes de A, os dois componentes de f e a opção LDP, respectivamente. Para usar LU, troque o último `2` por `1`.

## Métodos implementados

- **LU (Doolittle):** A = LU, com L triangular inferior de diagonal unitária e U triangular superior. Resolve-se Ly = f por substituição progressiva e Ud = y por substituição regressiva.
- **LDP:** obtém L e U por eliminação de Gauss sem troca de linhas. Extrai D = diag(U) e P = D⁻¹U, de modo que A = LDP. Resolve-se Ly = f, Dz = y e Pd = z. D é armazenada como vetor de elementos diagonais.
- Ambos os métodos têm custo de fatoração O(n³) e resolução triangular O(n²). Não utilizam pivotamento; pivôs com módulo inferior a 10⁻¹² causam falha. Uma matriz não singular pode exigir troca de linhas.
- A classificação usa tolerância absoluta de 10⁻⁹ cm para evitar alarmes falsos por arredondamento junto ao limite.

## Calibração — item c

Sistema padrão do enunciado:

```text
A₀ = [ 3  -2   1 ]      f₀ = [  8 ]
     [ 1  -3   4 ]           [  6 ]
     [ 9   4  -5 ]           [ 11 ]
```

Gabarito exato:

```text
L = [  1     0    0 ]    U = [ 3   -2      1   ]
    [ 1/3    1    0 ]        [ 0   -7/3    11/3]
    [  3   -30/7  1 ]        [ 0    0      54/7]

D = diag(3, -7/3, 54/7)
P = [ 1  -2/3   1/3  ]
    [ 0    1   -11/7 ]
    [ 0    0     1   ]

y = (8, 10/3, 9/7)
z = (8/3, -10/7, 1/6)
d = (11/6, -7/6, 1/6) cm
```

Determinante: -54. Todos os pivôs são não nulos. O teste automatizado passou nas 13 verificações (6 de LU e 7 de LDP).

## Experimentos — item d

Casos extraídos do relatório de Carlos Batista, *Deslocamentos do foguete por fatoração LDP*, e reproduzidos com os dois métodos.

| Caso | Matriz | Vetor f | Objetivo |
|---|---|---|---|
| A | A₀ | (8; 6; 11) | Calibração |
| B | A₀ | (16; 12; 22) | Dobrar a carga |
| C | 2A₀ | (8; 6; 11) | Dobrar os coeficientes |
| D | A₀ | (8; 5; 14) | Atingir exatamente 2 cm |
| E | A(E) | (1; 2; 3) | Pivô inicial nulo |
| F | A₀ | (8,5; 10,5; -3,5) | Deslocamento negativo crítico |

```text
A(E) = [ 0  1  0 ]
       [ 1  1  0 ]
       [ 0  0  1 ]
```

### Quadro de respostas — LU

| Caso | d1 (cm) | d2 (cm) | d3 (cm) | Resultado |
|---|---:|---:|---:|---|
| A | 1,833333 | -1,166667 | 0,166667 | Seguro (8,33%) |
| B | 3,666667 | -2,333333 | 0,333333 | Explosão: d1 e d2 |
| C | 0,916667 | -0,583333 | 0,083333 | Seguro (54,17%) |
| D | 2,000000 | -1,000000 | 0,000000 | No limite (0%) |
| E | — | — | — | Falha no primeiro pivô |
| F | 1,000000 | -2,500000 | 0,500000 | Explosão: d2 |

### Quadro de respostas — LDP

| Caso | d1 (cm) | d2 (cm) | d3 (cm) | Resultado |
|---|---:|---:|---:|---|
| A | 1,833333 | -1,166667 | 0,166667 | Seguro (8,33%) |
| B | 3,666667 | -2,333333 | 0,333333 | Explosão: d1 e d2 |
| C | 0,916667 | -0,583333 | 0,083333 | Seguro (54,17%) |
| D | 2,000000 | -1,000000 | 0,000000 | No limite (0%) |
| E | — | — | — | Falha no primeiro pivô |
| F | 1,000000 | -2,500000 | 0,500000 | Explosão: d2 |

### Comparação dos resíduos

O resíduo máximo é `max_i |(Ad)_i - f_i|`, calculado antes do arredondamento para exibição.

| Caso | LU | LDP |
|---|---:|---:|
| A | 0 | 0 |
| B | 0 | 0 |
| C | 0 | 0 |
| D | 0 | 0 |
| E | — | — |
| F | 3,55271 × 10⁻¹⁵ | 0 |

Os métodos coincidem nas seis casas decimais exibidas. A diferença no caso F é compatível com arredondamento em ponto flutuante e não demonstra superioridade geral de um método. Resíduo pequeno também não garante erro de solução pequeno em sistemas mal condicionados.

No caso E, a matriz é não singular, mas o pivô inicial é zero. Trocando manualmente as duas primeiras equações (incluindo f, que passa a (2; 1; 3)), ambos retornam d = (1; 1; 3) cm e resíduo zero. A terceira parte ultrapassa o limite. Não há troca automática de linhas no programa.

## Análise física — item e

Para o sistema padrão, o maior módulo é 11/6 cm, inferior a 2 cm. A folga absoluta é 1/6 cm e a margem relativa ao limite é (2 - 11/6)/2 × 100 = 8,33%.

**Conclusão:** o foguete não explode no sistema padrão, segundo o modelo do enunciado. Dobrar f mantendo A fixa dobra os deslocamentos e provoca explosão no caso B. Dobrar A mantendo f fixo reduz os deslocamentos à metade (caso C). O caso D é limítrofe e o caso F evidencia a importância de avaliar o módulo, independentemente do sinal. A falha numérica do caso E, por si só, não permite classificar o foguete.

## Organização dos arquivos

| Arquivo | Função |
|---|---|
| `main.cpp` | Integração, escolha do método e saída final |
| `matriz.h`, `matriz.cpp` | Tipos, tolerância, resíduo e maior módulo |
| `lu.h`, `lu.cpp` | Fatoração LU e substituições triangulares |
| `ldp.h`, `ldp.cpp` | Fatoração LDP e resolução |
| `entrada_saida.h`, `entrada_saida.cpp` | Leitura, validação e classificação |
| `teste_gabarito.cpp` | 13 verificações automatizadas |
| `Makefile` | Compilação, testes e verificação estática |
| `README.md` | Documentação do projeto |

## Divisão de responsabilidades

| Integrante | Tarefa | Item | Apresentação |
|---|---|---|---|
| Henrique (líder) | Coordenação, integração, executável estático e arquivo único de envio | — | Introdução |
| Max | LU de Doolittle, substituições e tratamento de pivô nulo | a | Metodologia LU |
| Chimecho | LDP, extração de D e P e resolução | b | Metodologia LDP |
| Diego | Entrada/saída, validação, módulos, alertas e README | Suporte a a e b | Demonstração |
| Caio | Calibração e quadro de respostas LU | c e d (LU) | Quadro LU |
| Carlos | Quadro LDP e comparação numérica LU × LDP | d (LDP) | Quadro LDP |
| Davi | Análise física, margem e sensibilidade | e | Conclusão |

## Ordem de apresentação (15 min)

| Etapa | Responsável | Tempo |
|---|---|---:|
| Introdução | Henrique | 2 min |
| Metodologia LU | Max | 2 min |
| Metodologia LDP | Chimecho | 2 min |
| Demonstração do programa | Diego | 3 min |
| Quadros LU e LDP | Caio e Carlos | 3 min (total) |
| Conclusão | Davi | 2 min |
| Folga | Grupo | 1 min |

Todos os integrantes devem participar da apresentação, conforme orientação compartilhada pela equipe.

## Checklist de entrega

- [x] LU e LDP implementados.
- [x] Entrada, saída e integração.
- [x] Calibração: 13/13 verificações aprovadas.
- [x] Quadros LU e LDP com variação de A e f.
- [x] Resultado da análise física do caso padrão.
- [x] Compilação com `-static` validada em ambiente Linux.
- [x] README atualizado.

