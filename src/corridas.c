#include "corridas.h"

#include <stdio.h>
#include <string.h>

/* Prepara o heap de corridas vazio. */
void inicializarHeapCorridas(HeapCorridas *heap)
{
    heap->tamanho = 0;
    heap->proximaOrdem = 1;
}

/* Verifica se a corrida A tem prioridade maior que a corrida B. */
static int corridaTemPrioridade(Corrida a, Corrida b)
{
    if (a.perigo != b.perigo) {
        return a.perigo > b.perigo;
    }
    return a.ordemCadastro < b.ordemCadastro;
}

/* Troca duas corridas dentro do heap. */
static void trocarCorrida(Corrida *a, Corrida *b)
{
    Corrida tmp = *a;
    *a = *b;
    *b = tmp;
}

/* Sobe a corrida recem-inserida ate a posicao correta do heap. */
static void subirHeap(HeapCorridas *heap, int indice)
{
    while (indice > 0) {
        int pai = (indice - 1) / 2;
        if (!corridaTemPrioridade(heap->dados[indice], heap->dados[pai])) {
            break;
        }
        trocarCorrida(&heap->dados[indice], &heap->dados[pai]);
        indice = pai;
    }
}

/* Desce a raiz do heap depois de remover a corrida prioritaria. */
static void descerHeap(HeapCorridas *heap, int indice)
{
    while (1) {
        int esq = 2 * indice + 1;
        int dir = 2 * indice + 2;
        int melhor = indice;

        if (esq < heap->tamanho && corridaTemPrioridade(heap->dados[esq], heap->dados[melhor])) {
            melhor = esq;
        }
        if (dir < heap->tamanho && corridaTemPrioridade(heap->dados[dir], heap->dados[melhor])) {
            melhor = dir;
        }
        if (melhor == indice) {
            break;
        }
        trocarCorrida(&heap->dados[indice], &heap->dados[melhor]);
        indice = melhor;
    }
}

/* Insere uma corrida no heap de prioridades. */
void inserirCorrida(HeapCorridas *heap, Corrida corrida)
{
    if (heap->tamanho >= MAX_HEAP) {
        printf("Central de corridas cheia.\n");
        return;
    }
    corrida.ordemCadastro = heap->proximaOrdem++;
    strcpy(corrida.status, "Aguardando");
    heap->dados[heap->tamanho] = corrida;
    subirHeap(heap, heap->tamanho);
    heap->tamanho++;
}

/* Remove e devolve a corrida mais perigosa do heap. */
Corrida removerCorridaPrioritaria(HeapCorridas *heap)
{
    Corrida escolhida = heap->dados[0];
    heap->tamanho--;
    heap->dados[0] = heap->dados[heap->tamanho];
    descerHeap(heap, 0);
    return escolhida;
}

/* Lista o vetor interno do heap, mostrando as corridas programadas. */
void listarCorridas(HeapCorridas *heap)
{
    int i;
    if (heap->tamanho == 0) {
        printf("Nenhuma corrida cadastrada.\n");
        return;
    }
    for (i = 0; i < heap->tamanho; i++) {
        printf("%d. %s | perigo %d | %d voltas | %s | ordem %d\n",
               i + 1,
               heap->dados[i].pista,
               heap->dados[i].perigo,
               heap->dados[i].voltas,
               heap->dados[i].clima,
               heap->dados[i].ordemCadastro);
    }
}

/* Informa se o heap nao tem nenhuma corrida cadastrada. */
int heapCorridasVazio(HeapCorridas *heap)
{
    return heap->tamanho == 0;
}
