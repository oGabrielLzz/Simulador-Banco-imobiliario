#ifndef TADJOGADOR_H
#define TADJOGADOR_H


struct Localidade;


typedef struct{
    char nome[50];
    int saldo;
    int numero;
    int posicaoTabuleiro;
    int numPropriedades;
}Jogador;

void inicializaJogador(Jogador* jogador, char* nome, int dinheiro_inicial, int numero);

#endif