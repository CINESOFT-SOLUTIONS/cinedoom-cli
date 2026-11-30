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

// Vende um ingresso e ocupa o assento na sessão; devolve o início da lista
NoIngresso *venderIngresso(NoIngresso *lista, NoSessao *sessoes, NoFilme *filmes);

// Cancela um ingresso e libera o assento; devolve o início da lista
NoIngresso *cancelarIngresso(NoIngresso *lista, NoSessao *sessoes);

// Monta a lista a partir de dados/ingressos.bin e marca os assentos nas sessões
NoIngresso *carregarIngressos(NoSessao *sessoes);

// Grava a lista em dados/ingressos.bin
void salvarIngressos(NoIngresso *lista);

// Libera a memória de todos os nós
void liberarIngressos(NoIngresso *lista);

#endif
