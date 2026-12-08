# Especificação do Sistema CineDoom CLI

## 1. Estrutura de Arquivos

```
cinedoom-cli/
├── include/    ← filmes.h, sessoes.h, ingressos.h, utils.h
├── src/        ← main.c, filmes.c, sessoes.c, ingressos.c, utils.c
└── dados/      ← filmes.bin, sessoes.bin, ingressos.bin
```

## 2. Funcionalidades

O menu principal tem uma opção para cada funcionalidade e `[0]` para sair.

| ID | Opção | Funcionalidade |
|----|-------|----------------|
| F01 | 1 | Cadastrar filme |
| F02 | 2 | Exibir filmes |
| F03 | 3 | Excluir filme |
| F04 | 4 | Cadastrar sessão |
| F05 | 5 | Exibir sessões |
| F06 | 6 | Excluir sessão |
| F07 | 7 | Vender ingresso (mostra o mapa de assentos) |
| F08 | 8 | Cancelar ingresso (libera o assento) |

## 3. TADs

| TAD | Estrutura | Justificativa |
|-----|-----------|---------------|
| Filme | Lista simplesmente encadeada com cabeça | Os filmes crescem sem tamanho definido |
| Sessão | Lista simplesmente encadeada com cabeça | Para achar conflito basta percorrer a lista uma vez |
| Ingresso | Lista simplesmente encadeada com cabeça | Não dá para prever o número de vendas |

Cada lista segue o modelo visto em sala: os dados ficam numa struct própria, a **caixa** guarda os dados e o ponteiro `prox`, e a **lista** guarda `prim` (a cabeça, uma caixa sem dados), `ult` (a última caixa) e `qtd`. A lista está vazia quando `prim == ult`.

Dentro de cada sessão há uma matriz 8×10 de assentos (0 = livre, 1 = ocupado).

| Operação | Custo (pior caso) |
|----------|-------------------|
| Inserir no fim (usando `ult`) | O(1) |
| Buscar por código | O(n) |
| Remover por código | O(n) |
| Exibir (percorrer) | O(n) |
| Consultar ou ocupar um assento | O(1) |
| Verificar conflito de horário | O(n · m), n sessões e m filmes (busca do filme de cada sessão) |

### Dados

```c
typedef struct {
  int codigo;
  char titulo[51];
  int duracao; // em minutos
} Filme;

typedef struct {
  int codigo, cod_filme;
  int dia, mes, ano, hora, minuto;
  int assentos[FILEIRAS][COLUNAS]; // 0 = livre, 1 = ocupado
} Sessao;

typedef struct {
  int codigo, cod_sessao;
  int fileira, coluna;
  char cliente[51];
} Ingresso;

// Exemplo da caixa e da lista (igual nos três TADs)
typedef struct CaixaFilme {
  Filme elem;
  struct CaixaFilme *prox;
} CaixaFilme;

typedef CaixaFilme *ponteiro_filme;

typedef struct {
  ponteiro_filme prim, ult;
  int qtd;
} ListaFilmes;
```

Fileira e coluna são guardadas como números a partir de 0. Na tela, a fileira aparece como letra (A a H) e a coluna como número (1 a 10): o assento `fileira = 2, coluna = 3` é mostrado como **C4**.

## 4. Regras de Negócio

| ID | Regra |
|----|-------|
| RN01 | O código é gerado pelo sistema: o do último da lista + 1 (a cabeça tem código 0, então o primeiro é 1). Dois itens da lista nunca têm o mesmo código. |
| RN02 | Título do filme e nome do cliente não podem ser vazios nem só espaços. |
| RN03 | A duração do filme fica entre 30 e 360 minutos. |
| RN04 | Não excluir filme que tenha sessão. |
| RN05 | A sessão precisa de um filme cadastrado e de data e horário válidos. |
| RN06 | Duas sessões do mesmo dia não podem se sobrepor. |
| RN07 | A sessão deve terminar até a meia-noite. |
| RN08 | Só vender assento que existe e está livre, em uma sessão cadastrada. |
| RN09 | Cancelar um ingresso libera o assento. |
| RN10 | Não excluir sessão que tenha ingresso vendido. |

Valores fora do intervalo (duração, data, horário, fileira e coluna) são pedidos de novo na hora. A fileira aceita letra maiúscula ou minúscula. O ano vai de 2026 a 2100. A data é pedida na ordem ano, mês, dia: o limite do dia depende do mês (e do ano, por causa de fevereiro).

Se o último item for removido, o código dele pode ser usado de novo.

### Conflito de horário (RN06)

Os horários são convertidos para minutos (`hora * 60 + minuto`) e o fim é `inicio + duracao`. Há conflito quando:

```
mesma data && inicioA < fimB && inicioB < fimA
```

Como a sessão não passa da meia-noite (RN07), só é preciso comparar sessões do mesmo dia.

## 5. Persistência

| Arquivo | Conteúdo | Tamanho de cada registro |
|---------|----------|--------------------------|
| `dados/filmes.bin` | structs `Filme` | 60 bytes |
| `dados/sessoes.bin` | structs `Sessao` (com a matriz de assentos) | 348 bytes |
| `dados/ingressos.bin` | structs `Ingresso` | 68 bytes |

- Só os dados (`elem`) vão para o arquivo, com `fwrite`. Os ponteiros não são gravados, porque endereços de memória não valem na próxima execução.
- **Ao abrir**: cada lista é inicializada (só com a cabeça) e recebe os registros lidos com `fread`. Se o arquivo não existe, a lista fica vazia.
- **Ao sair** (opção `[0]`): os três arquivos são regravados (`"wb"`) com o conteúdo das listas. Se o programa for fechado de outro jeito (Ctrl+C), as alterações daquela execução se perdem.
- Como a matriz de assentos está dentro da `Sessao`, ela é gravada e lida junto, sem precisar ser remontada a partir dos ingressos.
