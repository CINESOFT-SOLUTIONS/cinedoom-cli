#ifndef SESSOES_H
#define SESSOES_H

#include "filmes.h"

#define FILEIRAS 8
#define COLUNAS 10

typedef struct {
    int codigo, codFilme;
    int dia, mes, ano, hora, minuto;
} Sessao;

// A matriz fica no nó, por isso ela não vai para o arquivo
typedef struct NoSessao {
    Sessao dado;
    int assentos[FILEIRAS][COLUNAS]; // 0 = livre, 1 = ocupado
    struct NoSessao *prox;
} NoSessao;

NoSessao *buscarSessao(NoSessao *lista, int codigo);
NoSessao *cadastrarSessao(NoSessao *lista, NoFilme *filmes);
NoSessao *excluirSessao(NoSessao *lista, NoFilme *filmes);
void listarSessoes(NoSessao *lista, NoFilme *filmes);
int filmeTemSessao(NoSessao *lista, int codFilme);
NoSessao *carregarSessoes();
void salvarSessoes(NoSessao *lista);
void liberarSessoes(NoSessao *lista);

#endif
