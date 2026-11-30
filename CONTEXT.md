# Context — CineDoom CLI

## Visão Geral

Sistema de cinema em C para a disciplina de AED 1: 3 TADs, 8 funcionalidades e persistência em disco. O cinema tem uma única sala. A meta é ficar em até 650 linhas úteis (sem comentários e linhas em branco), com código simples, de alunos do 2º período.

## Módulos

| Módulo | Responsabilidade |
|--------|------------------|
| `filmes` | TAD Filme: cadastrar, listar, remover e persistir |
| `sessoes` | TAD Sessão: cadastrar (com conflito de horário), listar, excluir e persistir |
| `ingressos` | TAD Ingresso: vender, cancelar, mapa de assentos e persistir |
| `utils` | Leitura de números e textos |
| `main.c` | Menu e exclusão de filme (que usa filmes e sessões) |

Cada módulo tem um `.h` em `include/` (struct, nó e funções) e um `.c` em `src/`.

## Decisões de Design

- As três entidades usam lista simplesmente encadeada com inserção no fim.
- Funções que mudam a lista recebem o início e devolvem o novo início. Evita ponteiro duplo e variável global.
- A matriz de assentos fica no nó da sessão, fora da struct `Sessao`, e por isso não é gravada em disco.
- O menu é plano: uma opção por funcionalidade.
- Os dados são salvos após cada operação que altera as listas.

## Persistência

`dados/filmes.bin`, `dados/sessoes.bin` e `dados/ingressos.bin`. As sessões precisam ser carregadas antes dos ingressos, que remontam a matriz de assentos.

Os `.bin` da versão antiga (12 funcionalidades) não são compatíveis.

## Limitações

- Não há atualização de filme ou sessão. Para excluir um filme com sessões, é preciso cancelar os ingressos e excluir as sessões antes.
- O ano mínimo da sessão é 2026, mas não há comparação com a data de hoje.
- Toda sessão termina até a meia-noite.

## Como Compilar

```bash
gcc src/main.c src/filmes.c src/sessoes.c src/ingressos.c src/utils.c -I include -o cinedoom
./cinedoom
```

Campos, regras e formato dos arquivos estão em `docs/SPEC.md`.
