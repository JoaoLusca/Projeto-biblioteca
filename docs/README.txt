SISTEMA DE GERENCIAMENTO DE BIBLIOTECA
=======================================

AUTOR: João Lucas Gomes de Moura
DATA: 10/12/2025

DESCRIÇÃO:
Sistema completo para gerenciamento de livros com:
- Cadastro com ID único
- Busca avançada (case-insensitive)
- Ordenação por título/ano
- Persistência em arquivos (texto e binário)
- Relatórios estatísticos
- Exportação CSV

ESTRUTURA:
src/     - Códigos fonte (.c)
include/ - Cabeçalhos (.h)

MÓDULOS:
- main.c     - Menu principal
- livros.c    - Operações com livros
- vetor.c    - Vetor dinâmico
- arquivos.c  - Persistência
- utils.c    - Funções auxiliares
