# Roteiro da Apresentação — CineDoom CLI

Este roteiro diz **o que mostrar, em que ordem e o que falar**. A ideia é ir do geral para o detalhe:

1. **README**: o que é o sistema e o que o professor pediu.
2. **Estrutura geral**: pastas, módulos (TADs) e o caminho que o programa faz do começo ao fim.
3. **O TAD usado**: a lista encadeada com cabeça, que é a base de tudo.
4. **A matriz de assentos e o arquivo binário**: as duas outras peças da estrutura.
5. **Cada módulo, função por função**: filmes, sessões, ingressos e utils.
6. **Prática**: o sistema rodando, do zero, com acertos e erros.
7. **Perguntas prováveis** do professor.

Os trechos em citação (`>`) são sugestões de fala. Os nomes de função estão em `código`.

**Tempo sugerido** (cerca de 20 minutos):

| Parte | Tempo | Sugestão de quem fala |
|-------|-------|-----------------------|
| 1 e 2. README e estrutura | 3 min | Pessoa 1 |
| 3 e 4. Lista com cabeça, matriz e arquivo | 6 min | Pessoa 2 |
| 5. Módulos (filmes e sessões / ingressos e utils) | 6 min | Pessoas 3 e 4 |
| 6. Prática | 5 min | Quem estiver no teclado |

---

## Parte 1 — README (o que é o sistema)

**Abrir:** [README.md](README.md)

> O CineDoom é um sistema de linha de comando para gerenciar um cinema. Ele cadastra filmes, monta sessões em datas e horários e vende ingressos escolhendo o assento num mapa da sala.

Mostrar o que o professor pediu e como cumprimos:

| Pedido do professor | Como cumprimos |
|---------------------|----------------|
| Pelo menos 7 funcionalidades | 8 funcionalidades no menu (cadastrar, exibir e excluir filme; cadastrar, exibir e excluir sessão; vender e cancelar ingresso) |
| Armazenamento em disco | 3 arquivos binários na pasta `dados/` |
| TADs bem definidos | 3 TADs (filmes, sessões, ingressos), cada um com `.h` e `.c` |

Se quiser, abrir rapidamente o [REQUISITOS.md](REQUISITOS.md) e mostrar a tabela de **regras de negócio** (RN01 a RN10). Elas vão aparecer de novo na prática.

---

## Parte 2 — Estrutura geral

### 2.1 Pastas

```
cinedoom-cli/
├── include/   ← interfaces (.h): o que cada TAD oferece
├── src/       ← implementações (.c): como cada TAD faz
└── dados/     ← arquivos binários gravados pelo programa
```

### 2.2 O que é um TAD e por que separar em .h e .c

> TAD é um Tipo Abstrato de Dados: um tipo junto com as operações que podem ser feitas nele. Quem usa o TAD só precisa conhecer as operações, não como elas são feitas por dentro.

- O **`.h`** é a **interface**: tem os `typedef` e os **protótipos** (a assinatura das funções). É o "cardápio" do TAD.
- O **`.c`** é a **implementação**: o código de cada função.
- Funções que só servem dentro do módulo (ex.: `inserir_filme`, `tem_conflito`) **não aparecem no .h**. Assim o `main` não consegue usá-las por engano.

Os módulos:

| Módulo | Arquivos | Responsabilidade |
|--------|----------|------------------|
| Filmes | [filmes.h](include/filmes.h), [filmes.c](src/filmes.c) | Lista de filmes |
| Sessões | [sessoes.h](include/sessoes.h), [sessoes.c](src/sessoes.c) | Lista de sessões e a matriz de assentos de cada uma |
| Ingressos | [ingressos.h](include/ingressos.h), [ingressos.c](src/ingressos.c) | Lista de ingressos vendidos |
| Utils | [utils.h](include/utils.h), [utils.c](src/utils.c) | Leitura segura do teclado e pausa da tela |
| Main | [main.c](src/main.c) | Menu e ligação entre os módulos |

**Os includes formam uma corrente:** `main.c` inclui `ingressos.h` → que inclui `sessoes.h` → que inclui `filmes.h`. Isso porque uma sessão precisa saber o que é um filme, e um ingresso precisa saber o que é uma sessão.

