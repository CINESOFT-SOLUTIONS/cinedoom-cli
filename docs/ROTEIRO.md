# Roteiro de apresentação — CineDoom CLI

Este roteiro explica o sistema inteiro, **na ordem em que o programa executa**: primeiro o que roda ao abrir, depois o menu e cada opção, e por fim o encerramento. Cada função aparece **na primeira vez em que alguém a chama**. As partes "Fale" são sugestões de fala.

Conteúdo:

1. Visão geral
2. Arquivos, compilação e `#include`
3. As structs e as constantes
4. Conceitos que podem ser perguntados
5. Funções da biblioteca usadas
6. Mapa de chamadas
7. Execução, função por função (as 36 funções)
8. Demonstração ao vivo, passo a passo
9. Regras de negócio
10. Perguntas prováveis e respostas
11. Limitações assumidas

---

## 1. Visão geral

**O que é:** um sistema de cinema no terminal, em C, para a disciplina de AED 1.

**Requisitos do professor e como cumprimos:**

| Requisito | Como cumprimos |
|---|---|
| Pelo menos 7 funcionalidades | 8: cadastrar, listar e excluir filme; cadastrar, listar e excluir sessão; vender e cancelar ingresso |
| Dados em disco | 3 arquivos binários em `dados/`, gravados após cada alteração |
| TADs bem definidas | 3 TADs (Filme, Sessão, Ingresso), cada uma com `.h` e `.c` |

**Números:** 36 funções, 649 linhas úteis (sem comentários e sem linhas em branco) e 925 linhas brutas.

**Estruturas de dados:**

| TAD | Estrutura | Por quê |
|---|---|---|
| Filme | Lista simplesmente encadeada | O catálogo cresce sem tamanho definido |
| Sessão | Lista simplesmente encadeada, com uma matriz 8×10 de assentos em cada nó | Para achar conflito basta percorrer a lista; a matriz dá acesso direto (O(1)) ao assento |
| Ingresso | Lista simplesmente encadeada | Não dá para prever quantas vendas haverá |

**Fale:** "O sistema tem três TADs. Cada uma está num módulo com um cabeçalho, que diz o que ela oferece, e um arquivo de código, que diz como. Todas são listas encadeadas porque o número de filmes, sessões e ingressos não é conhecido."

---

## 2. Arquivos, compilação e `#include`

```
cinedoom-cli/
├── include/            (cabeçalhos: o que cada módulo oferece)
│   ├── filmes.h
│   ├── sessoes.h       (inclui filmes.h)
│   ├── ingressos.h     (inclui sessoes.h)
│   └── utils.h
├── src/                (implementação)
│   ├── main.c          (menu e exclusão de filme)
│   ├── filmes.c
│   ├── sessoes.c
│   ├── ingressos.c
│   └── utils.c         (leitura de teclado e tela)
├── dados/              (arquivos .bin, criados ao salvar)
├── docs/               (SPEC.md, PROGRESSO.md, este roteiro)
├── README.md
└── CONTEXT.md
```

**Compilar e executar** (a partir da pasta do projeto):

```bash
gcc src/*.c -I include -o cinedoom
./cinedoom
```

- `src/*.c` compila todos os `.c` juntos.
- `-I include` diz ao compilador onde procurar os `.h`. É por isso que o código escreve `#include "filmes.h"` sem caminho.
- `-o cinedoom` é o nome do executável.
- Rode sempre **de dentro da pasta do projeto**, porque o caminho `dados/...` é relativo.

**Cadeia de includes:** `main.c` inclui só `ingressos.h`, que inclui `sessoes.h`, que inclui `filmes.h`. Assim, o `main` enxerga as três TADs. A cadeia espelha a dependência do sistema: ingresso depende de sessão, que depende de filme.

**`#ifndef` / `#define` / `#endif` em cada `.h`:** evita que o mesmo cabeçalho seja incluído duas vezes (o que redefiniria as structs e daria erro).

**Por que um `.h` e um `.c` por módulo:** o `.h` é a interface (quais operações existem); o `.c` é a implementação. Quem inclui o `.h` só precisa saber *o que* a função faz, não *como*.

**Funções internas:** `inserirFilme`, `inserirSessao`, `inserirIngresso`, `temConflito`, `diasDoMes`, `temIngresso`, `exibirMapa` e `limparBuffer` não estão nos `.h`. São auxiliares, usadas só dentro do próprio `.c`.

---

## 3. As structs e as constantes

### Constantes (em `sessoes.h`)

```c
#define FILEIRAS 8
#define COLUNAS 10
```

Uma sala só, com 8 fileiras de 10 assentos (80 lugares). Se o tamanho mudar, só essas duas linhas mudam.

### Filme (`filmes.h`) — 60 bytes no arquivo

```c
typedef struct { int codigo; char titulo[51]; int duracao; } Filme;
typedef struct NoFilme { Filme dado; struct NoFilme *prox; } NoFilme;
```

| Campo | Significado |
|---|---|
| `codigo` | Número do filme, gerado pelo sistema |
| `titulo` | Até 50 letras (o 51º caractere é o `\0` que termina o texto) |
| `duracao` | Em minutos, entre 30 e 360 |

### Sessão (`sessoes.h`) — 28 bytes no arquivo

```c
typedef struct { int codigo, codFilme; int dia, mes, ano, hora, minuto; } Sessao;
typedef struct NoSessao {
    Sessao dado;
    int assentos[FILEIRAS][COLUNAS]; // 0 = livre, 1 = ocupado
    struct NoSessao *prox;
} NoSessao;
```

- `codFilme` liga a sessão ao filme.
- **A matriz está no nó, e não na struct `Sessao`.** Por isso ela **não vai para o arquivo**: o `fwrite` grava só o `Sessao`. Ao abrir o programa, a matriz é refeita a partir dos ingressos.
- O horário de término não é guardado: é calculado (início + duração do filme).

