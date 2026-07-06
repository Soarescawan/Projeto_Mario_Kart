#include "pilotos.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Devolve a altura de um no da AVL; no vazio tem altura zero. */
static int altura(NoPiloto *no)
{
    return no == NULL ? 0 : no->altura;
}

/* Calcula o maior de dois inteiros. */
static int maior(int a, int b)
{
    return a > b ? a : b;
}

/* Atualiza a altura de um no depois de insercoes, remocoes ou rotacoes. */
static void atualizarAltura(NoPiloto *no)
{
    if (no != NULL) {
        no->altura = 1 + maior(altura(no->esq), altura(no->dir));
    }
}

/* Calcula o balanceamento da AVL: positivo pesa para a esquerda. */
static int fatorBalanceamento(NoPiloto *no)
{
    return no == NULL ? 0 : altura(no->esq) - altura(no->dir);
}

/* Faz uma rotacao para a direita e devolve a nova raiz do trecho. */
static NoPiloto *rotacaoDireita(NoPiloto *y)
{
    NoPiloto *x = y->esq;
    NoPiloto *t2 = x->dir;

    x->dir = y;
    y->esq = t2;

    atualizarAltura(y);
    atualizarAltura(x);
    return x;
}

/* Faz uma rotacao para a esquerda e devolve a nova raiz do trecho. */
static NoPiloto *rotacaoEsquerda(NoPiloto *x)
{
    NoPiloto *y = x->dir;
    NoPiloto *t2 = y->esq;

    y->esq = x;
    x->dir = t2;

    atualizarAltura(x);
    atualizarAltura(y);
    return y;
}

/* Reequilibra um no da AVL quando algum lado ficou pesado demais. */
static NoPiloto *balancear(NoPiloto *no)
{
    int fator;

    if (no == NULL) {
        return NULL;
    }

    atualizarAltura(no);
    fator = fatorBalanceamento(no);

    if (fator > 1 && fatorBalanceamento(no->esq) < 0) {
        no->esq = rotacaoEsquerda(no->esq);
    }
    if (fator > 1) {
        return rotacaoDireita(no);
    }
    if (fator < -1 && fatorBalanceamento(no->dir) > 0) {
        no->dir = rotacaoDireita(no->dir);
    }
    if (fator < -1) {
        return rotacaoEsquerda(no);
    }

    return no;
}

