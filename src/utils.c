#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "utils.h"

// Limpa o lixo deixado no buffer de entrada pelo scanf
void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Leitura de strings
void ler_string(char* str, int max_len) {
    if (fgets(str, max_len, stdin) == NULL) {
        str[0] = '\0';
        return;
    }

    // Remove o '\n' que o fgets captura
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
    else {
        limpar_buffer();
    }

    // Remove espacos em branco extras no final
    len = strlen(str);
    while (len > 0 && str[len - 1] == ' ') {
        str[--len] = '\0';
    }
}

// Interaco simples de confirmacao
char perguntar_se_salva() {
    char resposta[10];
    printf("\nDeseja salvar as alteracoes antes de sair? (s/n): ");

    ler_string(resposta, sizeof(resposta));

    if (resposta[0] == 's' || resposta[0] == 'S') {
        return 's';
    }
    return 'n';
}

// funcao auxiliar para converter string para minusculas
void to_lowercase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Busca Insensivel. Retorna 1 se encontrou, 0 se nao encontrou
int contem_substring_insensivel(const char* string, const char* substring) {
    if (string == NULL || substring == NULL) return 0;

    // cria copia para nao alterar original
    char str_temp[256];
    char sub_temp[256];

    // copia e deixa terminacao nula
    strncpy(str_temp, string, 255); str_temp[255] = '\0';
    strncpy(sub_temp, substring, 255); sub_temp[255] = '\0';

    // Converte ambas para minusculas
    to_lowercase(str_temp);
    to_lowercase(sub_temp);

    // Usa strstr para buscar a substring
    if (strstr(str_temp, sub_temp) != NULL) {
        return 1; // Encontrou
    }
    return 0; // Nao encontrou
}