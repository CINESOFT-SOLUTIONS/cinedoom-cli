#ifndef UTILS_H
#define UTILS_H

// Espera o Enter e limpa a tela
void pausar();

// Lê uma linha de texto (com espaços) e tira o \n do final
void lerString(char *texto, int tamanho);

// Lê um número inteiro, repetindo até o usuário digitar um válido
int lerInt();

// Devolve 1 se o texto for vazio ou só tiver espaços
int textoVazio(char *texto);

// Lê um inteiro, repetindo até ele estar dentro do intervalo
int lerIntervalo(int min, int max);

#endif
