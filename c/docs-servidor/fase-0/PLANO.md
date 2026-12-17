# Plano da Fase 0 - Fundamentos

Referência: [PRD](../PRD.md), Fase 0.

## Conceitos centrais

1. **Estrutura de um programa:** `#include` traz as declarações da biblioteca (`<stdio.h>`, `<limits.h>`, `<ctype.h>`), `int main(void)` é o ponto de entrada e o `return` de `main` vira o código de saída do processo. Não existe runtime nem REPL: o fonte vira um executável antes de rodar.
2. **Tipos com tamanho fixo:** `char`, `short`, `int`, `long`, cada um em versão com e sem sinal (`unsigned`), além de `float` e `double`. O padrão só garante tamanhos **mínimos**; os reais saem de `sizeof` e dos limites em `<limits.h>`. `char` é só um inteiro pequeno, e se ele tem sinal ou não depende da plataforma.
3. **Overflow:** em `unsigned` o valor dá a volta (aritmética módulo 2^N), e isso é bem definido. Em tipo com sinal, passar do máximo é **comportamento indefinido**: o compilador pode supor que isso nunca acontece e otimizar com base nisso.
4. **Conversões implícitas:** numa expressão com tipos misturados, os operandos são promovidos e convertidos sem aviso (`char` vira `int`; `int` com `unsigned` vira `unsigned`). Divisão entre inteiros trunca o resultado.
5. **Verdadeiro e falso são números:** `0` é falso e qualquer outro valor é verdadeiro. `&&`, `||`, `!` e os operadores relacionais devolvem sempre `0` ou `1`, nunca um dos operandos.
6. **Entrada caractere a caractere:** `getchar()` devolve um `int`, que é o byte lido (como `unsigned char`) ou o valor especial `EOF`. A atribuição é uma expressão, o que permite o idioma de ler e testar na mesma condição.
7. **Controle de fluxo:** `if/else`, `switch` (que "cai" para o próximo caso sem `break`, como em JS), `while`, `for`, `do-while`, `break`, `continue`, o operador ternário e o operador vírgula.

## Ordem de leitura e prática

| #   | Leitura                                                        | Prática                                                                                                                                                                                  |
| --- | -------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| 1   | (instalação)                                                   | Conferir `gcc --version` (ou `clang`), `man 3 printf` e `man 3 getchar`. Se as man pages da seção 3 não existirem, instalar o pacote de man pages de desenvolvimento da distribuição      |
| 2   | Cap. 1: 1.1 a 1.4                                              | Digitar o hello world e as tabelas de temperatura **sem copiar e colar**, compilando sempre com `-std=c99 -Wall -Wextra -Werror`. Ler cada erro que o estilo antigo do livro provocar     |
| 3   | Cap. 1: 1.5 (1.5.1 a 1.5.4), **lido duas vezes**               | Digitar os quatro programas (cópia, contagem de caracteres, de linhas e de palavras). Exercícios 1-6, 1-7, 1-8, 1-9, 1-10, 1-11 e 1-12                                                    |
| 4   | Cap. 1: 1.6                                                    | Exercícios 1-13 e 1-14 (histogramas)                                                                                                                                                     |
| 5   | Cap. 1: 1.7 a 1.10, passando rápido                            | Só ler e digitar os exemplos. Funções voltam na Fase 1 e arrays de caracteres na Fase 2. Exercícios 1-15 em diante são opcionais                                                         |
| 6   | Cap. 2: 2.1 a 2.4                                              | Exercício 2-1 (faixas de valores dos tipos). Comparar o que o programa imprime com `<limits.h>`                                                                                         |
| 7   | Cap. 2: 2.5 a 2.8, com **2.7 (Type Conversions) lido duas vezes** | Exercício 2-2. Os exercícios 2-3 a 2-5 usam strings e são opcionais aqui                                                                                                              |
| 8   | Cap. 2: 2.9 a 2.12                                             | Exercícios 2-6, 2-7, 2-9 e 2-10. Fazer uma tabela própria de precedência só com os operadores que mais confundem: `=` vs `==`, `&` vs `&&`, `<<` vs `+`                                  |
| 9   | Cap. 3 inteiro                                                 | Exercícios 3-1 (`binsearch`), 3-2 (`escape`, com `switch`) e 3-4 (`itoa` com o menor negativo)                                                                                           |
| 10  | (nenhuma)                                                      | Contador de palavras, em passos abaixo                                                                                                                                                   |
| 11  | (nenhuma)                                                      | Responder os critérios por escrito                                                                                                                                                       |

