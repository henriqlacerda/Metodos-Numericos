# Deslocamentos do foguete por fatoração LDP

**Carlos Batista** | Métodos Numéricos I | Trabalho 02, Tema 1, item d

No sistema de calibração, o maior deslocamento foi 1,833333 cm. LU e LDP produziram os mesmos valores nas seis casas decimais exibidas. Ao dobrar a carga, duas partes ultrapassaram o limite de 2 cm.

## Sistemas testados

O caso 1 usa os dados do enunciado. Os casos 2 a 6 são experimentos propostos para comparar os métodos. Todos têm três incógnitas. A matriz padrão A₀ tem linhas (3, −2, 1), (1, −3, 4) e (9, 4, −5), e o vetor padrão é f₀ = (8, 6, 11).

| Caso | Matriz | Vetor f | Objetivo |
|---|---|---|---|
| 1 | A₀ | (8, 6, 11) | Conferir o gabarito |
| 2 | A₀ | (16, 12, 22) | Dobrar a carga |
| 3 | 2A₀ | (8, 6, 11) | Dobrar os coeficientes |
| 4 | A₀ | (8, 5, 14) | Atingir exatamente 2 cm |
| 5 | A(E) | (1, 2, 3) | Começar com pivô zero |
| 6 | A₀ | (8,5; 10,5; −3,5) | Testar deslocamento negativo |

No caso 5, A(E) tem linhas (0, 1, 0), (1, 1, 0) e (0, 0, 1). Nos casos 4 e 6, escolhemos os deslocamentos desejados e calculamos f = A₀d para obter entradas com solução conhecida.

## Calibração e execução

O projeto foi compilado em C++17 no Ubuntu pelo WSL 2, em uma cópia temporária dos fontes. O teste de calibração passou nas 13 verificações. Cada sistema foi executado duas vezes, escolhendo LU e depois LDP.

Para A₀, os pivôs são 3, −7/3 e 54/7. Seu produto dá det(A₀) = −54. A solução exata é d = (11/6, −7/6, 1/6) cm. A folga da primeira parte, a mais deslocada, é 2 − 11/6 = 1/6 cm, ou 8,33% do limite.

## Quadro de resposta do LDP

Deslocamentos em centímetros, conforme a saída do programa. O sinal indica a direção. O alerta considera o módulo de cada componente.

| Caso | d₁ | d₂ | d₃ | Resultado |
|---|---|---|---|---|
| 1 | 1,833333 | −1,166667 | 0,166667 | Seguro, margem de 8,33% |
| 2 | 3,666667 | −2,333333 | 0,333333 | Alerta em d₁ e d₂ |
| 3 | 0,916667 | −0,583333 | 0,083333 | Seguro, margem de 54,17% |
| 4 | 2,000000 | −1,000000 | 0,000000 | No limite, margem zero |
| 5 | — | — | — | Falha no primeiro pivô |
| 6 | 1,000000 | −2,500000 | 0,500000 | Alerta em d₂ |

## Comparação com LU

Nos casos 1, 2, 3, 4 e 6, o LU exibiu os mesmos deslocamentos e alertas do quadro. Com A fixa, dobrar f dobrou cada deslocamento. Com f fixo, dobrar toda a matriz A reduziu cada deslocamento à metade.

Para comparar o arredondamento, usamos o maior resíduo absoluto, isto é, a maior diferença em módulo entre uma componente de Ad e a correspondente de f. Nos casos 1 a 4, os dois métodos registraram zero. No caso 6, o LU registrou 3,55271 × 10⁻¹⁵ e o LDP registrou zero. A ordem das operações em ponto flutuante pode explicar essa diferença. Esse resultado isolado não estabelece qual método é mais preciso em geral.

## Por que os dois métodos param no caso 5?

A primeira equação é d₂ = 1. Como o coeficiente de d₁ é zero, os dois métodos encontram um pivô nulo e encerram a execução. O sistema tem solução única. Para conferir, repetimos o teste trocando as duas primeiras equações de lugar, inclusive os termos de f. Ambos retornaram (1, 1, 3) cm e resíduo zero. Com essa ordem, o programa identificou que a terceira parte ultrapassa o limite em 1 cm.

*Fontes: enunciado do Trabalho 02 de Métodos Numéricos I, Tema 1, itens c–e, e saídas dos executáveis teste e foguete do projeto trab02.*

## Como funciona a fatoração LDP

Considere um exemplo didático com duas equações. A primeira é 2d₁ + 4d₂ = 10 e a segunda é 3d₁ + 9d₂ = 21. Para eliminar d₁ da segunda equação, subtraímos dela 3/2 da primeira. Nos coeficientes, isso transforma a linha (3, 9) em (0, 3).

A matriz L guarda o multiplicador 3/2. A matriz U contém os coeficientes após a eliminação. Para decompor U = DP, colocamos os pivôs 2 e 3 em D e dividimos cada linha de U pelo seu pivô. Assim, P tem diagonal unitária.

| Matriz | Primeira linha | Segunda linha |
|---|---|---|
| L | (1, 0) | (3/2, 1) |
| U | (2, 4) | (0, 3) |
| D | (2, 0) | (0, 3) |
| P | (1, 2) | (0, 1) |

Com A = LDP, resolvemos o sistema em três etapas.

| Etapa | Conta | Resultado |
|---|---|---|
| 1. Ly = f | De cima para baixo, y₁ = 10 e y₂ = 21 − (3/2) × 10 = 6. | y = (10, 6) |
| 2. Dz = y | Dividindo pelos pivôs, z₁ = 10/2 e z₂ = 6/3. | z = (5, 2) |
| 3. Pd = z | De baixo para cima, d₂ = 2 e d₁ = 5 − 2 × 2 = 1. | d = (1, 2) |

Conferindo nas equações originais, obtemos 2 × 1 + 4 × 2 = 10 e 3 × 1 + 9 × 2 = 21. Esses valores coincidem com as duas componentes de f.

## O que mede o maior resíduo?

O valor esperado vem do vetor f informado na entrada. Cada componente é o lado direito de uma equação. Depois de obter os deslocamentos, o programa os substitui em cada linha de A. O produto Ad dá os valores calculados, que são comparados com os valores esperados em f.

Maior resíduo = maior valor entre |(Ad)ᵢ − fᵢ|, considerando todas as linhas.

No caso padrão do foguete, o próprio enunciado fornece f = (8, 6, 11). Usando a solução exata d = (11/6, −7/6, 1/6), podemos conferir as três equações.

| Linha | Valor calculado com d | Esperado em f | Diferença absoluta |
|---|---|---|---|
| 1 | (33 + 14 + 1)/6 = 8 | 8 | 0 |
| 2 | (11 + 21 + 4)/6 = 6 | 6 | 0 |
| 3 | (99 − 28 − 5)/6 = 11 | 11 | 0 |

O maior dos três valores é zero. A conferência também funciona quando a solução exata é desconhecida, pois utiliza apenas A, f e os deslocamentos obtidos pelo método.

## Leitura do caso 6

Para este teste, f = (8,5; 10,5; −3,5). O LU registrou resíduo máximo de 3,55271 × 10⁻¹⁵ e o LDP registrou zero. Isso indica que, na verificação do LU, a maior diferença entre o lado esquerdo e o lado direito de uma equação foi da ordem de 10⁻¹⁵. O cálculo usa a precisão interna do programa, antes do arredondamento dos deslocamentos para exibição.

Já o alerta do foguete depende do deslocamento. Como d₂ = −2,5 cm, seu módulo é 2,5 cm, ultrapassando o limite em 0,5 cm nos dois métodos.
