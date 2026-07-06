#include "oficina.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Prepara a fila da oficina sem nenhum kart. */
void inicializarFilaOficina(FilaOficina *fila)
{
    fila->inicio = NULL;
    fila->fim = NULL;
}

/* Coloca um kart na fila de oficina, priorizando karts destruidos. */
void enfileirarKart(FilaOficina *fila, Kart kart)
{
    NoKart *novo = malloc(sizeof(NoKart));
    if (novo == NULL) {
        printf("Erro de memoria ao registrar kart.\n");
        return;
    }

    novo->kart = kart;
    novo->prox = NULL;

    if (fila->inicio == NULL) {
        fila->inicio = novo;
        fila->fim = novo;
    } else if (strcmp(kart.status, "Destruido") == 0) {
        novo->prox = fila->inicio;
        fila->inicio = novo;
    } else {
        fila->fim->prox = novo;
        fila->fim = novo;
    }
}

/* Remove o primeiro kart da fila de oficina. */
int desenfileirarKart(FilaOficina *fila, Kart *kart)
{
    NoKart *removido;

    if (fila->inicio == NULL) {
        return 0;
    }

    removido = fila->inicio;
    *kart = removido->kart;
    fila->inicio = removido->prox;
    if (fila->inicio == NULL) {
        fila->fim = NULL;
    }
    free(removido);
    return 1;
}

/* Mostra todos os karts aguardando manutencao. */
void listarFilaOficina(FilaOficina *fila)
{
    NoKart *atual = fila->inicio;

    if (atual == NULL) {
        printf("Nenhum kart aguardando.\n");
    }

    while (atual != NULL) {
        printf("%s | %s | durabilidade %d | %s\n",
               atual->kart.nome,
               atual->kart.tipo,
               atual->kart.durabilidade,
               atual->kart.status);
        atual = atual->prox;
    }
}

/* Libera todos os karts que ainda estavam na fila. */
void liberarFilaOficina(FilaOficina *fila)
{
    Kart descartado;
    while (desenfileirarKart(fila, &descartado)) {
    }
}
