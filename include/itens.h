#ifndef ITENS_H
#define ITENS_H

#include "comum.h"

/* Guarda um item do arsenal em uma lista encadeada simples. */
typedef struct Item {
    char nome[MAX_TEXTO];
    char raridade[20];
    int poder;
    int quantidadeEstoque;
    int quantidadeEmUso;
    char corridaEmUso[MAX_TEXTO];
    struct Item *prox;
} Item;

Item *buscarItem(Item *lista, const char *nome);
Item *adicionarItem(Item *lista, const char *nome, const char *raridade, int poder, int quantidade);
int distribuirItem(Item *lista, const char *nome, const char *corrida);
int devolverItem(Item *lista, const char *nome);
int consumirItem(Item *lista, const char *nome);
void listarItens(Item *lista);
void liberarItens(Item *lista);

#endif