Pastas: exercícios do livro em `c/exercicios/kr/`, um arquivo por exercício (por exemplo `ex1-08.c`, com dois dígitos para a listagem ficar em ordem). Contador em `c/exercicios/contador/`. Ainda não há Makefile: ele é entregável da Fase 1.

## Explicações de sintaxe ao longo da leitura

Peça cada tópico quando chegar ao passo indicado, com o modelo "me explique o tópico N do plano da Fase 0, comparando com JS". As explicações seguem as regras do PRD: conceito, seção do livro e exemplos genéricos só quando você pedir.

| Tópico | Quando pedir | Conteúdo                                                                                                          |
| ------ | ------------ | ----------------------------------------------------------------------------------------------------------------- |
| 1      | Passo 2      | Anatomia de um programa, `#include`, `main`, `printf` e especificadores de formato, o que cada flag do gcc faz      |
| 2      | Passo 3      | `getchar`, `EOF`, atribuição como expressão, `++`, o idioma de leitura e por que ele precisa de parênteses         |
| 3      | Passo 4      | Arrays de tamanho fixo, constantes de caractere (`'0'`) como números, aritmética com caracteres                    |
| 4      | Passo 6      | Tipos, `sizeof`, `<limits.h>`, sufixos de constantes (`10L`, `10u`), octal e hexadecimal, `const`, `#define`, `enum` |
| 5      | Passo 7      | Promoções, conversões implícitas e casts; comparação entre com sinal e sem sinal                                  |
| 6      | Passo 8      | Operadores bit a bit, atribuição composta, ternário e precedência                                                 |
| 7      | Passo 9      | `switch` e fallthrough, `for` com declaração (C99), `do-while`, operador vírgula, `break`/`continue`, `goto`      |

## Contador de palavras, passo a passo

Pasta: `c/exercicios/contador`. Compile com `gcc -std=c99 -Wall -Wextra -Werror contador.c -o contador`.

Comportamento final: `./contador < arquivo` (ou texto vindo de pipe) imprime o número de linhas, palavras e bytes da entrada padrão, com os **mesmos números** que `wc` (o formato da saída pode ser diferente). Código de saída 0.

1. **Copiar a entrada:** comece pelo programa de cópia da seção 1.5.1. Confira que ele termina com Ctrl+D e que a variável que recebe o `getchar()` tem o tipo certo.
2. **Contar bytes:** troque a cópia pela contagem. Escolha o tipo do contador e saiba justificar: o que acontece com um `int` numa entrada maior que `INT_MAX` bytes? O especificador do `printf` precisa casar com esse tipo.
3. **Contar linhas:** uma linha é um `'\n'`. Decida o que fazer com a última linha sem `'\n'` e compare com o que o `wc` faz.
4. **Contar palavras:** use a ideia de estado (dentro ou fora de uma palavra) da seção 1.5.4. Dê nomes aos estados com `#define` ou `enum`, nunca com números soltos.
5. **Definir o separador:** o livro considera só espaço, tab e nova linha. O `wc` considera todo espaço em branco. Pesquise `man 3 isspace` e confira por que passar o valor devolvido por `getchar()` é seguro, enquanto passar um `char` qualquer não é.
6. **Testes manuais** (é o exercício 1-11 aplicado ao seu programa), sempre comparando com `wc`:
   - entrada vazia
   - só espaços e tabs
   - vários espaços seguidos
   - texto sem `'\n'` final
   - linhas em branco
   - um arquivo grande (por exemplo um arquivo de `/usr/share`)
   - texto com acentos: compare `wc -c` com `wc -m` e explique a diferença