### Ingresso (`ingressos.h`) — 68 bytes no arquivo

```c
typedef struct { int codigo, codSessao; int fileira, coluna; char cliente[51]; } Ingresso;
typedef struct NoIngresso { Ingresso dado; struct NoIngresso *prox; } NoIngresso;
```

- `codSessao` liga o ingresso à sessão.
- `fileira` e `coluna` são guardadas **a partir de 0** (índices da matriz) e mostradas ao usuário **a partir de 1**.

### Por que o "nó" é separado da struct de dados

O nó (`NoFilme`) tem o dado (`Filme`) mais o ponteiro `prox`. Separando os dois, **só o dado vai para o arquivo**. Gravar o ponteiro não faria sentido: o endereço de memória não vale na próxima execução.

Por isso os tamanhos no arquivo (60, 28 e 68 bytes) são menores que os dos nós em memória (72, 360 e 80 bytes).

---

## 4. Conceitos que podem ser perguntados

### Do zero: o que é um nó e o que é a lista em C

**O problema que a lista resolve.** Um vetor tem tamanho fixo: `Filme filmes[100]` reserva 100 lugares, nem mais nem menos. Não sabemos quantos filmes vão existir. A **lista encadeada** cresce um item de cada vez, pedindo memória só quando precisa.

**O que é um nó.** Um nó é uma "caixinha" com duas coisas dentro:

1. **O dado**, ou seja, o filme em si.
2. **O endereço da próxima caixinha.**

Em C, isso é uma `struct`:

```c
typedef struct NoFilme {
    Filme dado;              // o filme (código, título, duração)
    struct NoFilme *prox;    // o endereço do próximo nó
} NoFilme;
```

O `*` em `*prox` quer dizer **ponteiro**: uma variável que guarda um *endereço de memória*, e não um valor. Aqui, `prox` guarda onde está o próximo nó. A struct tem um ponteiro para o próprio tipo, por isso aparece `struct NoFilme` dentro dela.

**O que é a lista.** Uma corrente de nós, cada um apontando para o seguinte:

```
filmes ──►[ Matrix | • ]──►[ Shrek | • ]──►[ Dune | • ]──► NULL
           nó 1             nó 2            nó 3
```

- **`filmes`** é só um ponteiro, que guarda o endereço do **primeiro nó**. Ele é a "ponta da corrente": quem tem o primeiro, alcança todos.
- Cada nó diz onde está o próximo.
- O **último** nó tem `prox = NULL`, que significa "não há próximo". É assim que se sabe que a lista acabou.
- **Lista vazia** é `filmes == NULL`: não existe nem o primeiro nó.
- Na memória, os nós ficam espalhados em lugares diferentes. Não precisam estar lado a lado: quem os liga são os ponteiros.

**Como se cria um nó.**

```c
NoFilme *novo = malloc(sizeof(NoFilme));   // pede à memória espaço para UM nó
novo->dado = f;                            // coloca o filme dentro
novo->prox = NULL;                         // por enquanto não há próximo
```

- `malloc` reserva o espaço e devolve o endereço dele, que guardamos em `novo`.
- `->` é "acessar um campo através de um ponteiro": `novo->dado` quer dizer "o campo `dado` do nó que `novo` aponta".
- No fim, o nó é devolvido à memória com `free`.

**Como se anda pela lista.**

```c
for (NoFilme *atual = lista; atual != NULL; atual = atual->prox) {
    printf("%s\n", atual->dado.titulo);
}
```

Em português: "`atual` começa no primeiro nó. Enquanto não for `NULL`, mostre o filme dele e **pule para o próximo** (`atual = atual->prox`)". Quando `atual` vira `NULL`, a lista acabou.

**Como se insere no fim** (é o que a `inserirFilme` faz):

1. Cria o nó novo (`prox = NULL`).
2. Se a lista está vazia, o nó novo **é** o primeiro.
3. Senão, anda até o último nó (o que tem `prox == NULL`).
4. Faz esse último apontar para o novo: `atual->prox = novo`.

```
antes:  [Matrix]──►[Shrek]──► NULL
depois: [Matrix]──►[Shrek]──►[Dune]──► NULL
```

**Como se remove.** Para tirar o Shrek, o Matrix passa a apontar direto para o Dune, "pulando" o nó do meio. Por isso o código guarda o `anterior` enquanto procura. Depois, `free(atual)` devolve a memória do nó removido.

```
antes:  [Matrix]──►[Shrek]──►[Dune]──► NULL
depois: [Matrix]──────────►[Dune]──► NULL
```

**Resumo dos termos:**

| Termo | O que é |
|---|---|
| **Nó** | Uma caixinha com o dado e o endereço do próximo |
| **Ponteiro** (`*`) | Uma variável que guarda um endereço de memória |
| **`prox`** | O ponteiro que liga um nó ao seguinte |
| **Lista** | Uma corrente de nós; basta ter o endereço do primeiro |
| **`NULL`** | "Não aponta para nada": marca o fim da lista (ou lista vazia) |
| **`malloc` / `free`** | Pedir e devolver memória, um nó por vez |

**Fale:** "A lista é uma corrente de nós. Cada nó guarda um filme e o endereço do próximo, e o último aponta para `NULL`. Para percorrer, partimos do primeiro e seguimos o `prox` até chegar em `NULL`."

### Resumo para a defesa

**Lista simplesmente encadeada.** Cada nó guarda um dado e o endereço do próximo. O último aponta para `NULL`. A lista inteira é representada só pelo endereço do primeiro nó (o "início"). Lista vazia = início `NULL`.

