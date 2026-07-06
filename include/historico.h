#ifndef HISTORICO_H
#define HISTORICO_H

#include "comum.h"

/* Resultado permanente de uma corrida finalizada. */
typedef struct {
    char pista[MAX_TEXTO];
    char vencedor[MAX_TEXTO];
    char itemMaisUsado[MAX_TEXTO];
    int acidentes;
} ResultadoCorrida;

/* No da pilha de historico; o resultado mais recente fica no topo. */
typedef struct NoHistorico {
    ResultadoCorrida resultado;
    struct NoHistorico *prox;
} NoHistorico;

void empilharHistorico(NoHistorico **topo, ResultadoCorrida resultado);
void listarHistorico(NoHistorico *topo);
void liberarHistorico(NoHistorico *topo);

#endif
