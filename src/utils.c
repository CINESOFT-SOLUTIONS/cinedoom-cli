#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"

// Descarta o que sobrou na linha digitada, até o Enter (ou o fim da entrada)
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Espera o usuário apertar Enter e depois limpa a tela
void pausar() {
    printf("\nPressione Enter para continuar...");
    limparBuffer();
    system("clear || cls"); // Limpa a tela (clear no Mac/Linux, cls no Windows)
}

// Lê uma linha de texto e tira o \n do final
void lerString(char *texto, int tamanho) {
    // O fgets lê a linha inteira, com espaços, e guarda no máximo tamanho - 1 caracteres
    if (fgets(texto, tamanho, stdin) == NULL) {
        texto[0] = '\0';
        return;
    }
    int n = strlen(texto);

    // Se o último caractere é o \n, a linha coube inteira: troca ele por \0
    if (n > 0 && texto[n - 1] == '\n') {
        texto[n - 1] = '\0';
    } else {
        limparBuffer(); // Texto grande demais, descarta o resto
    }
}

// Repete até o usuário digitar um número sozinho na linha (120abc não vale)
int lerInt() {
    int valor;

    // O scanf devolve 1 quando leu um número, e o getchar confere se logo depois vem o Enter
    while (scanf("%d", &valor) != 1 || getchar() != '\n') {
        limparBuffer();
        printf("Digite um numero: ");
    }
    return valor;
}

// Repete até o usuário digitar um número entre min e max
int lerIntervalo(int min, int max) {
    int valor = lerInt();

    // Enquanto estiver fora do intervalo, avisa e lê de novo
    while (valor < min || valor > max) {
        printf("Valor invalido. Digite de %d a %d: ", min, max);
        valor = lerInt();
    }
    return valor;
}

// Devolve 1 se o texto for vazio ou só tiver espaços
int textoVazio(char *texto) {
    for (int i = 0; texto[i] != '\0'; i++) {
        // Achou um caractere que não é espaço: o texto não está vazio
        if (texto[i] != ' ') {
            return 0;
        }
    }
    return 1;
}
