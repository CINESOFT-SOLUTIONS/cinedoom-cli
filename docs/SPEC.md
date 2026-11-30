# Especificação do Sistema — CineDoom CLI

## 1. Estrutura de Arquivos

```
cinedoom-cli/
├── include/    ← filmes.h, sessoes.h, ingressos.h, utils.h
├── src/        ← main.c, filmes.c, sessoes.c, ingressos.c, utils.c
├── dados/      ← filmes.bin, sessoes.bin, ingressos.bin
└── docs/
```

## 2. Funcionalidades

O menu principal tem uma opção para cada funcionalidade e `[0]` para sair.

| ID | Opção | Funcionalidade |
|----|-------|----------------|
| F01 | 1 | Cadastrar filme |
| F02 | 2 | Listar filmes |
| F03 | 3 | Excluir filme |
| F04 | 4 | Cadastrar sessão |
| F05 | 5 | Listar sessões |
| F06 | 6 | Excluir sessão |
| F07 | 7 | Vender ingresso (mostra o mapa de assentos) |
| F08 | 8 | Cancelar ingresso (libera o assento) |

## 3. TADs

| TAD | Estrutura | Justificativa |
|-----|-----------|---------------|
| Filme | Lista simplesmente encadeada | O catálogo cresce sem tamanho definido |
| Sessão | Lista simplesmente encadeada | Para achar conflito basta percorrer a lista uma vez |
| Ingresso | Lista simplesmente encadeada | Não dá para prever o número de vendas |

Dentro de cada nó de sessão há uma matriz 8×10 de assentos (0 = livre, 1 = ocupado). Consultar ou ocupar um assento é O(1). Buscar, inserir e remover nas listas é O(n).

### Dados

```c
typedef struct {
    int codigo;
    char titulo[51];
    int duracao; // em minutos
} Filme;

typedef struct {
    int codigo, codFilme;
    int dia, mes, ano, hora, minuto;
} Sessao;

typedef struct {
    int codigo, codSessao;
    int fileira, coluna;
    char cliente[51];
} Ingresso;
```

Fileira e coluna são guardadas a partir de 0 e mostradas a partir de 1.

## 4. Regras de Negócio

| ID | Regra |
|----|-------|
| RN01 | O código é gerado pelo sistema: o do último da lista + 1. Dois itens da lista nunca têm o mesmo código. |
| RN02 | Título do filme e nome do cliente não podem ser vazios nem só espaços. |
| RN03 | A duração do filme fica entre 30 e 360 minutos. |
| RN04 | Não excluir filme que tenha sessão. |
| RN05 | A sessão precisa de um filme cadastrado e de data e horário válidos. |
| RN06 | Duas sessões do mesmo dia não podem se sobrepor. |
| RN07 | A sessão deve terminar até a meia-noite. |
| RN08 | Só vender assento que existe e está livre, em uma sessão cadastrada. |
| RN09 | Cancelar um ingresso libera o assento. |
| RN10 | Não excluir sessão que tenha ingresso vendido. |

Números fora do intervalo (duração, data, horário, fileira e coluna) são pedidos de novo na hora. O ano vai de 2026 a 2100. A data é pedida na ordem ano, mês, dia: o limite do dia depende do mês (e do ano, por causa de fevereiro).

Se o último item for removido, o código dele pode ser usado de novo.

### Conflito de horário (RN06)

Os horários são convertidos para minutos (`hora * 60 + minuto`) e o fim é `inicio + duracao`. Há conflito quando:

```
mesma data && inicioA < fimB && inicioB < fimA
```

Como a sessão não passa da meia-noite (RN07), só é preciso comparar sessões do mesmo dia.

## 5. Persistência

Cada arquivo guarda as structs da seção 3 em sequência, com `fwrite`, sem ponteiros. O arquivo é regravado após cada operação que altera a lista.

Ordem de carregamento: filmes → sessões → ingressos. A matriz não é gravada: ela é remontada com os ingressos, por isso as sessões precisam vir antes. Ingressos com assento inválido (arquivo danificado) são ignorados.
