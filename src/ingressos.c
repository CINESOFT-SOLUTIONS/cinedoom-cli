#include "../include/ingressos.h"
#include "../include/utils.h"
#include <stdio.h>
#include <stdlib.h>

// Cria a cabeça: uma caixa sem ingresso que fica sempre no início da lista
void inicializa_ingressos(ListaIngressos *l) {
  l->prim = (ponteiro_ingresso)malloc(sizeof(CaixaIngresso));
  l->ult = l->prim;
  l->prim->prox = NULL;
  l->qtd = 0;

  // A cabeça tem código 0, assim o primeiro cadastrado recebe o código 1
  l->prim->elem.codigo = 0;
}

// Insere no fim da lista (como os códigos só crescem, ela continua em ordem de código)
void inserir_ingresso(ListaIngressos *l, Ingresso x) {
  ponteiro_ingresso q;

  // Cria a caixa nova; o prox é NULL porque ela será a última
  q = (ponteiro_ingresso)malloc(sizeof(CaixaIngresso));
  q->elem = x;
  q->prox = NULL;

  // A última caixa passa a apontar para a nova, e a nova vira a última
  l->ult->prox = q;
  l->ult = q;
  l->qtd++;
}

// Desenha a matriz de assentos da sessão: O = livre e X = ocupado
void exibir_mapa(Sessao x) {
  int i, j;

  printf("\nMapa de assentos (O = livre, X = ocupado)\n\n   ");

  // Primeira linha: o número de cada coluna
  for (j = 0; j < COLUNAS; j++) {
    printf("%3d", j + 1);
  }
  printf("\n");

  // Uma linha por fileira: a letra dela ('A' + 0 = 'A', 'A' + 1 = 'B'...) e depois os assentos
  for (i = 0; i < FILEIRAS; i++) {
    printf("%3c", 'A' + i);
    for (j = 0; j < COLUNAS; j++) {
      if (x.assentos[i][j] == 1) {
        printf("  X");
      } else {
        printf("  O");
      }
    }
    printf("\n");
  }
}

/* Escolhe a sessão e o assento, pede o nome e registra o ingresso
   (a matriz da sessão também muda) */
void vender_ingresso(ListaIngressos *l, ListaSessoes sessoes, ListaFilmes filmes) {
  Ingresso x = {0};
  ponteiro_sessao sessao;

  printf("\n========= Vender Ingresso ==========\n");
  if (sessoes.prim == sessoes.ult) {
    printf("Nenhuma sessao cadastrada. Cadastre uma sessao antes.\n");
    return;
  }
  exibir_sessoes(sessoes, filmes);
  printf("\nCodigo da sessao: ");
  x.cod_sessao = ler_int();

  /* sessao aponta para a caixa dentro da lista,
     então mudar a matriz por ela muda a sessão de verdade */
  sessao = buscar_sessao(sessoes, x.cod_sessao);
  if (sessao == NULL) {
    printf("Sessao nao encontrada.\n");
    return;
  }

  exibir_mapa(sessao->elem);

  /* A fileira é uma letra e a coluna um número, mas a matriz conta a partir de 0:
     a letra vira índice com - 'A' ('C' - 'A' = 2) e a coluna com - 1 */
  printf("\nFileira (A a %c): ", 'A' + FILEIRAS - 1);
  x.fileira = ler_letra('A' + FILEIRAS - 1) - 'A';
  printf("Coluna (1 a %d): ", COLUNAS);
  x.coluna = ler_intervalo(1, COLUNAS) - 1;

  // Um assento ocupado não pode ser vendido de novo
  if (sessao->elem.assentos[x.fileira][x.coluna] == 1) {
    printf("Esse assento ja esta ocupado.\n");
    return;
  }

  printf("Nome do cliente (ate 50 letras): ");
  ler_string(x.cliente, 51);
  if (texto_vazio(x.cliente)) {
    printf("O nome nao pode ser vazio.\n");
    return;
  }

  /* A lista fica em ordem de código, então o novo é o código do último + 1
     (com a lista vazia, o último é a cabeça) */
  x.codigo = l->ult->elem.codigo + 1;

  // Marca o assento como ocupado na matriz da sessão
  sessao->elem.assentos[x.fileira][x.coluna] = 1;
  inserir_ingresso(l, x);
  printf("Ingresso vendido com codigo %d!\n", x.codigo);
}