7. **Limpeza:** nenhum número mágico, nomes em português ou inglês sem misturar, compilação sem nenhum aviso.

## Armadilhas comuns para quem vem de JavaScript

- **O K&R usa C89.** `main()` sem tipo de retorno não compila com `-std=c99 -Werror`. Use `int main(void)`.
- **Esquecer um `#include`** gera um erro de declaração implícita, não um erro de "módulo não encontrado". A mensagem fala da função, não do header.
- **`char c = getchar();` é um bug.** Dependendo da plataforma, o loop nunca termina ou termina antes da hora num byte `0xFF`. É exatamente o terceiro critério da fase.
- **`=` dentro de `if`** compila. O `-Wall` avisa, e a forma do livro (`(c = getchar()) != EOF`) precisa dos parênteses porque `!=` tem precedência maior que `=`.
- **Variável local não inicializada** não vale `0` nem `undefined`: vale qualquer coisa. O gcc só detecta parte desses casos, e detecta mais quando compila com otimização (`-O2`).
- **`-1 < 0u` é falso.** O `-1` é convertido para `unsigned` antes da comparação. O `-Wextra` liga o aviso de comparação entre com sinal e sem sinal; não cale o aviso com cast sem entender o motivo.
- **Divisão entre inteiros trunca:** `5 / 2` é `2`, e `5 / 2 * 1.0` continua `2.0`. A conversão precisa acontecer antes da divisão.
- **`printf` não sabe os tipos.** `%d` com um `long` é comportamento indefinido; o `-Wformat` (dentro do `-Wall`) avisa.
- **`010` vale 8:** zero à esquerda é octal.
- **`'a'` e `"a"` são coisas diferentes:** o primeiro é um número (`int`), o segundo é um array de dois bytes. Strings ficam para a Fase 2.
- **`&&` e `||` devolvem `0` ou `1`.** O idioma `x || padrao` do JS não funciona.
- **No exercício 2-1**, descobrir o máximo de um tipo com sinal somando até estourar é comportamento indefinido. Pense em como chegar lá a partir dos tipos `unsigned`.
- **No exercício 3-4**, negar o menor `int` é overflow. Entender por que é o objetivo do exercício.
- **`getline` da seção 1.9** pode conflitar com a função POSIX de mesmo nome se você compilar sem `-std=c99`. Se o erro de "tipos conflitantes" aparecer, renomeie a sua.
- **Ctrl+D só sinaliza EOF no início de uma linha.** No meio de uma linha, ele entrega o que foi digitado, e é preciso apertar de novo.

## Para se testar antes de marcar os critérios

Responda por escrito em `c/docs-servidor/fase-0/NOTAS.md`:

1. Quais são os tamanhos de `char`, `short`, `int` e `long` na sua máquina? Quais tamanhos mínimos o padrão garante para cada um?
2. O que acontece com `INT_MAX + 1` e com `UINT_MAX + 1u`? Por que um é bem definido e o outro não? (Para ver na prática, compile uma vez com `-fsanitize=undefined`; a ferramenta é estudada de verdade na Fase 5.)
3. Qual é o valor de `EOF` e por que ele não pode ser guardado num `char`? O que muda entre uma plataforma onde `char` tem sinal e uma onde não tem?
4. Por que `while ((c = getchar()) != EOF)` precisa dos parênteses internos? O que acontece sem eles?
5. Quanto vale `-1 < 0u` e por quê?
6. Seu contador e o `wc` dão o mesmo resultado num texto sem `'\n'` final? E num texto com acentos, por que `wc -c` e `wc -m` diferem?
7. No exercício 3-4, por que a versão do livro falha com o menor `int`?

## Critérios para avançar (do PRD)

- [ ] Compilo com `-std=c99 -Wall -Wextra -Werror` sem avisos.
- [ ] Explico a diferença entre `int`, `long`, `char` e `unsigned`, e o que acontece num overflow de cada um (e por que um deles é comportamento indefinido).
- [ ] Explico o que é EOF, como `getchar()` o sinaliza e por que o resultado precisa ir para um `int`, não para um `char`.

Quando terminar, mande o código com o modelo de revisão do PRD.
