#ifndef SISTEMA_H
#define SISTEMA_H

#include "corridas.h"
#include "historico.h"
#include "itens.h"
#include "oficina.h"
#include "pilotos.h"

/* Reune os TADs principais para os menus trabalharem juntos. */
typedef struct {
    HeapCorridas corridas;
    NoPiloto *pilotos;
    Item *itens;
    FilaOficina oficina;
    NoHistorico *historico;
} Sistema;

void inicializarSistema(Sistema *s);
void liberarSistema(Sistema *s);
void menuPrincipal(Sistema *s);

#endif