**Por que as funções devolvem o início da lista.** Se a função inserir ou remover o primeiro nó, o início muda. Como o C passa o argumento por cópia, a função não altera a variável do `main`. Então ela devolve o novo início, e quem chama atribui: `filmes = cadastrarFilme(filmes);`.

**Percorrer a lista.** Sempre assim: `for (NoFilme *atual = lista; atual != NULL; atual = atual->prox)`. O `atual` começa no primeiro nó e avança até chegar em `NULL`.

**Remover de uma lista.** Procura o nó guardando também o **anterior**. Se o removido é o primeiro, o início passa a ser o segundo. Senão, o anterior passa a apontar para o próximo do removido. Depois, `free`.

**Matriz de assentos.** `assentos[fileira][coluna]` vale 0 (livre) ou 1 (ocupado). Consultar ou ocupar é direto, O(1).

**Persistência.** Cada TAD grava sua lista em um arquivo `.bin`. Gravamos a struct inteira de uma vez com `fwrite` e lemos com `fread`. O arquivo é regravado **depois de cada operação que muda a lista**.

**Ordem de carregamento: filmes, sessões, ingressos.** Os ingressos precisam das sessões já carregadas para marcar os assentos.

**Memória.** Todo nó vem de `malloc` e é liberado com `free`, na remoção ou no fim do programa.

**Complexidade.** Buscar, percorrer, remover e achar conflito são O(n). Inserir é O(n), porque anda até o fim da lista. Carregar do arquivo é O(n²), porque cada inserção anda até o fim. Para o tamanho do trabalho, não faz diferença.

---

## 5. Funções da biblioteca usadas

| Função | Para quê |
|---|---|
| `printf`, `scanf` | Escrever na tela e ler números |
| `fgets` | Ler uma linha inteira, com espaços (título e nome) |
| `getchar` | Ler um caractere (confere o Enter e descarta o resto da linha) |
| `fopen`, `fclose` | Abrir e fechar arquivo (`"rb"` lê binário, `"wb"` grava binário e apaga o conteúdo antigo) |
| `fread`, `fwrite` | Ler e gravar blocos de bytes; o `fread` devolve quantos itens leu |
| `malloc`, `free` | Reservar e liberar memória |
| `strlen` | Tamanho de um texto |
| `sizeof` | Tamanho em bytes de um tipo |
| `system("clear \|\| cls")` | Limpa a tela: `clear` no Mac/Linux e, se falhar, `cls` no Windows |

---

## 6. Mapa de chamadas

```
main
├── ao abrir
│   ├── carregarFilmes   → inserirFilme
│   ├── carregarSessoes  → inserirSessao
│   └── carregarIngressos → inserirIngresso, buscarSessao
├── repete até digitar 0
│   ├── exibirMenu
│   ├── lerInt           → limparBuffer
│   ├── [1] cadastrarFilme  → lerString, textoVazio, lerIntervalo, inserirFilme ; depois salvarFilmes
│   ├── [2] listarFilmes
│   ├── [3] excluirFilme    → listarFilmes, lerInt, buscarFilme, filmeTemSessao, removerFilme ; depois salvarFilmes
│   ├── [4] cadastrarSessao → listarFilmes, lerInt, buscarFilme, lerIntervalo, diasDoMes,
│   │                         temConflito (→ buscarFilme), inserirSessao ; depois salvarSessoes
│   ├── [5] listarSessoes   → buscarFilme
│   ├── [6] excluirSessao   → listarSessoes, lerInt, temIngresso ; depois salvarSessoes
│   ├── [7] venderIngresso  → listarSessoes, lerInt, buscarSessao, exibirMapa, lerIntervalo,
│   │                         lerString, textoVazio, inserirIngresso ; depois salvarIngressos
│   ├── [8] cancelarIngresso → lerInt, buscarSessao ; depois salvarIngressos
│   └── pausar (depois de qualquer opção, menos a 0)
└── ao sair
    ├── liberarFilmes
    ├── liberarSessoes
    └── liberarIngressos
```

---

## 7. Execução, função por função

Cada bloco diz: **onde está**, **o que recebe e devolve**, **o que faz passo a passo**, **o que chama** e **por que foi feito assim**.

### FASE 1 — O programa abre

#### 1. `main()` — [src/main.c]

**Recebe:** nada. **Devolve:** `0` ao terminar.

**A primeira parte** (antes do menu):

```c
NoFilme *filmes = carregarFilmes();
NoSessao *sessoes = carregarSessoes();
NoIngresso *ingressos = carregarIngressos(sessoes);
int opcao;
```

- Declara as três listas e já as preenche com os dados do disco.
- **A ordem importa:** `carregarIngressos` recebe as `sessoes`, porque vai marcar os assentos nas matrizes delas.
- As três listas são **variáveis locais do `main`**, sem variável global. Cada função recebe a lista de que precisa e devolve a nova.

**Fale:** "Ao abrir, o programa lê os três arquivos e monta as três listas em memória. Os ingressos vêm por último porque dependem das sessões."

#### 2. `carregarFilmes()` — [src/filmes.c]

**Recebe:** nada. **Devolve:** o início da lista de filmes (ou `NULL`).

1. `lista = NULL` e uma variável `Filme f`.
2. `fopen("dados/filmes.bin", "rb")` abre para leitura em binário.
3. Se `arq == NULL`, o arquivo ainda não existe (primeira execução): devolve `NULL`, ou seja, lista vazia.
4. `while (fread(&f, sizeof(Filme), 1, arq) == 1)`: lê um filme inteiro por vez. O `fread` devolve quantos itens leu, e 1 significa que leu.
5. A cada filme lido, chama `lista = inserirFilme(lista, f)`.
6. `fclose` e devolve a lista.

**Chama:** `inserirFilme`.

#### 3. `inserirFilme(lista, f)` — [src/filmes.c] (interna)

