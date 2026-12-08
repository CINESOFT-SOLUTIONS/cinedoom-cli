# Funções do CineDoom CLI

O sistema tem **40 funções** em 5 arquivos. 

| Arquivo | Funções |
|---------|---------|
| [filmes.c](src/filmes.c) | 9 |
| [sessoes.c](src/sessoes.c) | 13 |
| [ingressos.c](src/ingressos.c) | 8 |
| [utils.c](src/utils.c) | 7 |
| [main.c](src/main.c) | 3 |

---

## 1. Como as funções se dividem

### Por papel

| Papel | O que fazem | São iguais entre os módulos? |
|-------|-------------|------------------------------|
| **Operações da lista** | Criar, inserir, buscar, remover, carregar, salvar e liberar | **Sim.** O código é o mesmo nos três TADs; só mudam os nomes e o tipo do dado |
| **Funcionalidades do menu** | Uma para cada opção de 1 a 8: pedem os dados, validam e chamam as operações da lista | **Não.** Cada uma tem as suas regras |
| **Regras (verificações)** | Respondem sim (1) ou não (0) a uma pergunta, ou fazem um cálculo | Não |
| **Exibição** | Mostram o menu e o mapa de assentos | Não |
| **Utilitárias** | Leem números ou letras digitados e limpam a tela | Não se aplica (só existem em utils.c) |
| **`main`** | Carrega os dados, repete o menu, grava ao sair e libera a memória | Não se aplica (só existe uma) |

### Por tipo de retorno

| Retorno | Quando é usado | Exemplos |
|---------|----------------|----------|
| `void` | A função faz algo e não precisa devolver nada | `cadastrar_filme`, `inserir_filme`, `salvar_filmes` |
| `int` | Devolve um número ou um sim/não (1/0) | `ler_int`, `tem_conflito`, `dias_do_mes` |
| `char` | Devolve um caractere | `ler_letra` (a letra da fileira, em maiúscula) |
| `ponteiro_filme` / `ponteiro_sessao` | Devolve o endereço de uma caixa da lista, ou `NULL` se não achar | `buscar_filme`, `buscar_sessao` |

A busca devolve o **endereço** da caixa, e não uma cópia, porque `vender_ingresso` e `cancelar_ingresso` precisam alterar a matriz de assentos da sessão que está na lista.

### Públicas e internas

- **Públicas:** têm o protótipo no `.h` e podem ser chamadas pelo `main` e pelos outros módulos.
- **Internas:** existem só dentro do `.c`. O `main` não consegue chamá-las, então não dá para, por exemplo, inserir um filme sem passar pelas validações do `cadastrar_filme`.

### Passagem de parâmetros

- Quem **altera** a lista recebe o endereço dela: `cadastrar_filme(ListaFilmes *l)`, chamada como `cadastrar_filme(&filmes)`.
- Quem **só lê** recebe a lista: `exibir_filmes(ListaFilmes l)`, chamada como `exibir_filmes(filmes)`.

---

## 2. Operações da lista (iguais nos três TADs)

Os exemplos estão com filmes. Em sessões e ingressos é o mesmo código, trocando `filme`/`Filme` por `sessao`/`Sessao` ou `ingresso`/`Ingresso`.

| Função | Acesso | O que faz | Custo |
|--------|--------|-----------|-------|
| `void inicializa_filmes(ListaFilmes *l)` | Interna | Cria a cabeça (caixa sem dados, código 0) e deixa `prim == ult` e `qtd = 0` | O(1) |
| `void inserir_filme(ListaFilmes *l, Filme x)` | Interna | Cria uma caixa com `malloc` e liga no fim, usando o `ult` | O(1) |
| `ponteiro_filme buscar_filme(ListaFilmes l, int codigo)` | Pública | Anda a partir de `prim->prox` até achar o código. Devolve a caixa ou `NULL` | O(n) |
| `void remover_filme(ListaFilmes *l, int codigo)` | Pública | Para na caixa anterior, faz ela "pular" a do filme e dá `free` | O(n) |
| `void carregar_filmes(ListaFilmes *l)` | Pública | Inicializa a lista e insere cada registro lido com `fread` de `dados/filmes.bin` | O(n) |
| `void salvar_filmes(ListaFilmes l)` | Pública | Abre o arquivo com `"wb"` e grava cada `elem` com `fwrite` | O(n) |
| `void liberar_filmes(ListaFilmes *l)` | Pública | Dá `free` em todas as caixas, inclusive a cabeça | O(n) |

Variações:

- **Sessões** têm todas as operações. A remoção fica dentro de `excluir_sessao`.
- **Ingressos** não têm `buscar_ingresso`, porque nenhuma outra parte do sistema precisa procurar um ingresso. A remoção fica dentro de `cancelar_ingresso`.

---

## 3. Funcionalidades do menu

