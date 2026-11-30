#ifndef SESSOES_H
#define SESSOES_H

#include "filmes.h"

// Tamanho da sala (uma só): 8 fileiras com 10 assentos cada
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

// Devolve o nó da sessão com esse código, ou NULL se não existir
NoSessao *buscarSessao(NoSessao *lista, int codigo);

// Lê os dados, valida (data, horário e conflito) e insere; devolve o início da lista
NoSessao *cadastrarSessao(NoSessao *lista, NoFilme *filmes);

// Remove uma sessão que não tenha ingresso vendido; devolve o início da lista
NoSessao *excluirSessao(NoSessao *lista, NoFilme *filmes);

// Mostra todas as sessões com o título do filme
void listarSessoes(NoSessao *lista, NoFilme *filmes);

// Devolve 1 se existe sessão desse filme e 0 se não existe
int filmeTemSessao(NoSessao *lista, int codFilme);

// Monta a lista a partir de dados/sessoes.bin
NoSessao *carregarSessoes();

// Grava a lista em dados/sessoes.bin
void salvarSessoes(NoSessao *lista);

// Libera a memória de todos os nós
void liberarSessoes(NoSessao *lista);

#endif