// Mostra os ingressos, pede o código e remove o escolhido, liberando o assento dele
void cancelar_ingresso(ListaIngressos *l, ListaSessoes sessoes) {
  ponteiro_ingresso p, q;
  ponteiro_sessao sessao;
  int codigo;

  printf("\n======== Cancelar Ingresso =========\n");
  if (l->prim == l->ult) {
    printf("Nenhum ingresso vendido.\n");
    return;
  }

  // Mostra os ingressos para o usuário escolher
  for (p = l->prim->prox; p != NULL; p = p->prox) {
    printf("[%d] %s - sessao %d, assento %c%d\n", p->elem.codigo,
           p->elem.cliente, p->elem.cod_sessao, 'A' + p->elem.fileira,
           p->elem.coluna + 1);
  }

  printf("\nCodigo do ingresso: ");
  codigo = ler_int();

  // p para na caixa anterior à do ingresso procurado
  p = l->prim;
  while (p != l->ult && codigo > p->prox->elem.codigo) {
    p = p->prox;
  }

  // Se p chegou na última caixa ou a seguinte tem outro código, o ingresso não existe
  if (p == l->ult || codigo != p->prox->elem.codigo) {
    printf("Ingresso nao encontrado.\n");
    return;
  }
  q = p->prox;

  /* Libera o assento na sessão
     (ela sempre existe, porque uma sessão com ingresso não pode ser excluída) */
  sessao = buscar_sessao(sessoes, q->elem.cod_sessao);
  sessao->elem.assentos[q->elem.fileira][q->elem.coluna] = 0;

  // p passa a apontar para a caixa seguinte a q, e se q era a última, p vira a última
  p->prox = q->prox;
  if (q == l->ult) {
    l->ult = p;
  }
  l->qtd--;
  free(q);
  printf("Ingresso cancelado!\n");
}

/* Lê o arquivo e insere cada ingresso na lista
   (se o arquivo não existe, a lista continua vazia) */
void carregar_ingressos(ListaIngressos *l) {
  Ingresso x;

  // "rb" abre o arquivo para leitura em binário
  FILE *arq = fopen("dados/ingressos.bin", "rb");

  // Cria a lista vazia (só com a cabeça), mesmo que o arquivo não exista
  inicializa_ingressos(l);

  // Se arq é NULL, o arquivo ainda não existe (primeira vez que o programa roda)
  if (arq != NULL) {
    // O fread devolve 1 enquanto conseguir ler um registro inteiro do arquivo
    while (fread(&x, sizeof(Ingresso), 1, arq) == 1) {
      inserir_ingresso(l, x);
    }
    fclose(arq);
  }
}

// Regrava o arquivo com todos os ingressos da lista
void salvar_ingressos(ListaIngressos l) {
  ponteiro_ingresso p;

  // "wb" abre para escrita em binário e apaga o conteúdo antigo
  FILE *arq = fopen("dados/ingressos.bin", "wb");

  // Não conseguiu abrir o arquivo (por exemplo, a pasta dados não existe)
  if (arq == NULL) {
    printf("Erro ao salvar ingressos.\n");
    return;
  }

  // Grava cada ingresso no arquivo (o fwrite grava a struct inteira de uma vez)
  for (p = l.prim->prox; p != NULL; p = p->prox) {
    fwrite(&(p->elem), sizeof(Ingresso), 1, arq);
  }
  fclose(arq);
}

// Libera a memória de todas as caixas, começando pela cabeça (usada antes de encerrar)
void liberar_ingressos(ListaIngressos *l) {
  ponteiro_ingresso aux;

  while (l->prim != NULL) {
    // Guarda a caixa, avança para a próxima e só então libera
    aux = l->prim;
    l->prim = l->prim->prox;
    free(aux);
  }
}
