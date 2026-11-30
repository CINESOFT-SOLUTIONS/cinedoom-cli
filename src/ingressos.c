#include "ingressos.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>

// Insere no fim da lista e devolve o início dela
NoIngresso *inserirIngresso(NoIngresso *lista, Ingresso ing) {
  NoIngresso *novo = malloc(sizeof(NoIngresso));
  novo->dado = ing;
  novo->prox = NULL;

  if (lista == NULL) {
    return novo;
  }
  NoIngresso *atual = lista;
  while (atual->prox != NULL) {
    atual = atual->prox;
  }
  atual->prox = novo;
  return lista;
}

void exibirMapa(NoSessao *sessao) {
  printf("\nMapa de assentos (O = livre, X = ocupado)\n\n   ");
  for (int j = 0; j < COLUNAS; j++) {
    printf("%3d", j + 1);
  }
  printf("\n");
  for (int i = 0; i < FILEIRAS; i++) {
    printf("%3d", i + 1);
    for (int j = 0; j < COLUNAS; j++) {
      if (sessao->assentos[i][j] == 1) {
        printf("  X");
      } else {
        printf("  O");
      }
    }
    printf("\n");
  }
}

NoIngresso *venderIngresso(NoIngresso *lista, NoSessao *sessoes,
                           NoFilme *filmes) {
  Ingresso ing = {0};

  printf("\n========= Vender Ingresso ==========\n");
  if (sessoes == NULL) {
    printf("Nenhuma sessao cadastrada. Cadastre uma sessao antes.\n");
    return lista;
  }
  listarSessoes(sessoes, filmes);
  printf("\nCodigo da sessao: ");
  ing.codSessao = lerInt();
  NoSessao *sessao = buscarSessao(sessoes, ing.codSessao);
  if (sessao == NULL) {
    printf("Sessao nao encontrada.\n");
    return lista;
  }

  exibirMapa(sessao);
  // O usuário conta a partir de 1 e a matriz a partir de 0
  printf("\nFileira (1 a %d): ", FILEIRAS);
  ing.fileira = lerIntervalo(1, FILEIRAS) - 1;
  printf("Coluna (1 a %d): ", COLUNAS);
  ing.coluna = lerIntervalo(1, COLUNAS) - 1;
  if (sessao->assentos[ing.fileira][ing.coluna] == 1) {
    printf("Esse assento ja esta ocupado.\n");
    return lista;
  }

  printf("Nome do cliente (ate 50 letras): ");
  lerString(ing.cliente, 51);
  if (textoVazio(ing.cliente)) {
    printf("O nome nao pode ser vazio.\n");
    return lista;
  }

  // A lista fica em ordem de código, então o novo é o último + 1
  ing.codigo = 1;
  for (NoIngresso *atual = lista; atual != NULL; atual = atual->prox) {
    ing.codigo = atual->dado.codigo + 1;
  }

  sessao->assentos[ing.fileira][ing.coluna] = 1;
  printf("Ingresso vendido com codigo %d!\n", ing.codigo);
  return inserirIngresso(lista, ing);
}

NoIngresso *cancelarIngresso(NoIngresso *lista, NoSessao *sessoes) {
  printf("\n======== Cancelar Ingresso =========\n");
  if (lista == NULL) {
    printf("Nenhum ingresso vendido.\n");
    return lista;
  }

  // Mostra os ingressos para o usuário escolher
  for (NoIngresso *atual = lista; atual != NULL; atual = atual->prox) {
    printf("[%d] %s - sessao %d, fileira %d, coluna %d\n", atual->dado.codigo,
           atual->dado.cliente, atual->dado.codSessao, atual->dado.fileira + 1,
           atual->dado.coluna + 1);
  }

  printf("\nCodigo do ingresso: ");
  int codigo = lerInt();
  NoIngresso *anterior = NULL, *atual = lista;
  while (atual != NULL && atual->dado.codigo != codigo) {
    anterior = atual;
    atual = atual->prox;
  }
  if (atual == NULL) {
    printf("Ingresso nao encontrado.\n");
    return lista;
  }

  // Libera o assento na sessão
  NoSessao *sessao = buscarSessao(sessoes, atual->dado.codSessao);
  if (sessao != NULL) {
    sessao->assentos[atual->dado.fileira][atual->dado.coluna] = 0;
  }

  if (anterior == NULL) {
    lista = atual->prox;
  } else {
    anterior->prox = atual->prox;
  }
  free(atual);
  printf("Ingresso cancelado!\n");
  return lista;
}

// Carrega os ingressos e marca os assentos ocupados
NoIngresso *carregarIngressos(NoSessao *sessoes) {
  NoIngresso *lista = NULL;
  Ingresso ing;
  FILE *arq = fopen("dados/ingressos.bin", "rb");
  if (arq == NULL) {
    return NULL;
  }
  while (fread(&ing, sizeof(Ingresso), 1, arq) == 1) {
    // Ignora ingresso com assento inválido (arquivo danificado)
    if (ing.fileira < 0 || ing.fileira >= FILEIRAS || ing.coluna < 0 ||
        ing.coluna >= COLUNAS) {
      continue;
    }
    lista = inserirIngresso(lista, ing);
    NoSessao *sessao = buscarSessao(sessoes, ing.codSessao);
    if (sessao != NULL) {
      sessao->assentos[ing.fileira][ing.coluna] = 1;
    }
  }
  fclose(arq);
  return lista;
}

void salvarIngressos(NoIngresso *lista) {
  FILE *arq = fopen("dados/ingressos.bin", "wb");
  if (arq == NULL) {
    printf("Erro ao salvar ingressos.\n");
    return;
  }
  for (NoIngresso *atual = lista; atual != NULL; atual = atual->prox) {
    fwrite(&atual->dado, sizeof(Ingresso), 1, arq);
  }
  fclose(arq);
}

void liberarIngressos(NoIngresso *lista) {
  while (lista != NULL) {
    NoIngresso *aux = lista;
    lista = lista->prox;
    free(aux);
  }
}
