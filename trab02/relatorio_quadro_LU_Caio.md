# Quadro de resposta do LU: calibração e variação dos dados

Universidade Federal do Ceará · Métodos Numéricos I, Prof. Joaquim Bento

2º Trabalho (Sistemas de Equações), Tema 1, itens (c) e (d) para o método LU

Caio · Fortaleza, dezembro de 2026

No sistema de calibração (caso 1), o LU reproduziu o gabarito: o maior deslocamento foi 1,833333 cm, abaixo do limite de 2 cm, com margem de 8,33%. Ao variar A e f nos casos 2 a 6, o foguete passou por explosão, limite exato e deslocamento negativo, e o LU falhou no caso 5, em que o primeiro pivô é nulo.

## 1 Introdução

O Tema 1 modela os deslocamentos d₁, …, dₙ das partes de um foguete como a solução de Ad = f. Se algum |dᵢ| passar de 2 cm, o foguete explode. Os deslocamentos são avaliados em módulo, pois o sinal indica apenas a direção.

Este texto cobre dois itens do enunciado para o método LU normal. O item (c) calibra o sistema com a matriz A e o vetor f padrão. O item (d) apresenta o quadro de resposta variando A e f. O item (a), a implementação do LU, é do Max, e o item (e), a análise do foguete, é do Davi. A comparação com o LDP está no relatório do Carlos. Os casos são numerados de 1 a 6, como nos slides.

## 2 O método LU em resumo

A fatoração é do tipo sem pivotamento: A = L·U, com a diagonal de L igual a 1. A matriz U é o resultado da eliminação de Gauss, e L guarda os multiplicadores usados. As entradas são calculadas assim, com s < k:

- linha k de U: u(k,j) = a(k,j) − Σ l(k,s)·u(s,j);
- coluna k de L: l(i,k) = [a(i,k) − Σ l(i,s)·u(s,k)] / u(k,k).

O sistema é então resolvido em duas etapas simples:

1. Ly = f, de cima para baixo (substituição progressiva);
2. Ux = y, de baixo para cima (substituição regressiva), em que x é o vetor d dos deslocamentos.

A fatoração é feita uma só vez. Quando apenas f muda, só as duas substituições se repetem. Se |u(k,k)| < 10⁻¹², o pivô é considerado nulo e o programa para com a mensagem "Falha: pivô nulo".

## 3 Calibração com o sistema padrão (item c)

A matriz padrão A tem linhas (3, −2, 1), (1, −3, 4) e (9, 4, −5), e o vetor padrão é f = (8, 6, 11). Os multiplicadores são 1/3, 3 e −30/7, e resultam em

- L = [[1, 0, 0], [1/3, 1, 0], [3, −30/7, 1]]
- U = [[3, −2, 1], [0, −7/3, 11/3], [0, 0, 54/7]]

Os pivôs 3, −7/3 e 54/7 são todos diferentes de zero, e seu produto dá det(A) = −54. A substituição progressiva fornece y = (8, 10/3, 9/7), e a regressiva fornece d = (11/6, −7/6, 1/6).

| Parte | dᵢ exato | dᵢ do programa (cm) | \|dᵢ\| (cm) | Folga até 2 cm |
|---|---|---|---|---|
| 1 | 11/6 | 1,833333 | 1,833333 | 0,167 cm (8,33%) |
| 2 | −7/6 | −1,166667 | 1,166667 | 0,833 cm (41,67%) |
| 3 | 1/6 | 0,166667 | 0,166667 | 1,833 cm (91,67%) |

Na demonstração do programa, com n = 3, A e f do enunciado e método LU (opção 1), a saída mostra o resíduo máx |Ad − f| = 0 e o aviso [SEGURO], com margem de 8,33%. O teste de calibração do projeto passou em 13 de 13 verificações. Com esses dados, o foguete **não explode**, mas com pouca folga.

## 4 Sistemas testados

O caso 1 usa os dados do enunciado, e os casos 2 a 6 são variações propostas pelo grupo. Todos têm três incógnitas. No relatório do Carlos, os mesmos casos aparecem com os mesmos números.

| Caso | Matriz | Vetor f | Objetivo |
|---|---|---|---|
| 1 | A | (8, 6, 11) | Calibrar com o gabarito |
| 2 | A | (16, 12, 22) | Dobrar a carga |
| 3 | 2A | (8, 6, 11) | Dobrar os coeficientes |
| 4 | A | (8, 5, 14) | Atingir exatamente 2 cm |
| 5 | A(E) | (1, 2, 3) | Começar com pivô zero |
| 6 | A | (8,5; 10,5; −3,5) | Testar deslocamento negativo |

