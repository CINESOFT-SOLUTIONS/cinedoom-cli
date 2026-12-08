#ifndef UTILS_H
#define UTILS_H

// Espera o Enter e limpa a tela
void pausar();

// Lê uma linha de texto (com espaços) e tira o \n do final
void ler_string(char *texto, int tamanho);

// Lê um número inteiro, repetindo até o usuário digitar um válido
int ler_int();

// Devolve 1 se o texto for vazio ou só tiver espaços
int texto_vazio(char *texto);

// Lê um inteiro, repetindo até ele estar dentro do intervalo
int ler_intervalo(int min, int max);

// Lê uma letra de A até ultima (aceita minúscula) e devolve ela em maiúscula
char ler_letra(char ultima);

#endif