**As linhas `#ifndef FILMES_H` / `#define FILMES_H` / `#endif`** (include guard) garantem que cada `.h` só seja lido uma vez na compilação, mesmo que seja incluído por dois caminhos. Sem isso, o compilador reclamaria que a struct foi definida duas vezes.

### 2.3 O caminho do programa (o `main`)

**Abrir:** [main.c:46](src/main.c#L46)

O `main` faz sempre a mesma coisa, em 4 etapas:

```
1. CARREGAR   carregar_filmes, carregar_sessoes, carregar_ingressos
              (cria cada lista vazia e coloca nela o que está no arquivo)
2. MENU       do { mostra o menu, lê a opção, chama a função } while (opcao != 0)
3. GRAVAR     ao escolher 0: salvar_filmes, salvar_sessoes, salvar_ingressos
4. LIBERAR    liberar_filmes, liberar_sessoes, liberar_ingressos (free em tudo)
```

Pontos para falar:

- As listas são **variáveis do `main`** (`ListaFilmes filmes;` etc.) e são passadas para as funções.
- **Quem altera a lista recebe o endereço** (`cadastrar_filme(&filmes)`), e **quem só lê recebe a lista** (`exibir_filmes(filmes)`). É a regra de passagem de parâmetros vista em sala.
- Depois de cada opção, `pausar()` espera o Enter e limpa a tela.

---

## Parte 3 — O TAD usado: lista simplesmente encadeada com cabeça

Esta é a parte mais importante. Os três TADs usam a **mesma estrutura**, então basta explicar uma vez (com filmes) e dizer que sessões e ingressos são iguais.

### 3.1 Por que lista encadeada (e não vetor)?

> Não sabemos quantos filmes, sessões ou ingressos o cinema vai ter. Um vetor teria um tamanho fixo: ou sobra memória, ou falta espaço. Na lista encadeada, cada item é criado com `malloc` quando precisa e liberado com `free` quando sai. Além disso, para remover não é preciso deslocar os outros elementos, como na lista estática: só mudamos um ponteiro.

### 3.2 As três structs (mostrar em [filmes.h](include/filmes.h))

```c
typedef struct {            // 1) OS DADOS: só as informações do filme
  int codigo;
  char titulo[51];
  int duracao;
} Filme;

typedef struct CaixaFilme { // 2) A CAIXA: um filme + o endereço da próxima caixa
  Filme elem;
  struct CaixaFilme *prox;
} CaixaFilme;

typedef CaixaFilme *ponteiro_filme;   // apelido para "endereço de uma caixa"

typedef struct {            // 3) A LISTA: onde ela começa, onde termina e quantos tem
  ponteiro_filme prim, ult;
  int qtd;
} ListaFilmes;
```

> Separamos os dados (`Filme`) da caixa (`CaixaFilme`). Assim, o que vai para o arquivo é só o `Filme`, sem ponteiro nenhum. E a lista tem uma struct própria com `prim`, `ult` e `qtd`, no modelo dado em sala.

- `struct CaixaFilme *prox` aparece **dentro** da própria struct; por isso ela precisa de nome (`struct CaixaFilme`) antes do `typedef` terminar.
- `ponteiro_filme` é só um apelido para `CaixaFilme *`, para o código ficar mais legível.

### 3.3 O que é a cabeça

A **cabeça** é uma caixa **sem filme** criada logo no início e que fica sempre na frente da lista. `prim` aponta sempre para ela.

```
Lista vazia:                       Lista com 2 filmes:

 prim ─┐                            prim ─┐                       ult ─┐
 ult ──┤                                  ▼                            ▼
       ▼                            ┌─────────┐   ┌─────────┐   ┌─────────┐
  ┌─────────┐                       │ CABEÇA  │──▶│ 1 Matrix│──▶│ 2 Duna  │──▶ NULL
  │ CABEÇA  │──▶ NULL               │ (cod 0) │   │         │   │         │
  └─────────┘                       └─────────┘   └─────────┘   └─────────┘
  qtd = 0                           qtd = 2
```

- **Lista vazia:** `prim == ult` (os dois apontam para a cabeça).
- **Primeiro filme de verdade:** `prim->prox`.
- **Último:** `ult`. Ter o `ult` guardado permite inserir no fim sem percorrer a lista.

> **Por que ter cabeça?** Porque assim **todo filme tem uma caixa antes dele**, até o primeiro. Na hora de remover, a gente sempre liga "a caixa anterior" com "a caixa seguinte", sem caso especial para "e se for o primeiro?". O `prim` nunca muda depois de criado.

### 3.4 As operações (mostrar em [filmes.c](src/filmes.c))

**Inicializar** — [filmes.c:7](src/filmes.c#L7) `inicializa_filmes`

```c
l->prim = (ponteiro_filme)malloc(sizeof(CaixaFilme));  // cria a cabeça
l->ult = l->prim;                                       // vazia: ult = prim
l->prim->prox = NULL;                                   // nada depois dela
l->qtd = 0;
l->prim->elem.codigo = 0;                               // cabeça tem código 0
```

> A cabeça tem código 0 por um motivo: o código de um novo filme é sempre "o código do último + 1". Com a lista vazia, o último é a cabeça, então o primeiro filme recebe 1.

**Inserir no fim** — [filmes.c:18](src/filmes.c#L18) `inserir_filme` — **O(1)**

```c
q = (ponteiro_filme)malloc(sizeof(CaixaFilme));  // 1. cria a caixa
q->elem = x;                                     // 2. coloca o filme
q->prox = NULL;                                  // 3. ela será a última
l->ult->prox = q;                                // 4. a antiga última aponta para ela
l->ult = q;                                      // 5. agora ela é a última
l->qtd++;
```

> Como o código de cada novo item é sempre maior que o de todos os outros, inserir no fim já deixa a lista **em ordem crescente de código**. É o mesmo movimento do "enfileirar" da fila dinâmica.

**Buscar** — [filmes.c:33](src/filmes.c#L33) `buscar_filme` — **O(n)**

Começa em `prim->prox` (pula a cabeça) e anda com `p = p->prox` até achar o código ou chegar em `NULL`. Devolve **o endereço da caixa** (ou `NULL`).

**Percorrer** — [filmes.c:66](src/filmes.c#L66) `exibir_filmes` — **O(n)**

```c
for (p = l.prim->prox; p != NULL; p = p->prox)
```

É o laço padrão de todas as listas: começa depois da cabeça e para no `NULL`.

**Remover** — [filmes.c:83](src/filmes.c#L83) `remover_filme` — **O(n)**

```c
p = l->prim;                                              // começa NA CABEÇA
while (p != l->ult && codigo > p->prox->elem.codigo)      // olha sempre a PRÓXIMA caixa
  p = p->prox;
q = p->prox;            // q = caixa a remover, p = a anterior a ela
p->prox = q->prox;      // p "pula" q
if (q == l->ult)        // se q era a última, p vira a última
  l->ult = p;
l->qtd--;
free(q);                // devolve a memória
```

```
Antes:   [p] ──▶ [q] ──▶ [seguinte]
Depois:  [p] ─────────▶ [seguinte]      free(q)
```

> O `p` para **uma caixa antes** da que queremos tirar, porque numa lista simplesmente encadeada só dá para andar para frente. Como a lista está em ordem, o `while` também para assim que passa do código procurado. Para saber se não achou: `p == l->ult` (chegou ao fim) ou `p->prox->elem.codigo != codigo` (passou dele).

**Liberar** — [filmes.c:145](src/filmes.c#L145) `liberar_filmes`

Guarda a caixa em `aux`, avança `l->prim` para a próxima e só então dá `free(aux)`. Se desse `free` antes de avançar, perderia o endereço da próxima. Libera **inclusive a cabeça**.

### 3.5 Resumo de complexidade (o professor pede Big O)

| Operação | Pior caso | Por quê |
|----------|-----------|---------|
| Inicializar | O(1) | Só cria a cabeça |
| Inserir no fim | O(1) | Usa o `ult`, não percorre |
| Buscar por código | O(n) | Pode ter que olhar todos |
| Remover por código | O(n) | Precisa achar a caixa anterior |
| Exibir / liberar | O(n) | Passa por todas |
| Ocupar ou consultar assento | O(1) | Acesso direto `assentos[i][j]` |

---

## Parte 4 — Matriz de assentos e arquivo binário

### 4.1 A matriz de assentos

**Abrir:** [sessoes.h](include/sessoes.h)

```c
#define FILEIRAS 8
#define COLUNAS 10

typedef struct {
  int codigo, cod_filme;
  int dia, mes, ano, hora, minuto;
  int assentos[FILEIRAS][COLUNAS]; // 0 = livre, 1 = ocupado
} Sessao;
```

- Cada sessão tem a **sua** sala: uma matriz 8×10 de inteiros. `0` = livre, `1` = ocupado.
- O usuário digita a fileira como **letra** (A a H) e a coluna como **número** (1 a 10). Como a matriz começa em **0**, o programa converte: a letra com `- 'A'` (`'C' - 'A'` dá 2, porque em C um `char` é um número) e a coluna com `- 1`.
- A matriz fica **dentro da struct `Sessao`** (nos dados, não na caixa). Assim ela vai **junto para o arquivo**, como no exemplo do teatro visto em sala.
- `Sessao x = {0};` no cadastro zera a struct inteira, inclusive a matriz: todos os assentos começam livres.

### 4.2 Arquivo binário

**Abrir:** [filmes.c:105](src/filmes.c#L105) (`carregar_filmes`) e [filmes.c:125](src/filmes.c#L125) (`salvar_filmes`)

> Binário quer dizer que a struct é copiada para o arquivo **byte a byte, do jeito que está na memória**. Não é texto: abrindo no editor, aparecem símbolos estranhos. A vantagem é que se grava e se lê uma struct inteira com uma única chamada.

| Função | Para que serve |
|--------|----------------|
| `fopen("dados/filmes.bin", "rb")` | Abre para **ler** em binário. Devolve `NULL` se o arquivo não existe |
| `fopen(..., "wb")` | Abre para **gravar** em binário. Apaga o conteúdo antigo |
| `fread(&x, sizeof(Filme), 1, arq)` | Lê **1** struct do tamanho de um `Filme` para dentro de `x`. Devolve 1 se conseguiu |
| `fwrite(&(p->elem), sizeof(Filme), 1, arq)` | Grava **1** struct `Filme` no arquivo |
| `fclose(arq)` | Fecha o arquivo |

**Carregar (ao abrir o programa):**

1. Cria a lista vazia (`inicializa_filmes`).
2. Se o arquivo existe: `while (fread(...) == 1) inserir_filme(l, x);` — cada registro lido vira uma caixa nova.
3. Se não existe (primeira vez que roda): a lista só fica vazia.

**Gravar (ao sair pela opção 0):** abre com `"wb"`, percorre a lista e dá `fwrite` em cada `p->elem`.

Pontos para falar:

- **Só o `elem` vai para o arquivo, nunca o `prox`.** Um endereço de memória não vale nada na próxima execução, porque o `malloc` vai dar outros endereços. Por isso a lista é **remontada** ao carregar.
- **Cada TAD tem seu arquivo:** `filmes.bin` (60 bytes por filme), `sessoes.bin` (348 bytes por sessão, quase tudo é a matriz: 80 × 4 bytes) e `ingressos.bin` (68 bytes por ingresso).
- **Quando grava:** só ao sair, como nos exemplos de aula. Se o programa for fechado à força (Ctrl+C), o que foi feito naquela execução se perde.

---

## Parte 5 — Cada módulo, função por função

### 5.1 Filmes — [filmes.c](src/filmes.c)

| Função | O que faz |
|--------|-----------|
| `inicializa_filmes` | Cria a lista vazia, só com a cabeça (código 0) |
| `inserir_filme` | Coloca uma caixa nova no fim (interna, não está no .h) |
| `buscar_filme` | Devolve a caixa do filme com aquele código, ou `NULL` |
| `cadastrar_filme` | **Opção 1.** Pede título (não pode ser vazio) e duração (30 a 360). O código é `ult + 1` |
| `exibir_filmes` | **Opção 2.** Mostra `[código] título (duração min)` de cada filme |
| `remover_filme` | Tira um filme da lista (o padrão da Parte 3.4) |
| `carregar_filmes` / `salvar_filmes` | Arquivo binário (Parte 4.2) |
| `liberar_filmes` | `free` em todas as caixas |

**Opção 3 — excluir filme** fica em [main.c:20](src/main.c#L20) (`excluir_filme`):

> Ela fica no `main` porque precisa de **duas listas**: os filmes e as sessões. Antes de remover, confere com `filme_tem_sessao` se existe sessão daquele filme. Se existir, não deixa excluir (RN04). Assim nunca fica uma sessão apontando para um filme que não existe.

### 5.2 Sessões — [sessoes.c](src/sessoes.c)

As funções de lista (`inicializa_sessoes`, `inserir_sessao`, `buscar_sessao`, `carregar`, `salvar`, `liberar`) são iguais às de filmes. O que é próprio de sessões:

**`cadastrar_sessao`** — [sessoes.c:96](src/sessoes.c#L96) — **Opção 4.** É a função com mais validações:

1. Precisa ter filme cadastrado. Mostra os filmes e pede o código (tem que existir).
2. **Data na ordem ano → mês → dia.** O dia vem por último porque o limite dele depende do mês e do ano. `dias_do_mes` ([sessoes.c:83](src/sessoes.c#L83)) usa um vetor com os dias de cada mês e troca fevereiro para 29 em ano bissexto (divisível por 4, menos os de século que não são divisíveis por 400).
3. Hora (0 a 23) e minuto (0 a 59).
4. **Tem que terminar até a meia-noite** (RN07): `hora * 60 + minuto + duracao <= 1440`.
5. **Não pode ter conflito de horário** (RN06), verificado por `tem_conflito`.
6. Código = `ult + 1`, e insere.

**`tem_conflito`** — [sessoes.c:56](src/sessoes.c#L56)

> Transformamos os horários em minutos desde a meia-noite: 19h30 vira 1170. O fim é o início mais a duração do filme. Duas sessões no mesmo dia se sobrepõem quando **cada uma começa antes de a outra terminar**:

```
inicio < fim_outra  &&  inicio_outra < fim
```

```
Conflito:      [====A====]
                     [====B====]        A começa antes de B terminar e B antes de A terminar

Sem conflito:  [====A====]
                           [====B====]  B só começa depois de A terminar
```

Como nenhuma sessão passa da meia-noite, basta comparar as do mesmo dia.

**`exibir_sessoes`** — **Opção 5.** Para cada sessão, busca o filme pelo código e mostra `[código] dd/mm/aaaa hh:mm - título`.

**`excluir_sessao`** — [sessoes.c:182](src/sessoes.c#L182) — **Opção 6.** Usa o mesmo padrão de remoção (p para antes da caixa). Antes de remover, chama `tem_ingresso`, que percorre a matriz com dois `for` (fileiras e colunas). Se achar algum `1`, a sessão tem ingresso vendido e não pode ser excluída (RN10).

**`filme_tem_sessao`** — percorre as sessões procurando o código do filme. É usada pelo `excluir_filme`.

### 5.3 Ingressos — [ingressos.c](src/ingressos.c)

**`vender_ingresso`** — [ingressos.c:59](src/ingressos.c#L59) — **Opção 7.** Passo a passo:

1. Mostra as sessões e pede o código. `buscar_sessao` devolve **o endereço da caixa da sessão**.
2. `exibir_mapa` desenha a matriz: `O` livre, `X` ocupado.
3. Pede a fileira com `ler_letra` (A a H) e a coluna com `ler_intervalo` (1 a 10), e converte as duas para índices da matriz.
4. Se `assentos[i][j] == 1`, o assento já está ocupado (RN08).
5. Pede o nome do cliente (não pode ser vazio).
6. Código = `ult + 1`, marca `assentos[i][j] = 1` **na sessão** e insere o ingresso.

> A lista de sessões chega por valor, mas a função consegue mudar a matriz. Isso porque a cópia da `ListaSessoes` tem **os mesmos ponteiros** da original: o `buscar_sessao` devolve o endereço da caixa verdadeira, que está no heap. Mudar `sessao->elem.assentos` muda a sessão de verdade.

**`cancelar_ingresso`** — [ingressos.c:110](src/ingressos.c#L110) — **Opção 8.** Mostra os ingressos, pede o código, acha a caixa com o padrão de remoção, **libera o assento** na sessão (`assentos[i][j] = 0`, RN09) e remove a caixa.

**`exibir_mapa`** — dois `for`: o de fora anda pelas fileiras e o de dentro pelas colunas. Primeiro imprime a linha com os números das colunas; depois, cada fileira começa com a sua letra (`'A' + i`).

> O ingresso guarda `cod_sessao`, `fileira` e `coluna`. A sessão guarda a matriz. As duas informações ficam sempre de acordo porque vender e cancelar mudam as duas ao mesmo tempo.

### 5.4 Utils — [utils.c](src/utils.c)

Funções de apoio para o programa **não quebrar com entrada errada**:

| Função | O que faz |
|--------|-----------|
| `ler_int` | Repete até o usuário digitar um número sozinho na linha. `abc` ou `12abc` não passam. O `scanf` devolve 1 se leu um número, e o `getchar` confere se logo depois veio o Enter |
| `ler_intervalo(min, max)` | Usa `ler_int` e repete até o número estar entre `min` e `max` |
| `ler_letra(ultima)` | Repete até vir uma única letra entre `A` e `ultima`. Aceita minúscula convertendo pela tabela ASCII: `letra - 'a' + 'A'` |
| `ler_string` | Lê uma linha inteira com espaços (`fgets`) e troca o `\n` do final por `\0`. Se o texto for grande demais, descarta o resto |
| `texto_vazio` | Devolve 1 se o texto só tem espaços (impede título ou nome em branco) |
| `limpar_buffer` | Joga fora o que sobrou na linha digitada, até o Enter |
| `pausar` | Espera o Enter e limpa a tela (`clear` no Mac/Linux, `cls` no Windows) |

> Sem isso, digitar uma letra onde se espera um número faz o `scanf` falhar e o menu entrar em laço infinito.

---

## Parte 6 — Prática (o sistema rodando)

**Antes da apresentação**, apagar os dados para começar do zero:

```bash
rm -f dados/*.bin
gcc src/*.c -o cinedoom
./cinedoom
```

Siga os passos abaixo. A coluna "Mostrar" diz o que comentar em cada passo.

| # | Opção | Digitar | Mostrar |
|---|-------|---------|---------|
| 1 | 2 | — | Lista vazia: "Nenhum filme cadastrado" (`prim == ult`) |
| 2 | 1 | `Matrix`, `136` | Recebe o código 1 (cabeça 0 + 1) |
| 3 | 1 | (só Enter) | **Erro:** título vazio |
| 4 | 1 | `Duna`, `20` → depois `155` | Duração fora de 30–360 é pedida de novo. Recebe código 2 |
| 5 | 2 | — | Os dois filmes em ordem de código |
| 6 | 4 | filme `1`, ano `2028`, mês `2`, dia `29`, `19`, `0` | O dia aceita até 29 porque 2028 é bissexto. Sessão 1 |
| 7 | 4 | filme `2`, `2028`, `2`, `29`, `20`, `0` | **Erro:** conflito (19h00–21h16 e 20h00 se sobrepõem) |
| 8 | 4 | filme `2`, `2028`, `2`, `29`, `22`, `30` | **Erro:** Duna termina depois da meia-noite |
| 9 | 4 | filme `2`, `2028`, `3`, `1`, `20`, `0` | Sessão 2 cadastrada |
| 10 | 5 | — | As sessões com data, hora e título |
| 11 | 7 | sessão `1`, fileira `c`, coluna `4`, `Ana` | Mapa todo `O`; a letra minúscula é aceita; ingresso 1 vendido no C4 |
| 12 | 7 | sessão `1`, fileira `C`, coluna `4` | Mapa com `X` no C4 e **erro:** assento ocupado |
| 13 | 7 | sessão `1`, fileira `Z` → `E`, coluna `5`, `Bia` | Fileira Z é pedida de novo. Ingresso 2 no E5 |
| 14 | 3 | filme `1` | **Erro:** o filme tem sessão (RN04) |
| 15 | 6 | sessão `1` | **Erro:** a sessão tem ingresso vendido (RN10) |
| 16 | 6 | sessão `2` | Sessão 2 excluída (não tinha ingresso) |
| 17 | 8 | ingresso `1` | A lista mostra `assento C4`; cancelado, o C4 é liberado |
| 18 | 0 | — | "ATE LOGO": aqui os arquivos são gravados |
| 19 | — | `ls -l dados` | Os 3 arquivos `.bin` criados. Comentar os tamanhos (filmes: 2 × 60 = 120 bytes) |
| 20 | — | `./cinedoom` e opção `7`, sessão `1` | **Persistência:** os dados voltaram e o mapa mostra o `X` só no E5 (o C4 foi cancelado). Sair com `0` |

Se der tempo, digitar `abc` no menu para mostrar que o `ler_int` pede de novo em vez de travar.

---

## Parte 7 — Perguntas prováveis

**Por que lista encadeada e não vetor (lista estática)?**
Não sabemos quantos itens vão existir. A lista cresce com `malloc` só quando precisa, e remover não exige deslocar elementos.

**Para que serve a cabeça?**
Para todo elemento ter uma caixa anterior, inclusive o primeiro. A inserção e a remoção ficam iguais para qualquer posição, e `prim` nunca muda.

**Para que serve o `ult`? E o `qtd`?**
O `ult` permite inserir no fim em O(1), sem percorrer a lista, e também dá o código do último para gerar o próximo. O `qtd` guarda quantos itens há na lista e é atualizado a cada inserção e remoção.

**A lista é ordenada?**
Sim, por código. Como cada código novo é o do último + 1, inserir no fim mantém a ordem. A remoção aproveita isso: o `while` para assim que passa do código procurado.

**Por que separar `Filme` de `CaixaFilme`?**
Os dados ficam separados do encadeamento. O arquivo recebe só o `Filme`, sem ponteiro, e a caixa é só a "embalagem" usada na memória.

**Por que não gravar a lista inteira no arquivo, com os ponteiros?**
Porque os endereços mudam a cada execução. Gravamos só os dados e remontamos a lista ao carregar.

**Por que `(ponteiro_filme)malloc(...)`?**
O `malloc` devolve um `void *` (endereço sem tipo). O cast diz que aquele endereço é de uma `CaixaFilme`. Em C ele é opcional, mas deixa explícito o tipo, como nos exemplos de aula.

**O que acontece se excluir um filme que tem sessão?**
Não deixa (RN04). O mesmo vale para sessão com ingresso (RN10). Por isso nunca existe ingresso de sessão apagada nem sessão de filme apagado.

**E se o programa for fechado sem a opção 0?**
As alterações daquela execução se perdem, porque a gravação acontece ao sair. O que já estava gravado continua no arquivo.

**Por que a matriz fica dentro da `Sessao`?**
Cada sessão tem sua própria sala. Estando nos dados, ela vai para o arquivo junto, e a sessão volta com os assentos certos.

**Qual a complexidade de vender um ingresso?**
Buscar a sessão é O(n). Consultar e marcar o assento é O(1). Inserir o ingresso no fim é O(1). Total: O(n), por causa da busca.

**Por que o código pode se repetir depois de excluir?**
Se o último item for removido, o `ult` volta para o anterior e o próximo cadastrado recebe aquele código de novo. Como ele não existe mais na lista, não há duplicidade.

---

## Cola rápida

| Termo | Em uma frase |
|-------|--------------|
| TAD | Um tipo de dado mais as operações sobre ele, separado em `.h` (o que faz) e `.c` (como faz) |
| Caixa (nó) | Struct com os dados (`elem`) e o endereço da próxima caixa (`prox`) |
| Cabeça | Caixa sem dados no início da lista; `prim` aponta para ela |
| `prim` / `ult` / `qtd` | Cabeça / última caixa / quantos itens |
| Lista vazia | `prim == ult` |
| `malloc` / `free` | Pede memória para uma caixa / devolve essa memória |
| `->` | Acessa um campo através de um ponteiro: `p->elem` é o mesmo que `(*p).elem` |
| `&` | Pega o endereço de uma variável, para a função poder alterá-la |
| `"rb"` / `"wb"` | Abrir arquivo binário para ler / para gravar (apagando o antigo) |
| `fread` / `fwrite` | Lê / grava uma struct inteira no arquivo |
| `sizeof(Filme)` | Quantos bytes um `Filme` ocupa (60) |
