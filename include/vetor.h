#ifndef VETOR_H
#define VETOR_H

#include "livros.h"

// Definição da estrutura Biblioteca
typedef struct Biblioteca {
    Livro** dados;     // Array de ponteiros para Livro
    int tamanho_atual; // Quantidade de livros ocupados
    int capacidade;    // Tamanho total alocado na memória
} Biblioteca;

// --- Gerenciamento de Memória ---
void inicializar_biblioteca(Biblioteca* bib, int capacidade_inicial);
void liberar_biblioteca(Biblioteca* bib); // Libera mallocs
void redimensionar(Biblioteca* bib); // Aumenta capacidade se necessário
void adicionar_livro_biblioteca(Biblioteca* bib, Livro* novo_livro);
void remover_livro_por_id(Biblioteca* bib, int id_remover);

// --- Funcionalidades de Lista e Busca ---
void listar_livros(Biblioteca* bib, int (*comparador)(const void*, const void*));
void buscar_livros(Biblioteca* bib, const char* termo_busca, int tipo_busca);

// Comparadores para o qsort
int comparar_por_titulo(const void* a, const void* b);
int comparar_por_ano(const void* a, const void* b);

void gerar_relatorio_total(Biblioteca* bib);
void gerar_relatorio_antigo_recente(Biblioteca* bib);
void gerar_relatorio_por_categoria(Biblioteca* bib);

#endif // VETOR_H