A(E) tem linhas (0, 1, 0), (1, 1, 0) e (0, 0, 1), de modo que a₁₁ = 0. Nos casos 4 e 6 escolhemos os deslocamentos desejados, d = (2, −1, 0) e d = (1, −2,5; 0,5), e calculamos f = A·d, para obter entradas com solução conhecida.

## 5 Quadro de resposta do LU (item d)

Deslocamentos em centímetros, conforme a saída do programa. O alerta considera o módulo de cada componente.

| Caso | Mudança | d₁ | d₂ | d₃ | Resultado |
|---|---|---|---|---|---|
| 1 | Padrão: A e f do enunciado | 1,833333 | −1,166667 | 0,166667 | Seguro, margem 8,33% |
| 2 | f dobrado: (16, 12, 22) | 3,666667 | −2,333333 | 0,333333 | Explosão: d₁ e d₂ acima de 2 cm |
| 3 | A dobrado (2A), f padrão | 0,916667 | −0,583333 | 0,083333 | Seguro, margem 54,17% |
| 4 | f = (8, 5, 14) | 2,000000 | −1,000000 | 0,000000 | No limite, margem 0% |
| 5 | A(E) com a₁₁ = 0, f = (1, 2, 3) | — | — | — | Falha no 1º pivô |
| 6 | f = (8,5; 10,5; −3,5) | 1,000000 | −2,500000 | 0,500000 | Explosão: d₂ = 2,5 cm |

O maior resíduo |Ad − f| foi zero nos casos 1 a 4 e 3,55271 × 10⁻¹⁵ no caso 6.

## 6 Leitura dos resultados

**Linearidade (casos 1, 2 e 3).** Como d = A⁻¹f, multiplicar f por um fator s multiplica d por s. Por isso, dobrar f levou d₁ de 1,833 para 3,667 cm e d₂ de −1,167 para −2,333 cm, e duas partes passaram do limite. Dobrar toda a matriz teve o efeito oposto: o LU de 2A tem o mesmo L e um U dobrado, com pivôs 6, −14/3 e 108/7 e determinante −432, e cada deslocamento caiu à metade. A margem subiu de 8,33% para 54,17%.

**Fronteira (caso 4).** Com f = (8, 5, 14), a solução é exatamente (2, −1, 0). O enunciado diz que o foguete explode se o deslocamento *passar* de 2 cm, então o caso é seguro, mas com margem zero. O programa usa uma tolerância de 10⁻⁹ para que o arredondamento não gere um alarme falso nesse limiar.

**Deslocamento negativo (caso 6).** A solução é (1, −2,5; 0,5). O sinal de d₂ só indica a direção, e o alerta usa |d₂| = 2,5 cm, que ultrapassa o limite em 0,5 cm.

**Pivô zero (caso 5).** A primeira equação dá d₂ = 1, mas a₁₁ = 0, então o LU não pode dividir pelo primeiro pivô e encerra a execução. O sistema tem solução única, pois det(A(E)) = −1. Trocando as duas primeiras equações, inclusive os termos de f, obtém-se d = (1, 1, 3) cm com resíduo zero, e a parte 3 passa do limite em 1 cm. Falta ao método um pivotamento, isto é, a troca de linhas, que o enunciado não pede.

**Comparação com o LDP.** Nos casos 1, 2, 3, 4 e 6, o LU e o LDP deram os mesmos deslocamentos. No caso 6, o resíduo do LU foi 3,55 × 10⁻¹⁵ e o do LDP foi zero. A diferença vem da ordem das operações em ponto flutuante, e um caso isolado não mostra qual método é mais preciso em geral. No caso 5, os dois falham, pois o LDP reaproveita a fatoração do LU.

## 7 Conclusão

O método LU foi calibrado com o sistema do enunciado e reproduziu d = (11/6, −7/6, 1/6) cm, com o foguete seguro e margem de 8,33%. O quadro mostrou que os deslocamentos respondem de forma linear aos dados, que o limite de 2 cm é avaliado em módulo e que 2 cm exatos ainda não explodem.

A falha do caso 5 mostra a limitação do LU sem pivotamento: a matriz é inversível, e só o método não consegue prosseguir. O pivotamento parcial resolveria o caso, mas não faz parte do LU normal pedido pelo enunciado.

## Apêndice: como reproduzir

O programa lê tudo pela entrada padrão: opção de dados (2 para digitar), n, a matriz A linha a linha, o vetor f e o método (1 para LU). Exemplo do caso 2:

```
echo "2 3  3 -2 1  1 -3 4  9 4 -5  16 12 22  1" | ./foguete
```

Fontes: enunciado do Trabalho 02 de Métodos Numéricos I, Tema 1, itens (c) e (d), apresentação do grupo, relatórios do Carlos (quadro LDP) e do Davi (análise do item e), e saídas dos executáveis `teste` e `foguete` do projeto trab02.
