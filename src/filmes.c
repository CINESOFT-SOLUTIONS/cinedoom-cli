#include "filmes.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>

// Insere no fim da lista e devolve o início dela
NoFilme *inserirFilme(NoFilme *lista, Filme f) {
  NoFilme *novo = malloc(sizeof(NoFilme));
  novo->dado = f;
  novo->prox = NULL;

  if (lista == NULL) {
    return novo;
  }
  NoFilme *atual = lista;
  while (atual->prox != NULL) {
    atual = atual->prox;
  }
  atual->prox = novo;
  return lista;
}

NoFilme *buscarFilme(NoFilme *lista, int codigo) {
  for (NoFilme *atual = lista; atual != NULL; atual = atual->prox) {
    if (atual->dado.codigo == codigo) {
      return atual;
    }
  }
  return NULL;
}

NoFilme *cadastrarFilme(NoFilme *lista) {
  Filme f = {0};

  printf("\n========= Cadastrar Filme ==========\n");
  printf("Titulo (ate 50 letras): ");
  lerString(f.titulo, 51);
  if (textoVazio(f.titulo)) {
    printf("O titulo nao pode ser vazio.\n");
    return lista;
  }

  printf("Duracao em minutos (30 a 360): ");
  f.duracao = lerIntervalo(30, 360);

  // A lista fica em ordem de código, então o novo é o último + 1
  f.codigo = 1;
  for (NoFilme *atual = lista; atual != NULL; atual = atual->prox) {
    f.codigo = atual->dado.codigo + 1;
  }

  printf("Filme cadastrado com codigo %d!\n", f.codigo);
  return inserirFilme(lista, f);
}

void listarFilmes(NoFilme *lista) {
  printf("\n============== Filmes ==============\n");
  if (lista == NULL) {
    printf("Nenhum filme cadastrado.\n");
    return;
  }
  for (NoFilme *atual = lista; atual != NULL; atual = atual->prox) {
    printf("[%d] %s (%d min)\n", atual->dado.codigo, atual->dado.titulo,
           atual->dado.duracao);
  }
}

// Tira da lista um filme que existe e devolve o início dela
NoFilme *removerFilme(NoFilme *lista, int codigo) {
  NoFilme *anterior = NULL;
  NoFilme *atual = lista;
  while (atual != NULL && atual->dado.codigo != codigo) {
    anterior = atual;
    atual = atual->prox;
  }
  if (anterior == NULL) {
    lista = atual->prox;
  } else {
    anterior->prox = atual->prox;
  }
  free(atual);
  return lista;
}

NoFilme *carregarFilmes() {
  NoFilme *lista = NULL;
  Filme f;
  FILE *arq = fopen("dados/filmes.bin", "rb");
  if (arq == NULL) {
    return NULL;
  }
  while (fread(&f, sizeof(Filme), 1, arq) == 1) {
    lista = inserirFilme(lista, f);
  }
  fclose(arq);
  return lista;
}

void salvarFilmes(NoFilme *lista) {
  FILE *arq = fopen("dados/filmes.bin", "wb");
  if (arq == NULL) {
    printf("Erro ao salvar filmes.\n");
    return;
  }
  for (NoFilme *atual = lista; atual != NULL; atual = atual->prox) {
    fwrite(&atual->dado, sizeof(Filme), 1, arq);
  }
  fclose(arq);
}

void liberarFilmes(NoFilme *lista) {
  while (lista != NULL) {
    NoFilme *aux = lista;
    lista = lista->prox;
    free(aux);
  }
}
