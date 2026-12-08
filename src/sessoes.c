#include "../include/sessoes.h"
#include "../include/utils.h"
#include <stdio.h>
#include <stdlib.h>

// Cria a cabeça: uma caixa sem sessão que fica sempre no início da lista
void inicializa_sessoes(ListaSessoes *l) {
  l->prim = (ponteiro_sessao)malloc(sizeof(CaixaSessao));
  l->ult = l->prim;
  l->prim->prox = NULL;
  l->qtd = 0;

  // A cabeça tem código 0, assim o primeiro cadastrado recebe o código 1
  l->prim->elem.codigo = 0;
}

// Insere no fim da lista (como os códigos só crescem, ela continua em ordem de código)
void inserir_sessao(ListaSessoes *l, Sessao x) {
  ponteiro_sessao q;

  // Cria a caixa nova; o prox é NULL porque ela será a última
  q = (ponteiro_sessao)malloc(sizeof(CaixaSessao));
  q->elem = x;
  q->prox = NULL;

  // A última caixa passa a apontar para a nova, e a nova vira a última
  l->ult->prox = q;
  l->ult = q;
  l->qtd++;
}

// Procura a sessão pelo código e devolve a caixa dela (ou NULL se não achar)
ponteiro_sessao buscar_sessao(ListaSessoes l, int codigo) {
  // A primeira sessão fica na caixa depois da cabeça
  ponteiro_sessao p = l.prim->prox;

  while (p != NULL && p->elem.codigo != codigo) {
    p = p->prox;
  }
  return p;
}

// Devolve 1 se existe alguma sessão desse filme (impede excluir o filme) e 0 se não existe
int filme_tem_sessao(ListaSessoes l, int cod_filme) {
  ponteiro_sessao p;

  for (p = l.prim->prox; p != NULL; p = p->prox) {
    if (p->elem.cod_filme == cod_filme) {
      return 1;
    }
  }
  return 0;
}

// Verifica se a sessão nova bate com outra do mesmo dia
int tem_conflito(ListaSessoes l, ListaFilmes filmes, Sessao x, int duracao) {
  ponteiro_sessao p;
  ponteiro_filme filme;
  int inicio, fim, inicio_outra, fim_outra;

  // Converte o horário em minutos desde a meia-noite, para poder comparar
  inicio = x.hora * 60 + x.minuto;
  fim = inicio + duracao;

  for (p = l.prim->prox; p != NULL; p = p->prox) {
    filme = buscar_filme(filmes, p->elem.cod_filme);

    // Só compara com as sessões do mesmo dia
    if (p->elem.dia == x.dia && p->elem.mes == x.mes && p->elem.ano == x.ano) {
      inicio_outra = p->elem.hora * 60 + p->elem.minuto;
      fim_outra = inicio_outra + filme->elem.duracao;

      // Dois intervalos se sobrepõem quando cada um começa antes de o outro terminar
      if (inicio < fim_outra && inicio_outra < fim) {
        return 1;
      }
    }
  }
  return 0;
}

