#ifndef LIVRO_H
#define LIVRO_H

// Estrutura principal do Livro
typedef struct {
    int id;
    char titulo[100];
    char autor[100];
    int ano;
    char categoria[50];
} Livro;

struct Biblioteca;

void exibir_livro(Livro* livro);

int verificar_id_repetido(struct Biblioteca* bib, int id);

Livro* criar_novo_livro(struct Biblioteca* bib);

#endif // LIVRO_H