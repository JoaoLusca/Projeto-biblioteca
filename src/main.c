#include <stdio.h>
#include <stdlib.h>
#include "vetor.h"   
#include "arquivos.h" 
#include "utils.h"   
#include "livros.h"

void exibir_menu() {
    printf("\n--- MENU PRINCIPAL ---\n");
    printf("1. Cadastrar livro\n");
    printf("2. Listar todos (Ordenar)\n");
    printf("3. Buscar livros\n");
    printf("4. Remover livro\n");
    printf("5. Salvar em TXT\n");
    printf("6. Salvar em Binario\n");
    printf("7. Exportar CSV\n");
    printf("8. Relatorios\n");
    printf("9. Sair\n");
    printf("Escolha: ");
}

int main() {
    Biblioteca bib;
    inicializar_biblioteca(&bib, 10);

    carregar_binario(&bib, "livros.dat");
    if (bib.tamanho_atual == 0) {
        carregar_txt(&bib, "livros.txt");
    }

    int opcao = 0;
    do {
        exibir_menu();
        if (scanf("%d", &opcao) != 1) opcao = 0;
        limpar_buffer();

        switch (opcao) {
        case 1: {
            //case 1 = criar novo livro
            Livro* novo = criar_novo_livro(&bib);
            if (novo != NULL) {
                adicionar_livro_biblioteca(&bib, novo);
                printf("Livro cadastrado com sucesso!\n");
            }
        } break;

        case 2: {
            //case 2 = listrar livros
            char op;
            printf("Ordenar por (T)itulo ou (A)no? (Enter para padrao): ");
            scanf("%c", &op); limpar_buffer();
            if (op == 't' || op == 'T') listar_livros(&bib, comparar_por_titulo);
            else if (op == 'a' || op == 'A') listar_livros(&bib, comparar_por_ano);
            else listar_livros(&bib, NULL);
        } break;

        case 3: {
            //case 3 = buscar livros
            int tipo; char termo[100];
            printf("Buscar por: 1-Titulo, 2-Autor, 3-Categoria: ");
            scanf("%d", &tipo); limpar_buffer();
            printf("Termo: ");
            ler_string(termo, 100);
            buscar_livros(&bib, termo, tipo);
        } break;

        case 4: {
            //case 4 = remover um livro por ID
            int id;
            printf("ID a remover: ");
            scanf("%d", &id); limpar_buffer();
            remover_livro_por_id(&bib, id);
        } break;

        //case 5 = salva dados em arquivo .txt / case 6 = salvar arquivo em .data / case 7 = salvar dados em arquivo CSV
        case 5: salvar_txt(&bib, "livros.txt"); break;
        case 6: salvar_binario(&bib, "livros.dat"); break;
        case 7: exportar_csv(&bib, "biblioteca.csv"); break;

        case 8: {
            //case 8 = gera relatorios simples dependendo do tipo de relatorio escolhido (total, categorias e antigo/recente)
            int r;
            printf("1-Total, 2-Categoria, 3-Antigo/Recente: ");
            scanf("%d", &r); limpar_buffer();
            if (r == 1) gerar_relatorio_total(&bib);
            else if (r == 2) gerar_relatorio_por_categoria(&bib);
            else if (r == 3) gerar_relatorio_antigo_recente(&bib);
        } break;

        case 9:
            //case 9 = ele sai, mas antes pergunta se quer salvar todas as alterações anteriores nos arquivos .txt e .data
            if (perguntar_se_salva() == 's') {
                salvar_binario(&bib, "livros.dat");
                salvar_txt(&bib, "livros.txt");
            }
            liberar_biblioteca(&bib);
            break;

        default: printf("Opcao invalida.\n");
        }

        //espera o usuario dar ENTER para poder continuar e limpa o terminal(fica visualmente, mais agradavel hehehe)
        limpar_buffer(); 
        printf("\nPressione ENTER para continuar...\n");
        getchar();
        system("cls");
    } while (opcao != 9);

    return 0;
}