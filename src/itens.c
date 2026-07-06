#include "itens.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Procura um item na lista encadeada pelo nome. */
Item *buscarItem(Item *lista, const char *nome)
{
    while (lista != NULL) {
        if (strcmp(lista->nome, nome) == 0) {
            return lista;
        }
        lista = lista->prox;
    }
    return NULL;
}

/* Adiciona um item novo ou soma quantidade se ele ja existir. */
Item *adicionarItem(Item *lista, const char *nome, const char *raridade, int poder, int quantidade)
{
    Item *item = buscarItem(lista, nome);

    if (item == NULL) {
        item = malloc(sizeof(Item));
        if (item == NULL) {
            printf("Erro de memoria.\n");
            return lista;
        }

        strcpy(item->nome, nome);
        strcpy(item->raridade, raridade);
        item->poder = poder;
        item->quantidadeEstoque = 0;
        item->quantidadeEmUso = 0;
        strcpy(item->corridaEmUso, "-");
        item->prox = lista;
        lista = item;
    }

    item->quantidadeEstoque += quantidade;
    return lista;
}

/* Move uma unidade do estoque para uma corrida. */
int distribuirItem(Item *lista, const char *nome, const char *corrida)
{
    Item *item = buscarItem(lista, nome);
    if (item == NULL || item->quantidadeEstoque <= 0) {
        return 0;
    }

    item->quantidadeEstoque--;
    item->quantidadeEmUso++;
    strcpy(item->corridaEmUso, corrida);
    return 1;
}

/* Devolve uma unidade em uso para o estoque. */
int devolverItem(Item *lista, const char *nome)
{
    Item *item = buscarItem(lista, nome);
    if (item == NULL || item->quantidadeEmUso <= 0) {
        return 0;
    }

    item->quantidadeEmUso--;
    item->quantidadeEstoque++;
    if (item->quantidadeEmUso == 0) {
        strcpy(item->corridaEmUso, "-");
    }
    return 1;
}

/* Consome definitivamente uma unidade que estava reservada para corrida. */
int consumirItem(Item *lista, const char *nome)
{
    Item *item = buscarItem(lista, nome);
    if (item == NULL || item->quantidadeEmUso <= 0) {
        return 0;
    }

    item->quantidadeEmUso--;
    if (item->quantidadeEmUso == 0) {
        strcpy(item->corridaEmUso, "-");
    }
    return 1;
}

/* Mostra todos os itens cadastrados na lista. */
void listarItens(Item *lista)
{
    if (lista == NULL) {
        printf("Nenhum item cadastrado.\n");
    }

    while (lista != NULL) {
        printf("%s | %s | poder %d | estoque %d | em uso %d\n",
               lista->nome,
               lista->raridade,
               lista->poder,
               lista->quantidadeEstoque,
               lista->quantidadeEmUso);
        lista = lista->prox;
    }
}

/* Libera toda a lista de itens. */
void liberarItens(Item *lista)
{
    while (lista != NULL) {
        Item *prox = lista->prox;
        free(lista);
        lista = prox;
    }
}
