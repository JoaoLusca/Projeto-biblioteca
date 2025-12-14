# Makefile para Windows
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude
TARGET = bin\biblioteca.exe

# Lista expl�cita
SRCS = src\main.c src\livros.c src\vetor.c src\arquivos.c src\utils.c

all:
	@if not exist bin mkdir bin
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	@if exist bin rmdir /S /Q bin 2>nul
	@del /Q *.o *.exe 2>nul

run: all
	$(TARGET)

.PHONY: all clean run