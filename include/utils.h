#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>

#define BUSCA_TITULO 1
#define BUSCA_AUTOR 2
#define BUSCA_CATEGORIA 3

void limpar_buffer();

void ler_string(char* str, int max_len);

char perguntar_se_salva();

int contem_substring_insensivel(const char* string, const char* substring);

void torna_minuscula(char* str);

#endif // UTILS_H