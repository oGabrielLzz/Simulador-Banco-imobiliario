#ifndef TADTABULEIRO_H
#define TADTABULEIRO_H
#include "TadLocalidade.h"
#define MAX_LOCALIDADES 40


typedef struct Apontador{
    struct Apontador *prox;
    Localidade localidade;
}Apontador;

typedef struct {
    int tamanho;
    Apontador *primeiro;
    Apontador *ultimo;
}ListaTabuleiro;


void inicializaTabuleiro(ListaTabuleiro *tabuleiro);
void insereLocalidade(ListaTabuleiro* tabuleiro, Localidade localidade);
Apontador* avancaCasas(Apontador* localidade_inicial, int movimento);
void imprimirTabuleiro(ListaTabuleiro* tabuleiro);

#endif