**Recebe:** o início da lista e um `Filme`. **Devolve:** o início da lista.

1. `malloc(sizeof(NoFilme))` reserva um nó novo.
2. `novo->dado = f` copia o filme para o nó; `novo->prox = NULL` porque ele será o último.
3. Se `lista == NULL`, o novo nó é o primeiro: devolve `novo`.
4. Senão, `atual = lista` e `while (atual->prox != NULL) atual = atual->prox` anda até o **último** nó.
5. `atual->prox = novo` liga o último ao novo.
6. Devolve `lista` (o início não mudou).

**Por que no fim:** os filmes ficam na ordem em que foram cadastrados, e os códigos ficam em ordem crescente.

#### 4. `carregarSessoes()` e 5. `inserirSessao(lista, s)` — [src/sessoes.c]

`carregarSessoes` é igual a `carregarFilmes`, mas com `dados/sessoes.bin`, `sizeof(Sessao)` e `inserirSessao`.

`inserirSessao` é igual a `inserirFilme`, com **um passo a mais**: depois de criar o nó, zera a matriz com dois `for` (`i` percorre as fileiras e `j` as colunas), então **todos os assentos começam livres**.

#### 6. `carregarIngressos(sessoes)` e 7. `inserirIngresso(lista, ing)` — [src/ingressos.c]

`inserirIngresso` é igual a `inserirFilme`.

`carregarIngressos` lê `dados/ingressos.bin`, e para cada ingresso:

1. **Confere se fileira e coluna estão dentro da sala.** Se não estiverem (arquivo danificado), `continue` ignora o registro. Isso evita escrever fora da matriz.
2. `lista = inserirIngresso(lista, ing)` coloca na lista.
3. `buscarSessao(sessoes, ing.codSessao)` acha a sessão do ingresso.
4. Se achou, marca `sessao->assentos[ing.fileira][ing.coluna] = 1`.

**É aqui que a matriz de assentos é reconstruída.** Ela não é gravada em disco, então o arquivo nunca pode ficar contraditório (um assento ocupado sem ingresso).

**Chama:** `inserirIngresso`, `buscarSessao`.

#### 8. `buscarSessao(lista, codigo)` — [src/sessoes.c]

**Recebe:** a lista e um código. **Devolve:** o nó da sessão, ou `NULL`.

`for (atual = lista; atual != NULL; atual = atual->prox)`; se `atual->dado.codigo == codigo`, devolve `atual`. Se o `for` acabar, devolve `NULL`.

### FASE 2 — O menu

O `main` entra num `do { ... } while (opcao != 0);`.

#### 9. `exibirMenu()` — [src/main.c]

Só imprime o título e as opções de 1 a 8, mais `[0] Sair` e o prompt `Opcao: `.

#### 10. `lerInt()` — [src/utils.c]

**Recebe:** nada. **Devolve:** um número inteiro válido.

```c
int valor;
while (scanf("%d", &valor) != 1 || getchar() != '\n') {
    limparBuffer();
    printf("Digite um numero: ");
}
return valor;
```

- `scanf("%d", ...)` devolve 1 quando conseguiu ler um número.
- `getchar() != '\n'` confere se, **logo depois do número, vem o Enter**. Isso recusa `120abc` e `90.5`, que o `scanf` sozinho aceitaria como 120 e 90.
- Se algo deu errado, `limparBuffer()` joga fora o resto da linha e pede de novo.
- O `||` só testa o `getchar` se o `scanf` deu certo.

**Limitação:** se a entrada acabar (Ctrl+D), ele repete a mensagem sem parar.

#### 11. `limparBuffer()` — [src/utils.c] (interna)

```c
int c;
while ((c = getchar()) != '\n' && c != EOF);
```

Lê e descarta caracteres até o Enter (ou o fim da entrada). O `while` não tem corpo: a própria condição faz o trabalho.

**Depois do `lerInt`, o `main` entra no `switch (opcao)`.** Cada `case` chama a funcionalidade e, quando ela mexe numa lista, salva o arquivo.

### OPÇÃO 1 — Cadastrar filme

No `main`: `filmes = cadastrarFilme(filmes); salvarFilmes(filmes);`

#### 12. `cadastrarFilme(lista)` — [src/filmes.c]

**Recebe:** o início da lista. **Devolve:** o início (novo ou o mesmo).

1. `Filme f = {0}` zera tudo.
2. Pede o título: `lerString(f.titulo, 51)`.
3. Se `textoVazio(f.titulo)`, imprime "O titulo nao pode ser vazio." e **devolve a lista sem mudar**.
4. Pede a duração: `f.duracao = lerIntervalo(30, 360)`. O usuário só passa quando digitar um valor entre 30 e 360.
5. **Gera o código:** `f.codigo = 1` e depois um `for` que percorre a lista inteira fazendo `f.codigo = atual->dado.codigo + 1`. Ao fim do `for`, o código é o do **último nó + 1**. Lista vazia fica com 1.
6. Imprime "Filme cadastrado com codigo N!".
7. `return inserirFilme(lista, f)`.

**Por que o código é "último + 1":** a lista está sempre em ordem de código, então o último tem o maior.

**Chama:** `lerString`, `textoVazio`, `lerIntervalo`, `inserirFilme`.

#### 13. `lerString(texto, tamanho)` — [src/utils.c]

**Recebe:** um vetor de `char` e o tamanho dele. **Devolve:** nada (preenche o vetor).

1. `fgets(texto, tamanho, stdin)` lê a **linha inteira, com espaços**, guardando no máximo `tamanho - 1` caracteres. Por isso chamamos com 51 para títulos de até 50 letras.
2. Se o `fgets` falhar (fim da entrada), deixa o texto vazio e sai.
3. `n = strlen(texto)`. Se o último caractere é `\n`, a linha coube inteira: troca o `\n` por `\0`.
4. Senão, o texto era maior que o espaço: chama `limparBuffer()` para jogar fora o resto da linha.

