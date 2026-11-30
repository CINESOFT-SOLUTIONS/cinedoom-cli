#include "filmes.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>

// Insere no fim da lista e devolve o início dela
NoFilme *inserirFilme(NoFilme *lista, Filme f) {
  // Cria o nó novo; o prox é NULL porque ele será o último da lista
  NoFilme *novo = malloc(sizeof(NoFilme));
  novo->dado = f;
  novo->prox = NULL;

  // Se a lista está vazia, o nó novo vira o primeiro
  if (lista == NULL) {
    return novo;
  }

  // Anda até o último nó da lista
  NoFilme *atual = lista;
  while (atual->prox != NULL) {
    atual = atual->prox;
  }
  atual->prox = novo;
  return lista;
}

// Procura o filme pelo código e devolve o nó dele (ou NULL se não achar)
NoFilme *buscarFilme(NoFilme *lista, int codigo) {
  // Percorre a lista: atual começa no primeiro nó e avança até chegar em NULL
  for (NoFilme *atual = lista; atual != NULL; atual = atual->prox) {
    if (atual->dado.codigo == codigo) {
      return atual;
    }
  }
  return NULL;
}

// Pede os dados, valida e insere na lista. Se algo for inválido, devolve a lista sem mudar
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

// Mostra todos os filmes, um por linha
void listarFilmes(NoFilme *lista) {
  printf("\n============== Filmes ==============\n");
  if (lista == NULL) {
    printf("Nenhum filme cadastrado.\n");
    return;
  }

  // Mostra cada filme da lista
  for (NoFilme *atual = lista; atual != NULL; atual = atual->prox) {
    printf("[%d] %s (%d min)\n", atual->dado.codigo, atual->dado.titulo,
           atual->dado.duracao);
  }
}

// Tira da lista um filme que existe e devolve o início dela
NoFilme *removerFilme(NoFilme *lista, int codigo) {
  // Procura o filme guardando também o nó anterior a ele
  NoFilme *anterior = NULL;
  NoFilme *atual = lista;
  while (atual != NULL && atual->dado.codigo != codigo) {
    anterior = atual;
    atual = atual->prox;
  }

  // Se era o primeiro nó, o início da lista muda; senão, o anterior passa a apontar para o próximo
  if (anterior == NULL) {
    lista = atual->prox;
  } else {
    anterior->prox = atual->prox;
  }
  free(atual);
  return lista;
}

// Lê o arquivo e monta a lista (se o arquivo não existe, a lista começa vazia)
NoFilme *carregarFilmes() {
  NoFilme *lista = NULL;
  Filme f;

  // "rb" abre o arquivo para leitura em binário
  FILE *arq = fopen("dados/filmes.bin", "rb");

  // Sem arquivo ainda (primeira vez que o programa roda): lista vazia
  if (arq == NULL) {
    return NULL;
  }

  // O fread devolve 1 enquanto conseguir ler um registro inteiro do arquivo
  while (fread(&f, sizeof(Filme), 1, arq) == 1) {
    lista = inserirFilme(lista, f);
  }
  fclose(arq);
  return lista;
}

// Regrava o arquivo com todos os filmes da lista
void salvarFilmes(NoFilme *lista) {
  // "wb" abre para escrita em binário e apaga o conteúdo antigo
  FILE *arq = fopen("dados/filmes.bin", "wb");

  // Não conseguiu abrir o arquivo (por exemplo, a pasta dados não existe)
  if (arq == NULL) {
    printf("Erro ao salvar filmes.\n");
    return;
  }

  // Grava cada filme no arquivo (o fwrite grava a struct inteira de uma vez)
  for (NoFilme *atual = lista; atual != NULL; atual = atual->prox) {
    fwrite(&atual->dado, sizeof(Filme), 1, arq);
  }
  fclose(arq);
}

// Libera a memória de todos os nós (usada antes de encerrar o programa)
void liberarFilmes(NoFilme *lista) {
  while (lista != NULL) {
    // Guarda o nó, avança para o próximo e só então libera
    NoFilme *aux = lista;
    lista = lista->prox;
    free(aux);
  }
}
