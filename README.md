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

### Tema

Desenvolver um trabalho contendo TADs (Tipos Abstratos de Dados) definidas pelo grupo. O tema deve ser apresentado ao professor antes de iniciar o desenvolvimento.

### Objetivo

Desenvolver um projeto compreendendo uma área real de mercado, contendo:

- Pelo menos **7 funcionalidades** principais
- Armazenamento de dados em disco (persistência entre execuções)
- TADs bem definidas

---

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

### Compilar: `gcc src/*.c -o cinedoom`

| Parte | Significado |
|-------|-------------|
| `gcc` | Compilador de C: lê o código e gera o programa |
| `src/*.c` | Todos os `.c` da pasta `src` (o `*` quer dizer "todos") |
| `-o cinedoom` | Nome do programa gerado (`-o` de *output*). Sem isso, o arquivo se chama `a.out` |

Os `.h` não entram no comando porque não são compilados sozinhos: cada `.c` inclui os que usa com `#include "../include/filmes.h"`, e o gcc os encontra por esse caminho.

O gcc compila cada `.c` separadamente e depois junta tudo num único programa (etapa chamada de *linkagem*). É nessa etapa que a chamada `cadastrar_filme(&filmes)` do `main.c` é ligada ao código que está em `filmes.c`.

Se o comando não mostrar nada, a compilação deu certo. Em caso de erro, o gcc mostra o arquivo e a linha.

Para ver também os avisos (*warnings*), que apontam trechos suspeitos como variáveis não usadas:

```bash
gcc -Wall -Wextra src/*.c -o cinedoom
```

### Executar: `./cinedoom`

| Parte | Significado |
|-------|-------------|
| `./` | "Nesta pasta": o terminal só procura programas nas pastas do sistema |
| `cinedoom` | O programa gerado na compilação |

Execute sempre a partir da raiz do projeto. O programa abre `dados/filmes.bin`, `dados/sessoes.bin` e `dados/ingressos.bin`, e esses caminhos são relativos à pasta atual. Executando de outra pasta, ele não encontra os dados.

Os dados são carregados ao abrir o programa e gravados quando ele é encerrado pela opção `[0] Sair`.

### Quando compilar de novo

Sempre que algum `.c` ou `.h` for alterado. O executável reflete o código do momento em que foi compilado.

### Começar sem dados

```bash
rm -f dados/*.bin        # apaga os dados gravados (-f evita erro se não houver nenhum)
gcc src/*.c -o cinedoom
./cinedoom
```

### No Windows

Com o gcc instalado (por exemplo, pelo MinGW), o comando de compilação é o mesmo. Para executar, use `cinedoom.exe` no Prompt de Comando ou `.\cinedoom` no PowerShell.

---

## Como funciona (resumo)

- Cada parte do sistema é um **TAD** com interface (`include/*.h`) e implementação (`src/*.c`): filmes, sessões e ingressos.
- Os três TADs usam **lista simplesmente encadeada com cabeça** (`prim`, `ult`, `qtd`), no modelo visto em sala.
- Cada sessão tem uma **matriz 8×10 de assentos** (0 = livre, 1 = ocupado).
- Os dados são gravados em **arquivos binários** (`fwrite`/`fread`): carregados ao abrir e gravados ao sair.

Requisitos e regras de negócio em [REQUISITOS.md](REQUISITOS.md). Funções do sistema em [FUNCOES.md](FUNCOES.md).