#### 14. `textoVazio(texto)` — [src/utils.c]

**Devolve:** 1 se o texto for vazio ou só tiver espaços, 0 caso contrário.

`for` por cada caractere; se achar um diferente de espaço, devolve 0. Se terminar o `for`, devolve 1.

#### 15. `lerIntervalo(min, max)` — [src/utils.c]

**Devolve:** um inteiro entre `min` e `max`.

```c
int valor = lerInt();
while (valor < min || valor > max) {
    printf("Valor invalido. Digite de %d a %d: ", min, max);
    valor = lerInt();
}
return valor;
```

Usa o `lerInt` (que já garante que é um número) e repete enquanto estiver fora do intervalo. É usada para duração, ano, mês, dia, hora, minuto, fileira e coluna.

**Depois do cadastro**, o `main` chama a função abaixo.

#### 16. `salvarFilmes(lista)` — [src/filmes.c]

1. `fopen("dados/filmes.bin", "wb")` abre para **escrita em binário**, apagando o conteúdo antigo.
2. Se `arq == NULL` (por exemplo, a pasta `dados` não existe), imprime "Erro ao salvar filmes." e sai.
3. `for` percorre a lista e faz `fwrite(&atual->dado, sizeof(Filme), 1, arq)`: grava **a struct inteira de uma vez**, um filme depois do outro.
4. `fclose`.

**Fale:** "O arquivo é regravado inteiro depois de cada operação. Com poucos registros, isso é instantâneo, e o código fica muito mais simples."

### OPÇÃO 2 — Listar filmes

#### 17. `listarFilmes(lista)` — [src/filmes.c]

Imprime o título; se a lista está vazia, mostra "Nenhum filme cadastrado." e sai. Senão, `for` percorrendo a lista e imprimindo `[codigo] titulo (duracao min)`.

### OPÇÃO 3 — Excluir filme

No `main`: `filmes = excluirFilme(filmes, sessoes); salvarFilmes(filmes);`

#### 18. `excluirFilme(filmes, sessoes)` — [src/main.c]

**Por que está no `main.c`:** precisa das duas listas, filmes e sessões, e não pertence a uma TAD só.

1. Imprime o título. Se não há filmes, avisa e devolve a lista.
2. `listarFilmes(filmes)` para o usuário ver os códigos.
3. Pede o código com `lerInt()`.
4. `buscarFilme(filmes, codigo) == NULL` → "Filme nao encontrado.".
5. `filmeTemSessao(sessoes, codigo)` → "Nao pode excluir: o filme tem sessao cadastrada.". **É a regra que mantém a consistência:** uma sessão nunca fica apontando para um filme que não existe.
6. Imprime "Filme excluido!" e devolve `removerFilme(filmes, codigo)`.

#### 19. `buscarFilme(lista, codigo)` — [src/filmes.c]

Igual a `buscarSessao`: `for` pela lista, devolve o nó ou `NULL`.

#### 20. `filmeTemSessao(lista, codFilme)` — [src/sessoes.c]

**Devolve:** 1 se existe alguma sessão desse filme; 0 se não. `for` pela lista de sessões comparando `atual->dado.codFilme`.

#### 21. `removerFilme(lista, codigo)` — [src/filmes.c]

**Pré-condição:** o filme existe (o `excluirFilme` já conferiu).

```c
NoFilme *anterior = NULL;
NoFilme *atual = lista;
while (atual != NULL && atual->dado.codigo != codigo) {
    anterior = atual;
    atual = atual->prox;
}
if (anterior == NULL) { lista = atual->prox; }
else { anterior->prox = atual->prox; }
free(atual);
return lista;
```

1. Anda pela lista guardando em `anterior` o nó de trás.
2. Quando para, `atual` é o filme a remover.
3. **Se `anterior` é `NULL`**, o removido era o primeiro: o início passa a ser o segundo.
4. **Senão**, o anterior "pula" o removido, apontando para o próximo dele.
5. `free(atual)` libera a memória e devolve o início.

**Por que devolve a lista:** se o removido era o primeiro, o início muda.

### OPÇÃO 4 — Cadastrar sessão

No `main`: `sessoes = cadastrarSessao(sessoes, filmes); salvarSessoes(sessoes);`

#### 22. `cadastrarSessao(lista, filmes)` — [src/sessoes.c]

1. `Sessao s = {0}`.
2. Se não há filmes: "Nenhum filme cadastrado. Cadastre um filme antes." e sai.
3. `listarFilmes(filmes)`, e pede o código do filme com `lerInt`. `buscarFilme` confere; se for `NULL`, "Filme nao encontrado.". Guarda o ponteiro `filme` para usar a duração depois.
4. **Pede a data na ordem ano, mês, dia:**
   - `s.ano = lerIntervalo(2026, 2100)`
   - `s.mes = lerIntervalo(1, 12)`
   - `ultimoDia = diasDoMes(s.mes, s.ano)` e `s.dia = lerIntervalo(1, ultimoDia)`
   - O dia vem por último porque o limite dele depende do mês e do ano (fevereiro tem 28 ou 29). O prompt mostra o limite certo: "Dia (1 a 28)".
5. Pede a hora (0 a 23) e o minuto (0 a 59), com `lerIntervalo`.
6. **Regra da meia-noite:** se `hora * 60 + minuto + duracao > 24 * 60`, recusa: "Horario invalido: a sessao deve terminar ate meia-noite.". Terminar exatamente à meia-noite é permitido.
7. **Regra do conflito:** `temConflito(...)` verdadeiro → "Ja existe uma sessao nesse horario.".
8. **Gera o código** igual ao do filme (último + 1).
9. Imprime "Sessao cadastrada com codigo N!" e devolve `inserirSessao(lista, s)`.

