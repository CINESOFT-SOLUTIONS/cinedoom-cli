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

NoFilme *buscarFilme(NoFilme *lista, int codigo);
NoFilme *cadastrarFilme(NoFilme *lista);
NoFilme *removerFilme(NoFilme *lista, int codigo);
void listarFilmes(NoFilme *lista);
NoFilme *carregarFilmes();
void salvarFilmes(NoFilme *lista);
void liberarFilmes(NoFilme *lista);

#endif
