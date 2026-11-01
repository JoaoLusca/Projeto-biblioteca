# Sistema de gerenciamento de biblioteca em C

Sistema de terminal para gerenciar o acervo de uma biblioteca. Foi escrito em C com foco em gerenciamento de memória e organização do código em módulos.

## Funcionalidades

- Cadastro de livros com ID único (título, autor, ano e categoria)
- Remoção por ID
- Busca por título, autor ou categoria, sem diferenciar maiúsculas e minúsculas
- Ordenação por título ou por ano com `qsort` e funções comparadoras
- Persistência em arquivo texto e binário
- Relatórios estatísticos e exportação em CSV

## Como o código está organizado

| Módulo | Responsabilidade |
|---|---|
| `src/main.c` | Menu principal |
| `src/livros.c` | Operações com livros |
| `src/vetor.c` | Vetor dinâmico de ponteiros (alocação, redimensionamento e liberação de memória) |
| `src/arquivos.c` | Leitura e gravação em arquivos |
| `src/utils.c` | Funções auxiliares |
| `include/` | Cabeçalhos (`.h`) de cada módulo |

O acervo fica em um vetor dinâmico de ponteiros para `Livro`. Quando a capacidade acaba, o vetor é realocado com `realloc`, e a memória é liberada com `free` ao encerrar o programa.

## Como compilar e executar

O `makefile` foi escrito para Windows:

```bash
make
.\bin\biblioteca.exe
```

No Linux ou macOS, compile diretamente com o `gcc`:

```bash
gcc -Wall -Wextra -std=c99 -Iinclude -o biblioteca src/*.c
./biblioteca
```

## O que pratiquei

Alocação dinâmica (`malloc`, `realloc` e `free`), ponteiros para ponteiros, ponteiros para função, manipulação de arquivos texto e binário e modularização com arquivos de cabeçalho.
