#include "../include/filmes.h"
#include "../include/utils.h"
#include <stdio.h>
#include <stdlib.h>

// Cria a cabeça: uma caixa sem filme que fica sempre no início da lista
void inicializa_filmes(ListaFilmes *l) {
  l->prim = (ponteiro_filme)malloc(sizeof(CaixaFilme));
  l->ult = l->prim;
  l->prim->prox = NULL;
  l->qtd = 0;

  // A cabeça tem código 0, assim o primeiro cadastrado recebe o código 1
  l->prim->elem.codigo = 0;
}

// Insere no fim da lista (como os códigos só crescem, ela continua em ordem de código)
void inserir_filme(ListaFilmes *l, Filme x) {
  ponteiro_filme q;

  // Cria a caixa nova; o prox é NULL porque ela será a última
  q = (ponteiro_filme)malloc(sizeof(CaixaFilme));
  q->elem = x;
  q->prox = NULL;

  // A última caixa passa a apontar para a nova, e a nova vira a última
  l->ult->prox = q;
  l->ult = q;
  l->qtd++;
}

// Procura o filme pelo código e devolve a caixa dele (ou NULL se não achar)
ponteiro_filme buscar_filme(ListaFilmes l, int codigo) {
  // O primeiro filme fica na caixa depois da cabeça
  ponteiro_filme p = l.prim->prox;

  while (p != NULL && p->elem.codigo != codigo) {
    p = p->prox;
  }
  return p;
}

// Pede os dados, valida e insere na lista. Se algo for inválido, a lista não muda
void cadastrar_filme(ListaFilmes *l) {
  Filme x = {0};

  printf("\n========= Cadastrar Filme ==========\n");
  printf("Titulo (ate 50 letras): ");
  ler_string(x.titulo, 51);
  if (texto_vazio(x.titulo)) {
    printf("O titulo nao pode ser vazio.\n");
    return;
  }

  printf("Duracao em minutos (30 a 360): ");
  x.duracao = ler_intervalo(30, 360);

  /* A lista fica em ordem de código, então o novo é o código do último + 1
     (com a lista vazia, o último é a cabeça) */
  x.codigo = l->ult->elem.codigo + 1;

  inserir_filme(l, x);
  printf("Filme cadastrado com codigo %d!\n", x.codigo);
}

// Mostra todos os filmes, um por linha
void exibir_filmes(ListaFilmes l) {
  ponteiro_filme p;

  printf("\n============== Filmes ==============\n");
  if (l.prim == l.ult) {
    printf("Nenhum filme cadastrado.\n");
    return;
  }

  // Percorre a lista a partir da caixa depois da cabeça até chegar em NULL
  for (p = l.prim->prox; p != NULL; p = p->prox) {
    printf("[%d] %s (%d min)\n", p->elem.codigo, p->elem.titulo,
           p->elem.duracao);
  }
}

// Tira da lista um filme que existe e libera a caixa dele
void remover_filme(ListaFilmes *l, int codigo) {
  ponteiro_filme p, q;

  /* p para na caixa anterior à do filme
     (graças à cabeça, até o primeiro filme tem uma anterior) */
  p = l->prim;
  while (p != l->ult && codigo > p->prox->elem.codigo) {
    p = p->prox;
  }

  // q é a caixa do filme; p passa a apontar para a caixa seguinte a ela
  q = p->prox;
  p->prox = q->prox;

  // Se q era a última caixa, p passa a ser a última
  if (q == l->ult) {
    l->ult = p;
  }
  l->qtd--;
  free(q);
}

/* Lê o arquivo e insere cada filme na lista
   (se o arquivo não existe, a lista continua vazia) */
void carregar_filmes(ListaFilmes *l) {
  Filme x;

  // "rb" abre o arquivo para leitura em binário
  FILE *arq = fopen("dados/filmes.bin", "rb");

  // Cria a lista vazia (só com a cabeça), mesmo que o arquivo não exista
  inicializa_filmes(l);

  // Se arq é NULL, o arquivo ainda não existe (primeira vez que o programa roda)
  if (arq != NULL) {
    // O fread devolve 1 enquanto conseguir ler um registro inteiro do arquivo
    while (fread(&x, sizeof(Filme), 1, arq) == 1) {
      inserir_filme(l, x);
    }
    fclose(arq);
  }
}

// Regrava o arquivo com todos os filmes da lista
void salvar_filmes(ListaFilmes l) {
  ponteiro_filme p;

  // "wb" abre para escrita em binário e apaga o conteúdo antigo
  FILE *arq = fopen("dados/filmes.bin", "wb");

  // Não conseguiu abrir o arquivo (por exemplo, a pasta dados não existe)
  if (arq == NULL) {
    printf("Erro ao salvar filmes.\n");
    return;
  }

  // Grava cada filme no arquivo (o fwrite grava a struct inteira de uma vez)
  for (p = l.prim->prox; p != NULL; p = p->prox) {
    fwrite(&(p->elem), sizeof(Filme), 1, arq);
  }
  fclose(arq);
}

// Libera a memória de todas as caixas, começando pela cabeça (usada antes de encerrar)
void liberar_filmes(ListaFilmes *l) {
  ponteiro_filme aux;

  while (l->prim != NULL) {
    // Guarda a caixa, avança para a próxima e só então libera
    aux = l->prim;
    l->prim = l->prim->prox;
    free(aux);
  }
}
