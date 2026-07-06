#ifndef OFICINA_H
#define OFICINA_H

#include "comum.h"

/* Guarda os dados basicos de um kart enviado ou retirado da oficina. */
typedef struct {
    char nome[MAX_TEXTO];
    char tipo[30];
    int durabilidade;
    char status[20];
} Kart;

/* No da fila de oficina; karts destruidos entram antes dos danificados. */
typedef struct NoKart {
    Kart kart;
    struct NoKart *prox;
} NoKart;

/* Fila de manutencao da oficina do Professor E. Gadd. */
typedef struct {
    NoKart *inicio;
    NoKart *fim;
} FilaOficina;

void inicializarFilaOficina(FilaOficina *fila);
void enfileirarKart(FilaOficina *fila, Kart kart);
int desenfileirarKart(FilaOficina *fila, Kart *kart);
void listarFilaOficina(FilaOficina *fila);
void liberarFilaOficina(FilaOficina *fila);

#endif
