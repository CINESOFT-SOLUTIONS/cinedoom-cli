#ifndef FILMES_H
#define FILMES_H

// Dados de um filme (é o que vai para o arquivo)
typedef struct {
  int codigo;
  char titulo[51];
  int duracao; // Em minutos
} Filme;

// Caixa da lista: guarda um filme e aponta para a próxima caixa
typedef struct CaixaFilme {
  Filme elem;
  struct CaixaFilme *prox;
} CaixaFilme;

typedef CaixaFilme *ponteiro_filme;

/* Lista com cabeça:
   prim aponta para a cabeça (caixa sem filme) e ult para a última caixa */
typedef struct {
  ponteiro_filme prim, ult;
  int qtd;
} ListaFilmes;

// Devolve a caixa do filme com esse código, ou NULL se não existir
ponteiro_filme buscar_filme(ListaFilmes l, int codigo);

// Lê os dados, valida e insere o filme na lista
void cadastrar_filme(ListaFilmes *l);

// Remove o filme com esse código (ele precisa existir)
void remover_filme(ListaFilmes *l, int codigo);

// Mostra todos os filmes
void exibir_filmes(ListaFilmes l);

/* Cria a lista vazia (só com a cabeça)
   e insere nela os filmes gravados em dados/filmes.bin */
void carregar_filmes(ListaFilmes *l);

// Grava a lista em dados/filmes.bin
void salvar_filmes(ListaFilmes l);

// Libera a memória de todas as caixas, inclusive a cabeça
void liberar_filmes(ListaFilmes *l);

#endif
