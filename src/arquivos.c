#include <stdio.h>
#include <stdlib.h>
#include "arquivos.h"
#include "vetor.h" 

//funcao que salva os dados dos livros em .txt
void salvar_txt(Biblioteca* bib, const char* nome_arquivo) {
    FILE* fp = fopen(nome_arquivo, "w");
    if (fp == NULL) { perror("ERRO ao criar arquivo TXT"); return; }

    for (int i = 0; i < bib->tamanho_atual; i++) {
        // gaard se tiver um ponteiro invalido
        if (bib->dados[i] == NULL) continue;

        fprintf(fp, "%d;%s;%s;%d;%s\n",
            bib->dados[i]->id, bib->dados[i]->titulo,
            bib->dados[i]->autor, bib->dados[i]->ano,
            bib->dados[i]->categoria);
    }
    fclose(fp);
    printf("Dados salvos em '%s' com sucesso.\n", nome_arquivo);
}

//carrega livros novos no .txt
void carregar_txt(Biblioteca* bib, const char* nome_arquivo) {
    FILE* fp = fopen(nome_arquivo, "r");
    if (fp == NULL) {
        printf("AVISO: Arquivo '%s' nao encontrado.\n", nome_arquivo);
        return;
    }

    char linha[256];
    int cont = 0;
    while (fgets(linha, sizeof(linha), fp) != NULL) {
        Livro* novo = (Livro*)malloc(sizeof(Livro));
        if (novo == NULL) break;

        // Tenta ler os 5 campos
        if (sscanf(linha, "%d;%99[^;];%99[^;];%d;%49[^\n]",
            &novo->id, novo->titulo, novo->autor, &novo->ano, novo->categoria) == 5)
        {
            adicionar_livro_biblioteca(bib, novo);
            cont++;
        }
        else {
            free(novo); // Libera se a linha estiver mal formatada
        }
    }
    fclose(fp);
    printf("Sucesso: %d livros carregados de '%s'.\n", cont, nome_arquivo);
}

//salva os livros em binario em um arquivo .data
void salvar_binario(Biblioteca* bib, const char* nome_arquivo) {
    FILE* fp = fopen(nome_arquivo, "wb");
    if (fp == NULL) { perror("ERRO binario"); return; }

    fwrite(&bib->tamanho_atual, sizeof(int), 1, fp);
    for (int i = 0; i < bib->tamanho_atual; i++) {
        if (bib->dados[i] != NULL)
            fwrite(bib->dados[i], sizeof(Livro), 1, fp);
    }
    fclose(fp);
    printf("Dados salvos em BINARIO.\n");
}

//carrega os livros novos no arquivo .data
void carregar_binario(Biblioteca* bib, const char* nome_arquivo) {
    FILE* fp = fopen(nome_arquivo, "rb");
    if (fp == NULL) return;

    int qtd = 0;
    fread(&qtd, sizeof(int), 1, fp);

    for (int i = 0; i < qtd; i++) {
        Livro* novo = (Livro*)malloc(sizeof(Livro));
        if (fread(novo, sizeof(Livro), 1, fp) == 1) {
            adicionar_livro_biblioteca(bib, novo);
        }
        else {
            free(novo);
            break;
        }
    }
    fclose(fp);
    printf("Sucesso: %d livros carregados do BINARIO.\n", bib->tamanho_atual);
}

//exporta os dados dos livros em arquivo CSV
void exportar_csv(Biblioteca* bib, const char* nome_arquivo) {
    FILE* fp = fopen(nome_arquivo, "w");
    if (!fp) { printf("Erro ao criar CSV.\n"); return; }

    fprintf(fp, "ID,Titulo,Autor,Ano,Categoria\n"); // Cabe�alho CSV
    for (int i = 0; i < bib->tamanho_atual; i++) {
        if (bib->dados[i]) {
            fprintf(fp, "%d,%s,%s,%d,%s\n",
                bib->dados[i]->id, bib->dados[i]->titulo, bib->dados[i]->autor,
                bib->dados[i]->ano, bib->dados[i]->categoria);
        }
    }
    fclose(fp);
    printf("Relatorio exportado para '%s'.\n", nome_arquivo);
}