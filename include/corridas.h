#ifndef CORRIDAS_H
#define CORRIDAS_H

#include "comum.h"

#define MAX_HEAP 100

/* Guarda uma corrida que ainda sera executada pela central. */
typedef struct {
    char pista[MAX_TEXTO];
    int voltas;
    int perigo;
    char clima[MAX_TEXTO];
    int ordemCadastro;
    char status[20];
} Corrida;

/* Heap maximo de corridas: maior perigo sai primeiro; empate usa cadastro antigo. */
typedef struct {
    Corrida dados[MAX_HEAP];
    int tamanho;
    int proximaOrdem;
} HeapCorridas;

void inicializarHeapCorridas(HeapCorridas *heap);
void inserirCorrida(HeapCorridas *heap, Corrida corrida);
Corrida removerCorridaPrioritaria(HeapCorridas *heap);
void listarCorridas(HeapCorridas *heap);
int heapCorridasVazio(HeapCorridas *heap);

#endif
