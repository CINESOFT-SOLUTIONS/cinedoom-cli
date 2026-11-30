#include "ingressos.h" // Já inclui sessoes.h e filmes.h
#include "utils.h"
#include <stdio.h>

void exibirMenu() {
  printf("\n============= CINEDOOM =============\n");
  printf("[1] Cadastrar filme\n");
  printf("[2] Listar filmes\n");
  printf("[3] Excluir filme\n");
  printf("[4] Cadastrar sessao\n");
  printf("[5] Listar sessoes\n");
  printf("[6] Excluir sessao\n");
  printf("[7] Vender ingresso\n");
  printf("[8] Cancelar ingresso\n");
  printf("[0] Sair\nOpcao: ");
}

// Fica no main porque usa os filmes e as sessões
NoFilme *excluirFilme(NoFilme *filmes, NoSessao *sessoes) {
  printf("\n========== Excluir Filme ===========\n");
  if (filmes == NULL) {
    printf("Nenhum filme cadastrado.\n");
    return filmes;
  }
  listarFilmes(filmes);
  printf("\nCodigo do filme: ");
  int codigo = lerInt();
  if (buscarFilme(filmes, codigo) == NULL) {
    printf("Filme nao encontrado.\n");
    return filmes;
  }
  if (filmeTemSessao(sessoes, codigo)) {
    printf("Nao pode excluir: o filme tem sessao cadastrada.\n");
    return filmes;
  }
  printf("Filme excluido!\n");
  return removerFilme(filmes, codigo);
}

int main() {
  // Os ingressos vêm por último porque marcam os assentos das sessões
  NoFilme *filmes = carregarFilmes();
  NoSessao *sessoes = carregarSessoes();
  NoIngresso *ingressos = carregarIngressos(sessoes);
  int opcao;

  do {
    exibirMenu();
    opcao = lerInt();
    switch (opcao) {
    case 1:
      filmes = cadastrarFilme(filmes);
      salvarFilmes(filmes);
      break;
    case 2:
      listarFilmes(filmes);
      break;
    case 3:
      filmes = excluirFilme(filmes, sessoes);
      salvarFilmes(filmes);
      break;
    case 4:
      sessoes = cadastrarSessao(sessoes, filmes);
      salvarSessoes(sessoes);
      break;
    case 5:
      listarSessoes(sessoes, filmes);
      break;
    case 6:
      sessoes = excluirSessao(sessoes, filmes);
      salvarSessoes(sessoes);
      break;
    case 7:
      ingressos = venderIngresso(ingressos, sessoes, filmes);
      salvarIngressos(ingressos);
      break;
    case 8:
      ingressos = cancelarIngresso(ingressos, sessoes);
      salvarIngressos(ingressos);
      break;
    case 0:
      printf("\n============ ATE LOGO! =============\n\n");
      break;
    default:
      printf("Opcao invalida.\n");
    }
    if (opcao != 0) {
      pausar();
    }
  } while (opcao != 0);

  liberarFilmes(filmes);
  liberarSessoes(sessoes);
  liberarIngressos(ingressos);
  return 0;
}
