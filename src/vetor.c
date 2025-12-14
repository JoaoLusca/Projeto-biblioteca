#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vetor.h"
#include "utils.h"

// Inicializa a estrutura da biblioteca
void inicializar_biblioteca(Biblioteca* bib, int capacidade_inicial) {
    bib->capacidade = capacidade_inicial;
    bib->tamanho_atual = 0;
    // Aloca o array de ponteiros
    bib->dados = (Livro**)malloc(bib->capacidade * sizeof(Livro*));

    if (bib->dados == NULL) {
        perror("ERRO CRITICO: Falha ao inicializar biblioteca");
        exit(1);
    }
}

// Libera memória para evitar vazamentos
void liberar_biblioteca(Biblioteca* bib) {
    for (int i = 0; i < bib->tamanho_atual; i++) {
        if (bib->dados[i] != NULL) {
            free(bib->dados[i]); // Libera a struct Livro
        }
    }
    free(bib->dados); // Libera o array
    bib->dados = NULL;
    bib->tamanho_atual = 0;
    printf("Memoria liberada com sucesso.\n");
}

// Expande o vetor se estiver cheio (Critério D.2)
void redimensionar(Biblioteca* bib) {
    if (bib->tamanho_atual >= bib->capacidade) {
        int nova_capacidade = bib->capacidade * 2;
        Livro** temp = (Livro**)realloc(bib->dados, nova_capacidade * sizeof(Livro*));

        if (temp == NULL) {
            printf("ERRO: Falha ao redimensionar vetor (memoria insuficiente).\n");
            return;
        }
        bib->dados = temp;
        bib->capacidade = nova_capacidade;
        // printf("Debug: Vetor expandido para %d posicoes.\n", nova_capacidade);
    }
}

// Adiciona ponteiro ao vetor
void adicionar_livro_biblioteca(Biblioteca* bib, Livro* novo_livro) {
    if (novo_livro == NULL) return; // Proteção extra
    redimensionar(bib);
    bib->dados[bib->tamanho_atual] = novo_livro;
    bib->tamanho_atual++;
}

// Remove e reorganiza (shift left)
void remover_livro_por_id(Biblioteca* bib, int id_remover) {
    int i, encontrado = 0;
    for (i = 0; i < bib->tamanho_atual; i++) {
        if (bib->dados[i] != NULL && bib->dados[i]->id == id_remover) {
            encontrado = 1;
            break; // 'i' é a posição a remover
        }
    }

    if (encontrado) {
        free(bib->dados[i]); // Libera a struct

        // Desloca os elementos subsequentes para cobrir o buraco
        for (int j = i; j < bib->tamanho_atual - 1; j++) {
            bib->dados[j] = bib->dados[j + 1];
        }

        bib->dados[bib->tamanho_atual - 1] = NULL; // Zera o último ponteiro (opcional, boa prática)
        bib->tamanho_atual--;
        printf("Livro ID %d removido com sucesso.\n", id_remover);
    }
    else {
        printf("Livro ID %d nao encontrado.\n", id_remover);
    }
}

// --- Listagem e Ordenação ---

int comparar_por_titulo(const void* a, const void* b) {
    Livro* la = *(Livro**)a;
    Livro* lb = *(Livro**)b;
    return strcmp(la->titulo, lb->titulo);
}

int comparar_por_ano(const void* a, const void* b) {
    Livro* la = *(Livro**)a;
    Livro* lb = *(Livro**)b;
    return la->ano - lb->ano;
}

void listar_livros(Biblioteca* bib, int (*comparador)(const void*, const void*)) {
    if (bib->tamanho_atual == 0) {
        printf("\nBiblioteca vazia.\n");
        return;
    }

    if (comparador != NULL) {
        qsort(bib->dados, bib->tamanho_atual, sizeof(Livro*), comparador);
        printf("\n(Lista ordenada)\n");
    }

    printf("\n--- LISTAGEM DE LIVROS (%d) ---\n", bib->tamanho_atual);
    for (int i = 0; i < bib->tamanho_atual; i++) {
        // Verificação de segurança antes de exibir
        if (bib->dados[i] != NULL) {
            exibir_livro(bib->dados[i]);
        }
    }
}

void buscar_livros(Biblioteca* bib, const char* termo_busca, int tipo_busca) {
    if (bib->tamanho_atual == 0) {
        printf("\nBiblioteca vazia.\n");
        return;
    }

    int encontrados = 0;
    printf("\n--- RESULTADO DA BUSCA ---\n");

    for (int i = 0; i < bib->tamanho_atual; i++) {
        if (bib->dados[i] == NULL) continue;

        char* campo = NULL;
        if (tipo_busca == BUSCA_TITULO) campo = bib->dados[i]->titulo;
        else if (tipo_busca == BUSCA_AUTOR) campo = bib->dados[i]->autor;
        else if (tipo_busca == BUSCA_CATEGORIA) campo = bib->dados[i]->categoria;

        // Usa a função insensível do utils.c
        if (campo != NULL && contem_substring_insensivel(campo, termo_busca)) {
            exibir_livro(bib->dados[i]);
            encontrados++;
        }
    }

    if (encontrados == 0) printf("Nenhum livro encontrado.\n");
}

// --- Relatórios Simples ---

void gerar_relatorio_total(Biblioteca* bib) {
    printf("\nTotal de livros: %d\n", bib->tamanho_atual);
}

void gerar_relatorio_antigo_recente(Biblioteca* bib) {
    if (bib->tamanho_atual == 0) return;
    Livro* antigo = bib->dados[0];
    Livro* recente = bib->dados[0];

    for (int i = 1; i < bib->tamanho_atual; i++) {
        if (bib->dados[i]->ano < antigo->ano) antigo = bib->dados[i];
        if (bib->dados[i]->ano > recente->ano) recente = bib->dados[i];
    }
    printf("\nMais antigo: %s (%d)\n", antigo->titulo, antigo->ano);
    printf("Mais recente: %s (%d)\n", recente->titulo, recente->ano);
}

// Struct auxiliar interna
typedef struct { char nome[50]; int qtd; } CategoriaCont;

void gerar_relatorio_por_categoria(Biblioteca* bib) {
    if (bib->tamanho_atual == 0) return;

    CategoriaCont* cats = (CategoriaCont*)calloc(bib->tamanho_atual, sizeof(CategoriaCont));
    int qtd_cats = 0;

    for (int i = 0; i < bib->tamanho_atual; i++) {
        int existe = 0;
        for (int j = 0; j < qtd_cats; j++) {
            if (strcmp(cats[j].nome, bib->dados[i]->categoria) == 0) {
                cats[j].qtd++;
                existe = 1;
                break;
            }
        }
        if (!existe) {
            strcpy(cats[qtd_cats].nome, bib->dados[i]->categoria);
            cats[qtd_cats].qtd = 1;
            qtd_cats++;
        }
    }

    printf("\n--- Por Categoria ---\n");
    for (int i = 0; i < qtd_cats; i++) {
        printf("%s: %d\n", cats[i].nome, cats[i].qtd);
    }
    free(cats);
}