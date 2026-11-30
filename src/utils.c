#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pausar() {
    printf("\nPressione Enter para continuar...");
    limparBuffer();
    system("clear || cls"); // Limpa a tela (clear no Mac/Linux, cls no Windows)
}

// Lê uma linha de texto e tira o \n do final
void lerString(char *texto, int tamanho) {
    if (fgets(texto, tamanho, stdin) == NULL) {
        texto[0] = '\0';
        return;
    }
    int n = strlen(texto);
    if (n > 0 && texto[n - 1] == '\n') {
        texto[n - 1] = '\0';
    } else {
        limparBuffer(); // Texto grande demais, descarta o resto
    }
}

// Repete até o usuário digitar um número sozinho na linha (120abc não vale)
int lerInt() {
    int valor;
    while (scanf("%d", &valor) != 1 || getchar() != '\n') {
        limparBuffer();
        printf("Digite um numero: ");
    }
    return valor;
}

// Repete até o usuário digitar um número entre min e max
int lerIntervalo(int min, int max) {
    int valor = lerInt();
    while (valor < min || valor > max) {
        printf("Valor invalido. Digite de %d a %d: ", min, max);
        valor = lerInt();
    }
    return valor;
}

// Devolve 1 se o texto for vazio ou só tiver espaços
int textoVazio(char *texto) {
    for (int i = 0; texto[i] != '\0'; i++) {
        if (texto[i] != ' ') {
            return 0;
        }
    }
    return 1;
}
