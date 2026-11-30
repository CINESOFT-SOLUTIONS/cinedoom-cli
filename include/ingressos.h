#ifndef INGRESSOS_H
#define INGRESSOS_H

#include "sessoes.h"

typedef struct {
    int codigo, codSessao;
    int fileira, coluna;
    char cliente[51];
} Ingresso;

// Nó da lista simplesmente encadeada
typedef struct NoIngresso {
    Ingresso dado;
    struct NoIngresso *prox;
} NoIngresso;

NoIngresso *venderIngresso(NoIngresso *lista, NoSessao *sessoes, NoFilme *filmes);
NoIngresso *cancelarIngresso(NoIngresso *lista, NoSessao *sessoes);
NoIngresso *carregarIngressos(NoSessao *sessoes);
void salvarIngressos(NoIngresso *lista);
void liberarIngressos(NoIngresso *lista);

#endif
