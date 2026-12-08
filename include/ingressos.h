#ifndef INGRESSOS_H
#define INGRESSOS_H

#include "sessoes.h"

// Dados de um ingresso (é o que vai para o arquivo)
typedef struct {
  int codigo, cod_sessao;
  int fileira, coluna;
  char cliente[51];
} Ingresso;

// Caixa da lista: guarda um ingresso e aponta para a próxima caixa
typedef struct CaixaIngresso {
  Ingresso elem;
  struct CaixaIngresso *prox;
} CaixaIngresso;

typedef CaixaIngresso *ponteiro_ingresso;

/* Lista com cabeça:
   prim aponta para a cabeça (caixa sem ingresso) e ult para a última caixa */
typedef struct {
  ponteiro_ingresso prim, ult;
  int qtd;
} ListaIngressos;

// Vende um ingresso e ocupa o assento na sessão
void vender_ingresso(ListaIngressos *l, ListaSessoes sessoes, ListaFilmes filmes);

// Cancela um ingresso e libera o assento
void cancelar_ingresso(ListaIngressos *l, ListaSessoes sessoes);

/* Cria a lista vazia (só com a cabeça)
   e insere nela os ingressos gravados em dados/ingressos.bin */
void carregar_ingressos(ListaIngressos *l);

// Grava a lista em dados/ingressos.bin
void salvar_ingressos(ListaIngressos l);

// Libera a memória de todas as caixas, inclusive a cabeça
void liberar_ingressos(ListaIngressos *l);

#endif
