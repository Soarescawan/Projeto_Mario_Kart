#ifndef PILOTOS_H
#define PILOTOS_H

#include "comum.h"

/* Guarda os dados de um piloto inscrito no campeonato. */
typedef struct {
    char nome[MAX_TEXTO];
    char categoria[20];
    int velocidade;
    int trofeus;
    char status[20];
    int pontos;
    int participacoes;
    int vitorias;
} Piloto;

/* No da arvore AVL usada para buscar pilotos rapidamente pelo nome. */
typedef struct NoPiloto {
    Piloto piloto;
    int altura;
    struct NoPiloto *esq;
    struct NoPiloto *dir;
} NoPiloto;

NoPiloto *inserirPiloto(NoPiloto *raiz, Piloto piloto);
Piloto *buscarPiloto(NoPiloto *raiz, const char *nome);
NoPiloto *removerPiloto(NoPiloto *raiz, const char *nome);
void liberarPilotos(NoPiloto *raiz);
void listarPilotos(NoPiloto *raiz);
void listarPorCategoria(NoPiloto *raiz, const char *categoria);
void listarSuspensos(NoPiloto *raiz);
void rankingVitorias(NoPiloto *raiz);
void listarClassificacao(NoPiloto *raiz);

#endif
