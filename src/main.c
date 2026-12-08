#include "../include/ingressos.h" // Já inclui sessoes.h e filmes.h
#include "../include/utils.h"
#include <stdio.h>

// Mostra as opções do menu principal
void exibir_menu() {
  printf("\n============= CINEDOOM =============\n");
  printf("[1] Cadastrar filme\n");
  printf("[2] Exibir filmes\n");
  printf("[3] Excluir filme\n");
  printf("[4] Cadastrar sessao\n");
  printf("[5] Exibir sessoes\n");
  printf("[6] Excluir sessao\n");
  printf("[7] Vender ingresso\n");
  printf("[8] Cancelar ingresso\n");
  printf("[0] Sair\nOpcao: ");
}

// Fica no main porque usa os filmes e as sessões
void excluir_filme(ListaFilmes *filmes, ListaSessoes sessoes) {
  int codigo;

  printf("\n========== Excluir Filme ===========\n");
  if (filmes->prim == filmes->ult) {
    printf("Nenhum filme cadastrado.\n");
    return;
  }
  exibir_filmes(*filmes);
  printf("\nCodigo do filme: ");
  codigo = ler_int();
  if (buscar_filme(*filmes, codigo) == NULL) {
    printf("Filme nao encontrado.\n");
    return;
  }

  // Um filme que ainda tem sessão não pode ser excluído
  if (filme_tem_sessao(sessoes, codigo)) {
    printf("Nao pode excluir: o filme tem sessao cadastrada.\n");
    return;
  }
  remover_filme(filmes, codigo);
  printf("Filme excluido!\n");
}

/* Carrega as listas dos arquivos, repete o menu até o usuário escolher 0
   e grava tudo ao sair */
int main() {
  ListaFilmes filmes;
  ListaSessoes sessoes;
  ListaIngressos ingressos;
  int opcao;

  /* Cria as três listas vazias (só com a cabeça)
     e coloca nelas o que estava gravado nos arquivos */
  carregar_filmes(&filmes);
  carregar_sessoes(&sessoes);
  carregar_ingressos(&ingressos);

  // Cada volta mostra o menu, lê a opção e executa a funcionalidade escolhida
  do {
    exibir_menu();
    opcao = ler_int();
    switch (opcao) {
    case 1:

      // Quem muda a lista recebe o endereço dela (&); quem só lê recebe a lista
      cadastrar_filme(&filmes);
      break;
    case 2:
      exibir_filmes(filmes);
      break;
    case 3:
      excluir_filme(&filmes, sessoes);
      break;
    case 4:
      cadastrar_sessao(&sessoes, filmes);
      break;
    case 5:
      exibir_sessoes(sessoes, filmes);
      break;
    case 6:
      excluir_sessao(&sessoes, filmes);
      break;
    case 7:
      vender_ingresso(&ingressos, sessoes, filmes);
      break;
    case 8:
      cancelar_ingresso(&ingressos, sessoes);
      break;
    case 0:

      // Os dados só vão para os arquivos na saída do programa
      salvar_filmes(filmes);
      salvar_sessoes(sessoes);
      salvar_ingressos(ingressos);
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
  liberar_filmes(&filmes);
  liberar_sessoes(&sessoes);
  liberar_ingressos(&ingressos);
  return 0;
}