/* Cria um no novo da arvore de pilotos. */
static NoPiloto *criarNoPiloto(Piloto piloto)
{
    NoPiloto *novo = malloc(sizeof(NoPiloto));
    if (novo == NULL) {
        printf("Erro de memoria ao cadastrar piloto.\n");
        return NULL;
    }

    novo->piloto = piloto;
    novo->altura = 1;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

/* Encontra o menor no de uma subarvore, usado na remocao da AVL. */
static NoPiloto *menorNo(NoPiloto *raiz)
{
    while (raiz != NULL && raiz->esq != NULL) {
        raiz = raiz->esq;
    }
    return raiz;
}

/* Insere ou atualiza um piloto na AVL usando o nome como chave. */
NoPiloto *inserirPiloto(NoPiloto *raiz, Piloto piloto)
{
    int cmp;

    if (raiz == NULL) {
        return criarNoPiloto(piloto);
    }

    cmp = strcmp(piloto.nome, raiz->piloto.nome);
    if (cmp < 0) {
        raiz->esq = inserirPiloto(raiz->esq, piloto);
    } else if (cmp > 0) {
        raiz->dir = inserirPiloto(raiz->dir, piloto);
    } else {
        raiz->piloto = piloto;
        return raiz;
    }

    return balancear(raiz);
}

/* Busca um piloto na AVL pelo nome. */
Piloto *buscarPiloto(NoPiloto *raiz, const char *nome)
{
    int cmp;

    if (raiz == NULL) {
        return NULL;
    }

    cmp = strcmp(nome, raiz->piloto.nome);
    if (cmp == 0) {
        return &raiz->piloto;
    }
    if (cmp < 0) {
        return buscarPiloto(raiz->esq, nome);
    }
    return buscarPiloto(raiz->dir, nome);
}

/* Remove um piloto da AVL pelo nome e mantem a arvore balanceada. */
NoPiloto *removerPiloto(NoPiloto *raiz, const char *nome)
{
    int cmp;

    if (raiz == NULL) {
        return NULL;
    }

    cmp = strcmp(nome, raiz->piloto.nome);
    if (cmp < 0) {
        raiz->esq = removerPiloto(raiz->esq, nome);
    } else if (cmp > 0) {
        raiz->dir = removerPiloto(raiz->dir, nome);
    } else {
        if (raiz->esq == NULL || raiz->dir == NULL) {
            NoPiloto *filho = raiz->esq != NULL ? raiz->esq : raiz->dir;
            free(raiz);
            return filho;
        }

        NoPiloto *sucessor = menorNo(raiz->dir);
        raiz->piloto = sucessor->piloto;
        raiz->dir = removerPiloto(raiz->dir, sucessor->piloto.nome);
    }

    return balancear(raiz);
}

/* Libera todos os nos da arvore de pilotos. */
void liberarPilotos(NoPiloto *raiz)
{
    if (raiz == NULL) {
        return;
    }
    liberarPilotos(raiz->esq);
    liberarPilotos(raiz->dir);
    free(raiz);
}

/* Lista todos os pilotos em ordem alfabetica. */
void listarPilotos(NoPiloto *raiz)
{
    if (raiz == NULL) {
        return;
    }
    listarPilotos(raiz->esq);
    printf("%s | %s | vel %d | trofeus %d | %s | %d pts\n",
           raiz->piloto.nome,
           raiz->piloto.categoria,
           raiz->piloto.velocidade,
           raiz->piloto.trofeus,
           raiz->piloto.status,
           raiz->piloto.pontos);
    listarPilotos(raiz->dir);
}

/* Lista apenas pilotos de uma categoria escolhida. */
void listarPorCategoria(NoPiloto *raiz, const char *categoria)
{
    if (raiz == NULL) {
        return;
    }
    listarPorCategoria(raiz->esq, categoria);
    if (strcmp(raiz->piloto.categoria, categoria) == 0) {
        printf("%s | vel %d | %s\n", raiz->piloto.nome, raiz->piloto.velocidade, raiz->piloto.status);
    }
    listarPorCategoria(raiz->dir, categoria);
}

/* Lista pilotos que estao suspensos. */
void listarSuspensos(NoPiloto *raiz)
{
    if (raiz == NULL) {
        return;
    }
    listarSuspensos(raiz->esq);
    if (strcmp(raiz->piloto.status, "Suspenso") == 0) {
        printf("%s | %s | %d trofeus\n", raiz->piloto.nome, raiz->piloto.categoria, raiz->piloto.trofeus);
    }
    listarSuspensos(raiz->dir);
}

/* Mostra pilotos com pelo menos uma vitoria, servindo como ranking historico. */
void rankingVitorias(NoPiloto *raiz)
{
    if (raiz == NULL) {
        return;
    }
    rankingVitorias(raiz->esq);
    if (raiz->piloto.vitorias > 0) {
        printf("%s | %d vitorias | %d participacoes\n",
               raiz->piloto.nome,
               raiz->piloto.vitorias,
               raiz->piloto.participacoes);
    }
    rankingVitorias(raiz->dir);
}

/* Mostra a classificacao completa do campeonato em ordem alfabetica. */
void listarClassificacao(NoPiloto *raiz)
{
    if (raiz == NULL) {
        return;
    }
    listarClassificacao(raiz->esq);
    printf("%s | %d pontos | %d trofeus\n", raiz->piloto.nome, raiz->piloto.pontos, raiz->piloto.trofeus);
    listarClassificacao(raiz->dir);
}