| Opção | Função | Arquivo | O que faz | Regras |
|-------|--------|---------|-----------|--------|
| 1 | `void cadastrar_filme(ListaFilmes *l)` | filmes.c | Pede título e duração e gera o código (`ult + 1`) | RN01, RN02, RN03 |
| 2 | `void exibir_filmes(ListaFilmes l)` | filmes.c | Mostra `[código] título (duração min)` | Nenhuma |
| 3 | `void excluir_filme(ListaFilmes *filmes, ListaSessoes sessoes)` | main.c | Confere se o filme existe e se não tem sessão, e chama `remover_filme` | RN04 |
| 4 | `void cadastrar_sessao(ListaSessoes *l, ListaFilmes filmes)` | sessoes.c | Pede filme, data (ano → mês → dia) e horário, e valida meia-noite e conflito | RN01, RN05, RN06, RN07 |
| 5 | `void exibir_sessoes(ListaSessoes l, ListaFilmes filmes)` | sessoes.c | Mostra `[código] dd/mm/aaaa hh:mm - título` | Nenhuma |
| 6 | `void excluir_sessao(ListaSessoes *l, ListaFilmes filmes)` | sessoes.c | Remove a sessão se ela não tiver ingresso vendido | RN10 |
| 7 | `void vender_ingresso(ListaIngressos *l, ListaSessoes sessoes, ListaFilmes filmes)` | ingressos.c | Mostra o mapa, pede fileira (letra), coluna (número) e nome, e marca o assento com 1 | RN01, RN02, RN08 |
| 8 | `void cancelar_ingresso(ListaIngressos *l, ListaSessoes sessoes)` | ingressos.c | Remove o ingresso e volta o assento para 0 | RN09 |

`excluir_filme` fica no `main.c` porque precisa de duas listas: filmes e sessões.

As regras de negócio (RN) estão descritas em [REQUISITOS.md](REQUISITOS.md).

---

## 4. Regras (verificações) em sessoes.c

Todas são internas, menos `filme_tem_sessao`, que é usada pelo `main`.

| Função | Pergunta que responde | Usada por |
|--------|-----------------------|-----------|
| `int filme_tem_sessao(ListaSessoes l, int cod_filme)` | Esse filme tem alguma sessão? | `excluir_filme` |
| `int tem_conflito(ListaSessoes l, ListaFilmes filmes, Sessao x, int duracao)` | O horário novo se sobrepõe a outra sessão no mesmo dia? | `cadastrar_sessao` |
| `int tem_ingresso(Sessao x)` | Algum assento da matriz está ocupado? | `excluir_sessao` |
| `int dias_do_mes(int mes, int ano)` | Quantos dias tem o mês? (fevereiro tem 29 em ano bissexto) | `cadastrar_sessao` |

**Conflito de horário:** os horários viram minutos (`hora * 60 + minuto`) e o fim é o início mais a duração. Há conflito quando `inicio < fim_outra && inicio_outra < fim`.

---

## 5. Exibição

| Função | Arquivo | O que faz |
|--------|---------|-----------|
| `void exibir_menu()` | main.c | Mostra as opções de 0 a 8 |
| `void exibir_mapa(Sessao x)` | ingressos.c (interna) | Desenha a matriz 8×10 com `O` (livre) e `X` (ocupado), usando dois `for`. As fileiras aparecem como letras (`'A' + i`) e as colunas como números |

---

## 6. Utilitárias em utils.c

| Função | Acesso | O que faz |
|--------|--------|-----------|
| `int ler_int()` | Pública | Repete até o usuário digitar um número sozinho na linha |
| `int ler_intervalo(int min, int max)` | Pública | Usa `ler_int` e repete até o número estar entre `min` e `max` |
| `char ler_letra(char ultima)` | Pública | Repete até o usuário digitar uma única letra entre `A` e `ultima` (minúscula também vale) e devolve em maiúscula |
| `void ler_string(char *texto, int tamanho)` | Pública | Lê a linha inteira com `fgets` e troca o `\n` final por `\0` |
| `int texto_vazio(char *texto)` | Pública | Devolve 1 se o texto só tem espaços |
| `void pausar()` | Pública | Espera o Enter e limpa a tela |
| `void limpar_buffer()` | Interna | Descarta o que sobrou na linha digitada, até o Enter |

Sem essas funções, digitar uma letra onde se espera um número faz o `scanf` falhar e o menu entrar em laço infinito.

---

## 7. main

`int main()` em [main.c](src/main.c):

1. **Carrega:** `carregar_filmes`, `carregar_sessoes`, `carregar_ingressos`.
2. **Repete o menu:** `exibir_menu`, `ler_int` e um `switch` que chama a função da opção, até o usuário digitar 0.
3. **Grava ao sair:** `salvar_filmes`, `salvar_sessoes`, `salvar_ingressos`.
4. **Libera:** `liberar_filmes`, `liberar_sessoes`, `liberar_ingressos`.
