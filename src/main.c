#include "ingressos.h" // Já inclui sessoes.h e filmes.h
#include "utils.h"
#include <stdio.h>

// Mostra as opções do menu principal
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

  // Um filme que ainda tem sessão não pode ser excluído
  if (filmeTemSessao(sessoes, codigo)) {
    printf("Nao pode excluir: o filme tem sessao cadastrada.\n");
    return filmes;
  }
  printf("Filme excluido!\n");
  return removerFilme(filmes, codigo);
}

// Carrega os dados, repete o menu até o usuário escolher 0 e libera a memória
int main() {
  // Os ingressos vêm por último porque marcam os assentos das sessões
  NoFilme *filmes = carregarFilmes();
  NoSessao *sessoes = carregarSessoes();
  NoIngresso *ingressos = carregarIngressos(sessoes);
  int opcao;

  // Cada volta mostra o menu, lê a opção e executa a funcionalidade escolhida
  do {
    exibirMenu();
    opcao = lerInt();
    switch (opcao) {
    case 1:

      // As funções devolvem o início da lista (que pode mudar), e depois de cada mudança os dados são salvos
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

    // Espera o Enter e limpa a tela antes de mostrar o menu de novo
    if (opcao != 0) {
      pausar();
    }
  } while (opcao != 0);

  // Libera a memória das três listas antes de encerrar
  liberarFilmes(filmes);
  liberarSessoes(sessoes);
  liberarIngressos(ingressos);
  return 0;
}
