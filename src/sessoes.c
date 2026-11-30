#include "sessoes.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>

// Insere no fim da lista com todos os assentos livres
NoSessao *inserirSessao(NoSessao *lista, Sessao s) {
  NoSessao *novo = malloc(sizeof(NoSessao));
  novo->dado = s;
  novo->prox = NULL;
  // Começa com todos os assentos livres
  for (int i = 0; i < FILEIRAS; i++) {
    for (int j = 0; j < COLUNAS; j++) {
      novo->assentos[i][j] = 0;
    }
  }
  if (lista == NULL) {
    return novo;
  }
  NoSessao *atual = lista;
  while (atual->prox != NULL) {
    atual = atual->prox;
  }
  atual->prox = novo;
  return lista;
}

NoSessao *buscarSessao(NoSessao *lista, int codigo) {
  for (NoSessao *atual = lista; atual != NULL; atual = atual->prox) {
    if (atual->dado.codigo == codigo) {
      return atual;
    }
  }
  return NULL;
}

int filmeTemSessao(NoSessao *lista, int codFilme) {
  for (NoSessao *atual = lista; atual != NULL; atual = atual->prox) {
    if (atual->dado.codFilme == codFilme) {
      return 1;
    }
  }
  return 0;
}

// Verifica se a sessão nova bate com outra do mesmo dia
int temConflito(NoSessao *lista, NoFilme *filmes, Sessao s, int duracao) {
  int inicio = s.hora * 60 + s.minuto;
  int fim = inicio + duracao;

  for (NoSessao *atual = lista; atual != NULL; atual = atual->prox) {
    Sessao outra = atual->dado;
    NoFilme *filme = buscarFilme(filmes, outra.codFilme);
    if (filme != NULL && outra.dia == s.dia && outra.mes == s.mes &&
        outra.ano == s.ano) {
      int inicioOutra = outra.hora * 60 + outra.minuto;
      int fimOutra = inicioOutra + filme->dado.duracao;
      if (inicio < fimOutra && inicioOutra < fim) {
        return 1;
      }
    }
  }
  return 0;
}

// Devolve quantos dias o mês tem (fevereiro depende do ano bissexto)
int diasDoMes(int mes, int ano) {
  int dias[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  if (ano % 4 == 0 && (ano % 100 != 0 || ano % 400 == 0)) {
    dias[1] = 29;
  }
  return dias[mes - 1];
}

NoSessao *cadastrarSessao(NoSessao *lista, NoFilme *filmes) {
  Sessao s = {0};

  printf("\n========= Cadastrar Sessao =========\n");
  if (filmes == NULL) {
    printf("Nenhum filme cadastrado. Cadastre um filme antes.\n");
    return lista;
  }
  listarFilmes(filmes);
  printf("\nCodigo do filme: ");
  s.codFilme = lerInt();
  NoFilme *filme = buscarFilme(filmes, s.codFilme);
  if (filme == NULL) {
    printf("Filme nao encontrado.\n");
    return lista;
  }

  // O dia vem por último porque o limite dele depende do mês e do ano
  printf("Ano (de 2026 em diante): ");
  s.ano = lerIntervalo(2026, 2100);
  printf("Mes (1 a 12): ");
  s.mes = lerIntervalo(1, 12);
  int ultimoDia = diasDoMes(s.mes, s.ano);
  printf("Dia (1 a %d): ", ultimoDia);
  s.dia = lerIntervalo(1, ultimoDia);

  printf("Hora de inicio (0 a 23): ");
  s.hora = lerIntervalo(0, 23);
  printf("Minuto (0 a 59): ");
  s.minuto = lerIntervalo(0, 59);
  if (s.hora * 60 + s.minuto + filme->dado.duracao > 24 * 60) {
    printf("Horario invalido: a sessao deve terminar ate meia-noite.\n");
    return lista;
  }
  if (temConflito(lista, filmes, s, filme->dado.duracao)) {
    printf("Ja existe uma sessao nesse horario.\n");
    return lista;
  }

  // A lista fica em ordem de código, então o novo é o último + 1
  s.codigo = 1;
  for (NoSessao *atual = lista; atual != NULL; atual = atual->prox) {
    s.codigo = atual->dado.codigo + 1;
  }

  printf("Sessao cadastrada com codigo %d!\n", s.codigo);
  return inserirSessao(lista, s);
}

void listarSessoes(NoSessao *lista, NoFilme *filmes) {
  printf("\n============= Sessoes ==============\n");
  if (lista == NULL) {
    printf("Nenhuma sessao cadastrada.\n");
    return;
  }
  for (NoSessao *atual = lista; atual != NULL; atual = atual->prox) {
    Sessao s = atual->dado;
    NoFilme *filme = buscarFilme(filmes, s.codFilme);
    printf("[%d] %02d/%02d/%d %02d:%02d - ", s.codigo, s.dia, s.mes, s.ano,
           s.hora, s.minuto);
    if (filme != NULL) {
      printf("%s", filme->dado.titulo);
    }
    printf("\n");
  }
}

// Se algum assento está ocupado, a sessão tem ingresso vendido
int temIngresso(NoSessao *sessao) {
  for (int i = 0; i < FILEIRAS; i++) {
    for (int j = 0; j < COLUNAS; j++) {
      if (sessao->assentos[i][j] == 1) {
        return 1;
      }
    }
  }
  return 0;
}

NoSessao *excluirSessao(NoSessao *lista, NoFilme *filmes) {
  printf("\n========== Excluir Sessao ==========\n");
  if (lista == NULL) {
    printf("Nenhuma sessao cadastrada.\n");
    return lista;
  }
  listarSessoes(lista, filmes);
  printf("\nCodigo da sessao: ");
  int codigo = lerInt();

  NoSessao *anterior = NULL, *atual = lista;
  while (atual != NULL && atual->dado.codigo != codigo) {
    anterior = atual;
    atual = atual->prox;
  }
  if (atual == NULL) {
    printf("Sessao nao encontrada.\n");
    return lista;
  }
  if (temIngresso(atual)) {
    printf("Nao pode excluir: a sessao tem ingresso vendido.\n");
    return lista;
  }

  if (anterior == NULL) {
    lista = atual->prox;
  } else {
    anterior->prox = atual->prox;
  }
  free(atual);
  printf("Sessao excluida!\n");
  return lista;
}

NoSessao *carregarSessoes() {
  NoSessao *lista = NULL;
  Sessao s;
  FILE *arq = fopen("dados/sessoes.bin", "rb");
  if (arq == NULL) {
    return NULL;
  }
  while (fread(&s, sizeof(Sessao), 1, arq) == 1) {
    lista = inserirSessao(lista, s);
  }
  fclose(arq);
  return lista;
}

void salvarSessoes(NoSessao *lista) {
  FILE *arq = fopen("dados/sessoes.bin", "wb");
  if (arq == NULL) {
    printf("Erro ao salvar sessoes.\n");
    return;
  }
  for (NoSessao *atual = lista; atual != NULL; atual = atual->prox) {
    fwrite(&atual->dado, sizeof(Sessao), 1, arq);
  }
  fclose(arq);
}

void liberarSessoes(NoSessao *lista) {
  while (lista != NULL) {
    NoSessao *aux = lista;
    lista = lista->prox;
    free(aux);
  }
}