**Chama:** `listarFilmes`, `lerInt`, `buscarFilme`, `lerIntervalo`, `diasDoMes`, `temConflito`, `inserirSessao`.

#### 23. `diasDoMes(mes, ano)` — [src/sessoes.c] (interna)

```c
int dias[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
if (ano % 4 == 0 && (ano % 100 != 0 || ano % 400 == 0)) { dias[1] = 29; }
return dias[mes - 1];
```

- Vetor com os dias de cada mês. Se o ano é **bissexto**, fevereiro (posição 1) passa a ter 29.
- **Regra do bissexto:** divisível por 4, exceto os de século, que precisam ser divisíveis por 400. Por isso 2100 não é bissexto e 2028 é.
- `dias[mes - 1]`: o vetor começa na posição 0, então janeiro (mês 1) é `dias[0]`.

#### 24. `temConflito(lista, filmes, s, duracao)` — [src/sessoes.c] (interna)

**Devolve:** 1 se a sessão nova se sobrepõe a outra do mesmo dia.

1. Converte para minutos desde a meia-noite: `inicio = s.hora * 60 + s.minuto` e `fim = inicio + duracao`.
2. `for` por todas as sessões já cadastradas (`outra`).
3. Para cada uma, `buscarFilme` pega o filme dela (para saber a duração).
4. **Só compara se for no mesmo dia** (dia, mês e ano iguais).
5. Calcula `inicioOutra` e `fimOutra = inicioOutra + duracao do filme dela`.
6. **Há conflito se `inicio < fimOutra && inicioOutra < fim`:** cada intervalo começa antes de o outro terminar.
7. Se nenhuma sobrepõe, devolve 0.

**Detalhes para a defesa:**
- Uma sessão que começa exatamente quando outra termina **não conflita** (os `<` são estritos).
- Como a sessão não passa da meia-noite, só é preciso comparar sessões do mesmo dia.
- Não há intervalo de limpeza entre as sessões.

**Exemplo:** o filme de 120 min às 20:00 ocupa de 1200 a 1320. Outra às 21:00 (1260): `1260 < 1320` e `1200 < 1380`, então conflita. Outra às 22:00 (1320): `1320 < 1320` é falso, então passa.

#### 25. `salvarSessoes(lista)` — [src/sessoes.c]

Igual a `salvarFilmes`, com `dados/sessoes.bin` e `sizeof(Sessao)`. Como o `fwrite` grava `atual->dado` (o `Sessao`), **a matriz de assentos não é gravada**.

### OPÇÃO 5 — Listar sessões

#### 26. `listarSessoes(lista, filmes)` — [src/sessoes.c]

Imprime o título; lista vazia → "Nenhuma sessao cadastrada.". Senão, para cada sessão:

1. `buscarFilme(filmes, s.codFilme)` para obter o título.
2. Imprime `[codigo] dd/mm/aaaa hh:mm - ` (com `%02d` para completar com zero).
3. Se o filme foi encontrado, imprime o título, e termina a linha.

É usada também em **excluir sessão** e **vender ingresso**, para o usuário ver os códigos.

### OPÇÃO 6 — Excluir sessão

No `main`: `sessoes = excluirSessao(sessoes, filmes); salvarSessoes(sessoes);`

#### 27. `excluirSessao(lista, filmes)` — [src/sessoes.c]

1. Lista vazia → "Nenhuma sessao cadastrada.".
2. `listarSessoes`, e pede o código com `lerInt`.
3. Procura a sessão **guardando o anterior** (`NoSessao *anterior = NULL, *atual = lista;`), igual ao `removerFilme`.
4. `atual == NULL` → "Sessao nao encontrada.".
5. `temIngresso(atual)` → "Nao pode excluir: a sessao tem ingresso vendido.". É a regra que impede um ingresso apontar para uma sessão que não existe.
6. Tira o nó da lista (se era o primeiro, o início muda; senão, o anterior pula o nó), faz `free(atual)` e imprime "Sessao excluida!".

**Diferença para `excluirFilme`:** aqui a busca e a remoção estão na mesma função.

#### 28. `temIngresso(sessao)` — [src/sessoes.c] (interna)

Percorre a matriz inteira com dois `for` (`i` fileiras e `j` colunas). Se achar um assento com valor 1, devolve 1. Senão, devolve 0.

**Por que usar a matriz:** assento ocupado é o mesmo que ingresso vendido. Assim, o módulo de sessões não precisa conhecer a lista de ingressos.

### OPÇÃO 7 — Vender ingresso

No `main`: `ingressos = venderIngresso(ingressos, sessoes, filmes); salvarIngressos(ingressos);`

#### 29. `venderIngresso(lista, sessoes, filmes)` — [src/ingressos.c]

1. `Ingresso ing = {0}`.
2. Sem sessões: "Nenhuma sessao cadastrada. Cadastre uma sessao antes.".
3. `listarSessoes` e pede o código da sessão (`ing.codSessao = lerInt()`). `buscarSessao`; `NULL` → "Sessao nao encontrada.".
4. `exibirMapa(sessao)` mostra os assentos.
5. **Fileira e coluna:** `ing.fileira = lerIntervalo(1, FILEIRAS) - 1` e `ing.coluna = lerIntervalo(1, COLUNAS) - 1`. O usuário conta a partir de 1, a matriz a partir de 0, por isso o `- 1`.
6. Assento já com valor 1 → "Esse assento ja esta ocupado.".
7. Pede o nome com `lerString(ing.cliente, 51)`; `textoVazio` → "O nome nao pode ser vazio.".
8. Gera o código (último + 1).
9. **Só agora marca** `sessao->assentos[ing.fileira][ing.coluna] = 1`. Por isso, se qualquer validação falhar antes, o assento não fica reservado.
10. Imprime "Ingresso vendido com codigo N!" e devolve `inserirIngresso(lista, ing)`.

