#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TadTabuleiro.h"

void inicializaTabuleiro(ListaTabuleiro *tabuleiro){
    tabuleiro->primeiro = NULL;
    tabuleiro->ultimo = NULL;
    tabuleiro->tamanho = 0;

}

void insereLocalidade(ListaTabuleiro* tabuleiro, Localidade localidade){
    Apontador *novo = (Apontador *)malloc(sizeof(Apontador));//alocando memoria para a localidadade
    novo->localidade = localidade;
    novo->prox = NULL;

    if (tabuleiro->tamanho == 0){
        tabuleiro->primeiro = novo;
        tabuleiro->ultimo = novo;
        novo->prox = novo; // Aponta para si mesmo para formar a lista circular
    } else {
        novo->prox = tabuleiro->primeiro; // Novo aponta para o primeiro elemento
        tabuleiro->ultimo->prox = novo; // Último elemento aponta para o novo
        tabuleiro->ultimo = novo;   // Atualiza o último para o novo elemento
    }

    tabuleiro->tamanho++;
}

Apontador* avancaCasas(Apontador* localidade_inicial, int movimento) {
    Apontador *atual = localidade_inicial;

    for (int i = 0; i < movimento; i++) {
        atual = atual->prox;
    }

    return atual;
}

void imprimirTabuleiro(ListaTabuleiro* tabuleiro) {
    if (tabuleiro->tamanho == 0) {
        printf("Tabuleiro vazio\n");
        return;
    }

    Apontador *atual = tabuleiro->primeiro;

    for (int i = 0; i < tabuleiro->tamanho; i++) {
        printf("%s -> ", atual->localidade.endereco);
        atual = atual->prox;
    }
    printf("Inicio\n");
}