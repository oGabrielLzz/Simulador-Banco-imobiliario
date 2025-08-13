#ifndef TADJOGO_H
#define TADJOGO_H

#include "TadJogador.h"
#include "TadTabuleiro.h"
#define MAX_JOGADORES 100
#define BONUS_PASSA_INICIO 200
#define BONUS_CASA_INICIO 500

typedef struct {
    ListaTabuleiro tabuleiro;
    Jogador jogadores[MAX_JOGADORES];
    int num_jogadores;
    int jogador_atual;
} Jogo;


void preencheTabuleiro(ListaTabuleiro *tabuleiro);
void adicionaJogadores(Jogador jogadores[], int *numJogadores);
void inicializaJogo(Jogo *jogo, ListaTabuleiro tabuleiro, Jogador jogadores[], int numJogadores);
int rolaDados();
void movimentaJogador(Jogo *jogo,int somaDados);
void compraPropriedade(Jogo *jogo);
void constroiCasaHotel(Jogador *jogador, Localidade *localidade, int custoConstrucao, char tipoConstrucao);
void verificaFalencia(Jogo *jogo, int indiceJogador);
void proximaRodada(Jogo *jogo);
void pagaAluguel(Jogo *jogo);
void imprimeEstadoJogo(Jogo *jogo);
void encontrarVencedores(Jogo *jogo, int *vencedores, int *numVencedores);
void escreveEstadoFinalJogo(Jogo *jogo);
void escreveFinalTabuleiro(Jogo *jogo);

#endif


