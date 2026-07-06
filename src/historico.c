#include "historico.h"

#include <stdio.h>
#include <stdlib.h>

/* Empilha um resultado no historico permanente. */
void empilharHistorico(NoHistorico **topo, ResultadoCorrida resultado)
{
    NoHistorico *novo = malloc(sizeof(NoHistorico));
    if (novo == NULL) {
        printf("Erro de memoria ao registrar historico.\n");
        return;
    }

    novo->resultado = resultado;
    novo->prox = *topo;
    *topo = novo;
}

/* Mostra o historico do mais recente para o mais antigo. */
void listarHistorico(NoHistorico *topo)
{
    if (topo == NULL) {
        printf("Historico vazio.\n");
    }

    while (topo != NULL) {
        printf("%s | vencedor %s | item %s | acidentes %d\n",
               topo->resultado.pista,
               topo->resultado.vencedor,
               topo->resultado.itemMaisUsado,
               topo->resultado.acidentes);
        topo = topo->prox;
    }
}

/* Libera a pilha inteira de historico. */
void liberarHistorico(NoHistorico *topo)
{
    while (topo != NULL) {
        NoHistorico *prox = topo->prox;
        free(topo);
        topo = prox;
    }
}