**Chama:** `listarSessoes`, `lerInt`, `buscarSessao`, `exibirMapa`, `lerIntervalo`, `lerString`, `textoVazio`, `inserirIngresso`.

#### 30. `exibirMapa(sessao)` — [src/ingressos.c] (interna)

1. Imprime a legenda (`O` = livre, `X` = ocupado).
2. Primeiro `for`: os números das colunas, com `%3d` (3 posições, alinhado).
3. Segundo `for`, por fileira: imprime o número da fileira e, num `for` interno, `X` se `assentos[i][j] == 1` e `O` caso contrário. Termina a linha.

#### 31. `salvarIngressos(lista)` — [src/ingressos.c]

Igual a `salvarFilmes`, com `dados/ingressos.bin` e `sizeof(Ingresso)`.

### OPÇÃO 8 — Cancelar ingresso

No `main`: `ingressos = cancelarIngresso(ingressos, sessoes); salvarIngressos(ingressos);`

#### 32. `cancelarIngresso(lista, sessoes)` — [src/ingressos.c]

1. Sem ingressos: "Nenhum ingresso vendido.".
2. Mostra todos os ingressos: `[codigo] cliente - sessao N, fileira F, coluna C` (somando 1 de volta na fileira e coluna).
3. Pede o código e procura o ingresso **guardando o anterior**.
4. `NULL` → "Ingresso nao encontrado.".
5. **Libera o assento:** `buscarSessao` acha a sessão e faz `assentos[fileira][coluna] = 0`.
6. Tira da lista (mesma lógica do `removerFilme`), `free` e imprime "Ingresso cancelado!".

**Chama:** `lerInt`, `buscarSessao`.

### Depois de cada opção

#### 33. `pausar()` — [src/utils.c]

1. Imprime "Pressione Enter para continuar...".
2. `limparBuffer()` espera o Enter.
3. `system("clear || cls")` limpa a tela. O `||` significa "se o primeiro falhar, tenta o segundo".

O `main` chama `pausar()` depois de toda opção, **menos a 0**. A mensagem aparece, o usuário lê e só depois a tela é limpa.

### FASE 3 — O programa termina

Quando o usuário digita 0, o `case 0` imprime `ATE LOGO!` e o `do/while` termina. Então o `main` libera as três listas:

#### 34, 35, 36. `liberarFilmes`, `liberarSessoes`, `liberarIngressos`

Todas iguais:

```c
while (lista != NULL) {
    NoFilme *aux = lista;
    lista = lista->prox;
    free(aux);
}
```

Guarda o nó em `aux`, avança o `lista` para o próximo e só então libera `aux`. Se liberasse antes de avançar, perderia o endereço do próximo.

Depois disso, o `main` devolve `0`.

---

## 8. Demonstração ao vivo, passo a passo

Comece com a pasta `dados/` sem os `.bin` (primeira execução). Compile e rode: `gcc src/*.c -I include -o cinedoom && ./cinedoom`.

| Passo | O que digitar | O que mostrar e dizer |
|---|---|---|
| 1 | `3` (excluir filme) | "Sem filmes, o sistema avisa e não quebra." |
| 2 | `4` (cadastrar sessão) | "Também avisa que falta cadastrar um filme antes." |
| 3 | `1`, título `Matrix`, duração `120` | "Cadastrar filme: o código é gerado pelo sistema." |
| 4 | `1` com título só de espaços | "Valida texto vazio." |
| 5 | `1`, `Teste`, duração `abc`, depois `10`, depois `120` | "O `lerInt` recusa letras e o `lerIntervalo` recusa valores fora de 30 a 360." |
| 6 | `2` | "Lista de filmes." |
| 7 | `4`, filme `1`, ano `2026`, mês `2`, olhe o prompt "Dia (1 a 28)" | "O limite do dia muda conforme o mês." Digite o dia `15`, hora `20`, minuto `0` |
| 8 | `4` de novo, mesmo dia, hora `21` | "Conflito de horário: 21:00 está dentro da sessão das 20:00 às 22:00." |
| 9 | `4`, hora `22` | "22:00 passa, porque a sessão anterior termina exatamente às 22:00." |
| 10 | `4`, hora `23` | "Recusa: 23:00 mais 120 minutos passa da meia-noite." |
| 11 | `5` | "Lista de sessões, em ordem de cadastro." |
| 12 | `7`, sessão `1`, fileira `3`, coluna `4`, nome `Ana` | "O mapa mostra os assentos. A venda ocupa o assento, que passa a aparecer como X." |
| 13 | `7`, sessão `1`, mesma fileira e coluna | "Não vende o mesmo assento duas vezes." |
| 14 | `3`, filme `1` | "Não deixa excluir filme que tem sessão." |
| 15 | `6`, sessão `1` | "Não deixa excluir sessão que tem ingresso vendido." |
| 16 | **Feche o programa (`0`) e abra de novo** | "Os dados continuam: os filmes, as sessões e os ingressos estão salvos." |
| 17 | `7`, sessão `1`, ver o mapa | "O assento da Ana continua ocupado: a matriz foi refeita a partir do `ingressos.bin`." |
| 18 | `8`, código do ingresso | "Cancelar ingresso libera o assento." |
| 19 | `6` (sessões 1 e 2), depois `3` | "Agora o filme pode ser excluído." |
| 20 | `0` | "Libera a memória e encerra." |

