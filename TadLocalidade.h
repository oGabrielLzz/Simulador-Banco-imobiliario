#ifndef TADLOCALIDADE_H
#define TADLOCALIDADE_H

struct Jogador;

typedef struct{
  char endereco[100];
  char cor[20];
  int custoDaCompra;
  int valorDeAluguel;
  char nomeDono[50];//usado apenas em um printf na hora de pagar o aluguel e na função imprimeEstadoJogo
  int numeroDono;
  char tipoDaConstrucao; 
}Localidade;

void inicializaLocalidade(Localidade* localidade, const char* endereco, const char* cor, const char* nomeDono , int custoDaCompra, int valorDeAluguel,char tipoDaConstrucao);

#endif