// Devolve quantos dias o mês tem (fevereiro depende do ano bissexto)
int dias_do_mes(int mes, int ano) {
  int dias[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

  // Ano bissexto: divisível por 4, menos os de século, que precisam ser divisíveis por 400
  if (ano % 4 == 0 && (ano % 100 != 0 || ano % 400 == 0)) {
    dias[1] = 29;
  }

  // O vetor começa na posição 0, então janeiro (mês 1) é dias[0]
  return dias[mes - 1];
}

// Pede os dados, valida e insere na lista. Se algo for inválido, a lista não muda
void cadastrar_sessao(ListaSessoes *l, ListaFilmes filmes) {
  Sessao x = {0}; // O {0} zera tudo, inclusive a matriz: todos os assentos começam livres
  ponteiro_filme filme;

  printf("\n========= Cadastrar Sessao =========\n");
  if (filmes.prim == filmes.ult) {
    printf("Nenhum filme cadastrado. Cadastre um filme antes.\n");
    return;
  }
  exibir_filmes(filmes);
  printf("\nCodigo do filme: ");
  x.cod_filme = ler_int();
  filme = buscar_filme(filmes, x.cod_filme);
  if (filme == NULL) {
    printf("Filme nao encontrado.\n");
    return;
  }

  // O dia vem por último porque o limite dele depende do mês e do ano
  printf("Ano (de 2026 em diante): ");
  x.ano = ler_intervalo(2026, 2100);
  printf("Mes (1 a 12): ");
  x.mes = ler_intervalo(1, 12);
  printf("Dia (1 a %d): ", dias_do_mes(x.mes, x.ano));
  x.dia = ler_intervalo(1, dias_do_mes(x.mes, x.ano));

  printf("Hora de inicio (0 a 23): ");
  x.hora = ler_intervalo(0, 23);
  printf("Minuto (0 a 59): ");
  x.minuto = ler_intervalo(0, 59);

  // Início + duração não pode passar de 24h (1440 minutos)
  if (x.hora * 60 + x.minuto + filme->elem.duracao > 24 * 60) {
    printf("Horario invalido: a sessao deve terminar ate meia-noite.\n");
    return;
  }
  if (tem_conflito(*l, filmes, x, filme->elem.duracao)) {
    printf("Ja existe uma sessao nesse horario.\n");
    return;
  }

  /* A lista fica em ordem de código, então o novo é o código do último + 1
     (com a lista vazia, o último é a cabeça) */
  x.codigo = l->ult->elem.codigo + 1;

  inserir_sessao(l, x);
  printf("Sessao cadastrada com codigo %d!\n", x.codigo);
}

// Mostra todas as sessões, cada uma com o título do filme
void exibir_sessoes(ListaSessoes l, ListaFilmes filmes) {
  ponteiro_sessao p;
  ponteiro_filme filme;

  printf("\n============= Sessoes ==============\n");
  if (l.prim == l.ult) {
    printf("Nenhuma sessao cadastrada.\n");
    return;
  }

  // Percorre a lista a partir da caixa depois da cabeça até chegar em NULL
  for (p = l.prim->prox; p != NULL; p = p->prox) {
    filme = buscar_filme(filmes, p->elem.cod_filme);

    // O filme sempre existe, porque um filme com sessão não pode ser excluído
    printf("[%d] %02d/%02d/%d %02d:%02d - %s\n", p->elem.codigo, p->elem.dia,
           p->elem.mes, p->elem.ano, p->elem.hora, p->elem.minuto,
           filme->elem.titulo);
  }
}

// Se algum assento está ocupado, a sessão tem ingresso vendido
int tem_ingresso(Sessao x) {
  int i, j;

  // Percorre a matriz inteira: i percorre as fileiras e j percorre as colunas
  for (i = 0; i < FILEIRAS; i++) {
    for (j = 0; j < COLUNAS; j++) {
      if (x.assentos[i][j] == 1) {
        return 1;
      }
    }
  }
  return 0;
}

// Mostra as sessões, pede o código e remove a escolhida (se não tiver ingresso vendido)
void excluir_sessao(ListaSessoes *l, ListaFilmes filmes) {
  ponteiro_sessao p, q;
  int codigo;

  printf("\n========== Excluir Sessao ==========\n");
  if (l->prim == l->ult) {
    printf("Nenhuma sessao cadastrada.\n");
    return;
  }
  exibir_sessoes(*l, filmes);
  printf("\nCodigo da sessao: ");
  codigo = ler_int();

  // p para na caixa anterior à da sessão procurada
  p = l->prim;
  while (p != l->ult && codigo > p->prox->elem.codigo) {
    p = p->prox;
  }

  // Se p chegou na última caixa ou a seguinte tem outro código, a sessão não existe
  if (p == l->ult || codigo != p->prox->elem.codigo) {
    printf("Sessao nao encontrada.\n");
    return;
  }
  q = p->prox;
  if (tem_ingresso(q->elem)) {
    printf("Nao pode excluir: a sessao tem ingresso vendido.\n");
    return;
  }

  // p passa a apontar para a caixa seguinte a q, e se q era a última, p vira a última
  p->prox = q->prox;
  if (q == l->ult) {
    l->ult = p;
  }
  l->qtd--;
  free(q);
  printf("Sessao excluida!\n");
}

/* Lê o arquivo e insere cada sessão na lista
   (se o arquivo não existe, a lista continua vazia) */
void carregar_sessoes(ListaSessoes *l) {
  Sessao x;

  // "rb" abre o arquivo para leitura em binário
  FILE *arq = fopen("dados/sessoes.bin", "rb");

  // Cria a lista vazia (só com a cabeça), mesmo que o arquivo não exista
  inicializa_sessoes(l);

  // Se arq é NULL, o arquivo ainda não existe (primeira vez que o programa roda)
  if (arq != NULL) {
    /* O fread devolve 1 enquanto conseguir ler um registro inteiro
       (já com a matriz de assentos) */
    while (fread(&x, sizeof(Sessao), 1, arq) == 1) {
      inserir_sessao(l, x);
    }
    fclose(arq);
  }
}

// Regrava o arquivo com todas as sessões da lista
void salvar_sessoes(ListaSessoes l) {
  ponteiro_sessao p;

  // "wb" abre para escrita em binário e apaga o conteúdo antigo
  FILE *arq = fopen("dados/sessoes.bin", "wb");

  // Não conseguiu abrir o arquivo (por exemplo, a pasta dados não existe)
  if (arq == NULL) {
    printf("Erro ao salvar sessoes.\n");
    return;
  }

  /* Grava cada sessão no arquivo
     (o fwrite grava a struct inteira, com a matriz, de uma vez) */
  for (p = l.prim->prox; p != NULL; p = p->prox) {
    fwrite(&(p->elem), sizeof(Sessao), 1, arq);
  }
  fclose(arq);
}

// Libera a memória de todas as caixas, começando pela cabeça (usada antes de encerrar)
void liberar_sessoes(ListaSessoes *l) {
  ponteiro_sessao aux;

  while (l->prim != NULL) {
    // Guarda a caixa, avança para a próxima e só então libera
    aux = l->prim;
    l->prim = l->prim->prox;
    free(aux);
  }
}
