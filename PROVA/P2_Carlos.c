// PROVA 02 – Controle de locações residenciais

// Matricula: 202602992 Aluno: Gabriel Henrique Lourenço Dias
// Matricula: 202602990 Aluno: Carlos Eduardo Freire da Silva

/*

ORIENTAÇÕES

>>> Funcionalidade 1 – Lista linear dinâmica (2,5 pontos)
Implemente uma lista simplesmente encadeada contendo os imóveis disponíveis para
locação. Desenvolva uma função que insira um imóvel na lista, mantendo a
ordenação crescente pelo valor mensal do aluguel.


>>> Funcionalidade 2 – Lista linear estática (2,5 pontos)
Utilizando uma lista estática de clientes, desenvolva uma função que pesquise e
apresente todos os clientes cuja renda mensal seja igual ou superior a três
vezes o valor de aluguel informado. A função deverá retornar a quantidade de
clientes encontrados.


>>> Funcionalidade 3 – Pilha dinâmica (2,5 pontos)
A imobiliária mantém uma pilha de contratos de locação cancelados.
Desenvolva uma função que insira um contrato cancelado no topo da pilha,
armazenando o código do contrato, código do imóvel, código do cliente, data e
motivo do cancelamento.


>>> Funcionalidade 4 – Fila estática circular (2,5 pontos)
Implemente uma fila circular com capacidade para 50 solicitações de locação.
Desenvolva uma função que insira uma nova solicitação no final da fila, contendo
o código do cliente, código do imóvel, data e valor proposto para locação. A
função deverá tratar a situação de fila cheia.

*/

// FUNCIONALIDADE 1
// Complexidade: O(n)

#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int codigoImovel;
  int codigoProprietario;
  char endereco[150];
  char bairro[60];
  char cidade[60];
  char estado[3];
  float areaConstruida;
  float areaTotal;
  int quantidadeQuartos;
  int quantidadeSuites;
  int quantidadeBanheiros;
  int quantidadeVagasGaragem;
  double valorVenda;
  double valorMensalLocacao;
  int finalidade; // 1 = venda, 2 = locação, 3 = ambas
  int situacao;   // 1 = disponível, 2 = vendido, 3 = alugado
} Imovel;

typedef struct Elem {
  Imovel chave;
  struct Elem *prox;
} Caixa;

typedef Caixa *ponteiro;

typedef struct {
  ponteiro prim, ult;
  int qtd;
} Lista;

void inicializa_lista(Lista *l) {
  l->prim = (ponteiro)malloc(sizeof(Caixa));
  l->ult = l->prim;
  l->prim->prox = NULL;
  l->qtd = 0;
}

void inserir_elemento(Lista *l, Imovel X) {
  ponteiro p, q;

  q = (ponteiro)malloc(sizeof(Caixa));

  if (q == NULL)
    return; // Falha na alocação de memória.

  q->chave = X;

  p = l->prim;

  while ((p != l->ult) &&
         (X.valorMensalLocacao > p->prox->chave.valorMensalLocacao)) {
    p = p->prox;
  }

  q->prox = p->prox;
  p->prox = q;
  l->qtd++;

  if (p == l->ult)
    l->ult = q;
}

// FUNCIONALIDADE 2
// Complexidade: O(n)

#include <stdio.h>
#define MAX 100

typedef struct {
  int codigo;
  char nomeRazaoSocial[100];
  char cpf_cnpj[19];
  int tipoPessoa; // 1 = Física, 2 = Jurídica (ou 0 e 1)
  char endereco[150];
  char telefone[20];
  char email[100];
  double rendaMensal;
} Cliente;

typedef struct {
  Cliente item[MAX];
  int prim, ult, tam;
} listaEst;

int pesquisarClientes(listaEst L, double valorAluguel) {
  int i, quantidade = 0;

  for (i = L.prim; i < L.ult; i++) {
    if (L.item[i].rendaMensal >= (3 * valorAluguel)) {
      printf("\nCliente encontrado!\n");
      printf("Codigo: %d\n", L.item[i].codigo);
      printf("Nome: %s\n", L.item[i].nomeRazaoSocial);
      printf("Renda mensal: %.2lf\n", L.item[i].rendaMensal);

      quantidade++;
    }
  }

  return quantidade;
}

// FUNCIONALIDADE 3
// Complexidade: O(n)

// FUNCIONALIDADE 4
// Complexidade: O(1)