#include "../include/utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Descarta o que sobrou na linha digitada, até o Enter (ou o fim da entrada)
void limpar_buffer() {
  int c;
  while ((c = getchar()) != '\n' && c != EOF);
}

// Espera o usuário apertar Enter e depois limpa a tela
void pausar() {
  printf("\nPressione Enter para continuar...");
  limpar_buffer();
  system("clear || cls"); // Limpa a tela (clear no Mac/Linux, cls no Windows)
}

// Lê uma linha de texto e tira o \n do final
void ler_string(char *texto, int tamanho) {
  int n;

  // O fgets lê a linha inteira, com espaços, e guarda no máximo tamanho - 1 caracteres
  if (fgets(texto, tamanho, stdin) == NULL) {
    texto[0] = '\0';
    return;
  }
  n = strlen(texto);

  // Se o último caractere é o \n, a linha coube inteira: troca ele por \0
  if (n > 0 && texto[n - 1] == '\n') {
    texto[n - 1] = '\0';
  } else {
    limpar_buffer(); // Texto grande demais, descarta o resto
  }
}

// Repete até o usuário digitar um número sozinho na linha (120abc não vale)
int ler_int() {
  int valor;

  // O scanf devolve 1 quando leu um número, e o getchar confere se logo depois vem o Enter
  while (scanf("%d", &valor) != 1 || getchar() != '\n') {
    limpar_buffer();
    printf("Digite um numero: ");
  }
  return valor;
}

// Repete até o usuário digitar um número entre min e max
int ler_intervalo(int min, int max) {
  int valor = ler_int();

  // Enquanto estiver fora do intervalo, avisa e lê de novo
  while (valor < min || valor > max) {
    printf("Valor invalido. Digite de %d a %d: ", min, max);
    valor = ler_int();
  }
  return valor;
}

// Devolve 1 se o texto for vazio ou só tiver espaços
int texto_vazio(char *texto) {
  int i;

  for (i = 0; texto[i] != '\0'; i++) {
    // Achou um caractere que não é espaço: o texto não está vazio
    if (texto[i] != ' ') {
      return 0;
    }
  }
  return 1;
}

// Repete até o usuário digitar uma única letra entre A e ultima (minúscula também vale)
char ler_letra(char ultima) {
  char texto[3];
  char letra;
  int valida = 0;

  while (!valida) {
    ler_string(texto, 3);
    letra = texto[0];

    // Se for minúscula, passa para maiúscula: 'c' - 'a' dá 2 (a posição no alfabeto) e 'A' + 2 dá 'C'
    if (letra >= 'a' && letra <= 'z') {
      letra = letra - 'a' + 'A';
    }

    // Vale se estiver entre A e ultima e se texto[1] for o fim do texto (uma letra só)
    valida = letra >= 'A' && letra <= ultima && texto[1] == '\0';
    if (!valida) {
      printf("Valor invalido. Digite uma letra de A a %c: ", ultima);
    }
  }
  return letra;
}
