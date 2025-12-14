#ifndef ARQUIVO_H
#define ARQUIVO_H

#include "vetor.h" 

void salvar_txt(Biblioteca* bib, const char* nome_arquivo);
void carregar_txt(Biblioteca* bib, const char* nome_arquivo);
void salvar_binario(Biblioteca* bib, const char* nome_arquivo);
void carregar_binario(Biblioteca* bib, const char* nome_arquivo);
void exportar_csv(Biblioteca* bib, const char* nome_arquivo);

#endif // ARQUIVO_H