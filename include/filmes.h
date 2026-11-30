#ifndef FILMES_H
#define FILMES_H

typedef struct {
    int codigo;
    char titulo[51];
    int duracao; // Em minutos
} Filme;

// Nó da lista simplesmente encadeada
typedef struct NoFilme {
    Filme dado;
    struct NoFilme *prox;
} NoFilme;

// Devolve o nó do filme com esse código, ou NULL se não existir
NoFilme *buscarFilme(NoFilme *lista, int codigo);

// Lê os dados, valida e insere no fim da lista; devolve o início da lista
NoFilme *cadastrarFilme(NoFilme *lista);

// Remove o filme com esse código (ele precisa existir); devolve o início da lista
NoFilme *removerFilme(NoFilme *lista, int codigo);

// Mostra todos os filmes
void listarFilmes(NoFilme *lista);

// Monta a lista a partir de dados/filmes.bin
NoFilme *carregarFilmes();

// Grava a lista em dados/filmes.bin
void salvarFilmes(NoFilme *lista);

// Libera a memória de todos os nós
void liberarFilmes(NoFilme *lista);

#endif
