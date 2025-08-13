#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TadJogador.h"



//Inicializando um unico jogador por vez
void inicializaJogador(Jogador* jogador, char* nome, int dinheiro_inicial, int numero){
/*
Exemplo de fluxo:
Passo 1: Chame lerJogadores para ler os dados do arquivo de jogadores.
Passo 2: Para cada jogador lido e armazenado na estrutura de dados, chame inicializaJogador para inicializar cada jogador com os dados correspondentes.
*/
 strcpy(jogador->nome , nome);
 jogador->saldo = dinheiro_inicial;
 jogador->numero = numero;
 jogador->posicaoTabuleiro = 0; 
 jogador->numPropriedades = 0;
}

