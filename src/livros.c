#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "livros.h"
#include "vetor.h"
#include "utils.h"

// Exibe detales de um livro (Segurança contra NULL adicionada)
void exibir_livro(Livro* livro) {
    if (livro == NULL) {
        printf("--- [REGISTRO INVALIDO/NULL] ---\n");
        return;
    }
    printf("[ID: %d] Titulo: %s | Autor: %s | Ano: %d | Categoria: %s\n",
        livro->id, livro->titulo, livro->autor, livro->ano, livro->categoria);
}

// Verifica ID repetido
int verificar_id_repetido(Biblioteca* bib, int id) {
    for (int i = 0; i < bib->tamanho_atual; i++) {
        if (bib->dados[i] != NULL && bib->dados[i]->id == id) {
            return 1; //ele encontrou um ID repetido
        }
    }
    return 0; //ele nao encontrou um ID repetido
}

// Funcao para criar novo livro
Livro* criar_novo_livro(Biblioteca* bib) {
    //alocacao da memoria
    Livro* novo_livro = (Livro*)malloc(sizeof(Livro));

    if (novo_livro == NULL) {
        printf("ERRO FATAL: Falha de memoria (malloc retornou NULL).\n");
        return NULL;
    }

    printf("\n--- CADASTRO DE LIVRO ---\n");

    // valida se o ID e valido
    int id_valido = 0;
    while (!id_valido) {
        printf("ID (inteiro positivo): ");
        if (scanf("%d", &novo_livro->id) != 1) {
            printf("Entrada invalida. Digite apenas numeros.\n");
            limpar_buffer();
            continue;
        }
        limpar_buffer();

        if (novo_livro->id <= 0) {
            printf("O ID deve ser positivo.\n");
        }
        else if (verificar_id_repetido(bib, novo_livro->id)) {
            printf("ERRO: O ID %d ja existe cadastrado.\n", novo_livro->id);
        }
        else {
            id_valido = 1;
        }
    }

    // leitura de srings
    printf("Titulo: ");
    ler_string(novo_livro->titulo, 100);

    printf("Autor: ");
    ler_string(novo_livro->autor, 100);

    // Le o ano e valida o ano
    printf("Ano: ");
    if (scanf("%d", &novo_livro->ano) != 1) {
        printf("Ano invalido. Cadastro cancelado.\n");
        free(novo_livro); // Limpa memória se falhar
        limpar_buffer();
        return NULL;
    }
    limpar_buffer();

    printf("Categoria: ");
    ler_string(novo_livro->categoria, 50);

    return novo_livro; // Retorna os dados do livro preenchido
}