**Mostrar os arquivos (opcional):** `ls -l dados` mostra `filmes.bin` com 60 bytes por filme, `sessoes.bin` com 28 por sessão e `ingressos.bin` com 68 por ingresso. Isso comprova que o `fwrite` grava a struct inteira.

---

## 9. Regras de negócio

| ID | Regra | Onde é aplicada |
|---|---|---|
| RN01 | O código é gerado pelo sistema: o do último da lista + 1 | `cadastrarFilme`, `cadastrarSessao`, `venderIngresso` |
| RN02 | Título do filme e nome do cliente não podem ser vazios nem só espaços | `textoVazio` |
| RN03 | Duração do filme entre 30 e 360 minutos | `lerIntervalo(30, 360)` |
| RN04 | Não excluir filme que tenha sessão | `excluirFilme` + `filmeTemSessao` |
| RN05 | A sessão precisa de um filme que existe e de data e horário válidos | `buscarFilme`, `lerIntervalo`, `diasDoMes` |
| RN06 | Duas sessões do mesmo dia não podem se sobrepor | `temConflito` |
| RN07 | A sessão deve terminar até a meia-noite | `cadastrarSessao` (início + duração ≤ 1440) |
| RN08 | Só vender assento que existe e está livre, de uma sessão cadastrada | `lerIntervalo`, `buscarSessao`, matriz |
| RN09 | Cancelar um ingresso libera o assento | `cancelarIngresso` |
| RN10 | Não excluir sessão que tenha ingresso vendido | `excluirSessao` + `temIngresso` |

---

## 10. Perguntas prováveis e respostas

**Por que lista encadeada e não vetor?**
Não sabemos quantos filmes, sessões e ingressos existirão. A lista cresce e encolhe conforme a necessidade, sem desperdiçar memória nem ter limite fixo.

**Por que a matriz de assentos fica dentro do nó da sessão?**
Cada sessão tem a sua ocupação, e consultar ou ocupar um assento é direto, O(1). Como a sala é fixa (8×10), o tamanho é conhecido.

**Por que a matriz não vai para o arquivo?**
Ela pode ser refeita pelos ingressos. Gravar os dois criaria a chance de eles se contradizerem. Por isso o `fwrite` grava só o `Sessao`, sem o nó, e o `carregarIngressos` reconstrói a matriz.

**Por que `fwrite` e `fread` com a struct inteira?**
Grava todos os campos de uma vez, com o tamanho do `sizeof`, e o código fica curto. Em contrapartida, o arquivo é binário e não pode ser lido no editor.

**Por que as funções devolvem o início da lista?**
Se o primeiro nó for inserido ou removido, o início muda. O C passa os argumentos por cópia, então a função devolve o novo início e quem chamou atualiza a variável.

**Por que o arquivo é regravado inteiro a cada operação?**
É mais simples e, com poucos registros, instantâneo. Também garante que o que está no disco é sempre o que está na memória.

**Por que carregar os ingressos depois das sessões?**
Para cada ingresso, o carregamento marca o assento na sessão. Se as sessões ainda não existissem, não haveria onde marcar.

**Como o sistema evita dois ingressos para o mesmo assento?**
Antes de vender, confere se `assentos[fileira][coluna]` já vale 1. O assento só é marcado depois que todas as validações passam.

**Como funciona o conflito de horário?**
Cada sessão vira um intervalo em minutos (início até início + duração). Dois intervalos se sobrepõem quando cada um começa antes de o outro terminar. Só se comparam sessões do mesmo dia.

**Por que não dá para excluir um filme que tem sessão?**
Para a sessão nunca apontar para um filme que não existe. Para excluir o filme, é preciso excluir as sessões antes, e para excluir a sessão é preciso cancelar os ingressos.

**O que acontece se digitarem letras onde se pede um número?**
O `lerInt` recusa e pede de novo. Também recusa `120abc` e `90.5`, porque confere se depois do número vem o Enter.

**E se o `malloc` falhar?**
Não tratamos. Com nós de poucas centenas de bytes, isso só aconteceria com o computador sem memória. Um sistema real trataria.

**Qual a complexidade?**
Buscar, percorrer, remover e conferir conflito são O(n). Inserir também é O(n), porque anda até o fim da lista. Carregar do arquivo é O(n²). Ver ou ocupar um assento é O(1).

**Por que `system("clear || cls")` e não outra forma?**
É a forma mais simples de limpar o terminal em qualquer sistema. O `clear` funciona no Mac e no Linux e, se falhar, o `cls` funciona no Windows. A ressalva é que `system` depende do sistema operacional.

**Por que existe o `utils`?**
Reúne o que mais de um módulo usa (ler número, ler texto e esperar o Enter) e não pertence a nenhuma TAD. Evita repetir o código em três arquivos.

**Por que o `.h` e o `.c` separados?**
O `.h` é a interface: diz que operações a TAD oferece. O `.c` tem a implementação. Quem usa só precisa do `.h`.

---

## 11. Limitações assumidas

Convém falar delas antes que perguntem.

- **Não há atualização** de filme ou sessão. Para mudar, é preciso excluir e cadastrar de novo.
- **Datas passadas de 2026 são aceitas.** Só o ano é conferido (2026 a 2100), sem comparar com a data de hoje.
- **Uma sala só**, com 80 lugares.
- **Códigos podem ser reaproveitados.** Se o último item for excluído, o próximo recebe o mesmo código.
- **Sem checagem de `malloc`.** O programa só falharia sem memória.
- **O arquivo binário não é portável.** Foi gravado com o layout de struct da máquina que o criou.
- **Fim da entrada (Ctrl+D)** faz o `lerInt` repetir a mensagem sem parar.
- **Os `.bin` não vão para o repositório** (estão no `.gitignore`) e não são compatíveis com os da versão anterior do projeto.
- **Textos sem acento na tela**, para evitar problema de codificação no terminal do Windows.
