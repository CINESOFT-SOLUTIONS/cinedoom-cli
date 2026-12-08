#ifndef SESSOES_H
#define SESSOES_H

#include "filmes.h"

// Tamanho da sala (uma só): 8 fileiras com 10 assentos cada
#define FILEIRAS 8
#define COLUNAS 10

/* Dados de uma sessão;
   a matriz de assentos fica aqui dentro, então vai junto para o arquivo */
typedef struct {
  int codigo, cod_filme;
  int dia, mes, ano, hora, minuto;
  int assentos[FILEIRAS][COLUNAS]; // 0 = livre, 1 = ocupado
} Sessao;

// Caixa da lista: guarda uma sessão e aponta para a próxima caixa
typedef struct CaixaSessao {
  Sessao elem;
  struct CaixaSessao *prox;
} CaixaSessao;

typedef CaixaSessao *ponteiro_sessao;

/* Lista com cabeça:
   prim aponta para a cabeça (caixa sem sessão) e ult para a última caixa */
typedef struct {
  ponteiro_sessao prim, ult;
  int qtd;
} ListaSessoes;

// Devolve a caixa da sessão com esse código, ou NULL se não existir
ponteiro_sessao buscar_sessao(ListaSessoes l, int codigo);

// Lê os dados, valida (data, horário e conflito) e insere a sessão na lista
void cadastrar_sessao(ListaSessoes *l, ListaFilmes filmes);

// Remove uma sessão que não tenha ingresso vendido
void excluir_sessao(ListaSessoes *l, ListaFilmes filmes);

// Mostra todas as sessões com o título do filme
void exibir_sessoes(ListaSessoes l, ListaFilmes filmes);

// Devolve 1 se existe sessão desse filme e 0 se não existe
int filme_tem_sessao(ListaSessoes l, int cod_filme);

/* Cria a lista vazia (só com a cabeça)
   e insere nela as sessões gravadas em dados/sessoes.bin */
void carregar_sessoes(ListaSessoes *l);

// Grava a lista em dados/sessoes.bin
void salvar_sessoes(ListaSessoes l);

// Libera a memória de todas as caixas, inclusive a cabeça
void liberar_sessoes(ListaSessoes *l);

#endif
