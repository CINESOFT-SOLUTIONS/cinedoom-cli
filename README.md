# CineDoom - CLI

> Sistema de gerenciamento de cinema via terminal, desenvolvido em C como trabalho da disciplina de Algoritmos e Estruturas de Dados 1.

## Equipe

| Matrícula | Nome |
|---|------|
| 202602990 | Carlos Eduardo Freire da Silva |
| 202602992 | Gabriel Henrique Lourenço Dias |
| 202605511 | Kayque Vicente Silva |
| 202600700 | Yury Nogueira de Oliveira Silva |

- **Disciplina:** Algoritmos e Estruturas de Dados 1
- **Professor:** Dr. Edmundo Sérgio Spoto
- **Instituição:** Universidade Federal de Goiás, Instituto de Informática
- **Data de Entrega:** 08/12/2026

---

## Especificação do Projeto

### Proposta

Desenvolver um trabalho contendo TADs (Tipos Abstratos de Dados) definidas pelo grupo. O tema deve ser apresentado ao professor antes de iniciar o desenvolvimento.

### Objetivo

Desenvolver um projeto compreendendo uma área real de mercado, contendo:

- Pelo menos **7 funcionalidades** principais
- Armazenamento de dados em disco (persistência entre execuções)
- TADs bem definidas

---

## Tema Escolhido

**Gerenciamento de cinema.** O sistema simula a bilheteria de um cinema com uma sala de 8 fileiras (A a H) e 10 assentos por fileira. O funcionário cadastra os filmes em cartaz, monta a programação com as sessões de cada filme (data e horário) e vende os ingressos, escolhendo o assento no mapa da sala.

Escolhemos esse tema porque ele usa naturalmente as estruturas vistas na disciplina: filmes, sessões e ingressos são listas que crescem e diminuem durante o uso, e o mapa de assentos é uma matriz. Ele também traz regras de um cinema real, como não marcar duas sessões no mesmo horário, não vender o mesmo assento duas vezes e não excluir um filme que ainda tem sessão.

## Funcionalidades Escolhidas

- [x] Cadastrar filme
- [x] Exibir filmes
- [x] Excluir filme
- [x] Cadastrar sessão
- [x] Exibir sessões
- [x] Excluir sessão
- [x] Vender ingresso
- [x] Cancelar ingresso

---

## Como compilar e executar

Na raiz do projeto (a pasta `cinedoom-cli`):

```bash
gcc src/*.c -o cinedoom
./cinedoom
```

O `gcc` compila todos os `.c` da pasta `src` e gera o programa `cinedoom`. Os `.h` não entram no comando, porque cada `.c` já os inclui com `#include`.

Execute sempre a partir da raiz: o programa lê e grava os arquivos em `dados/` usando caminhos relativos. Os dados são carregados ao abrir o programa e gravados ao sair pela opção `[0] Sair`.

Para começar sem dados, apague os arquivos gravados:

```bash
rm -f dados/*.bin
```

---

## Resumo

- Cada parte do sistema é um **TAD** com interface (`include/*.h`) e implementação (`src/*.c`): filmes, sessões e ingressos.
- Os três TADs usam **lista simplesmente encadeada com cabeça** (`prim`, `ult`, `qtd`), no modelo visto em sala.
- Cada sessão tem uma **matriz 8×10 de assentos** (0 = livre, 1 = ocupado).
- Os dados são gravados em **arquivos binários** (`fwrite`/`fread`): carregados ao abrir e gravados ao sair.

Requisitos e regras de negócio estão em [REQUISITOS.md](REQUISITOS.md). Funções do sistema estão em [FUNCOES.md](FUNCOES.md).
