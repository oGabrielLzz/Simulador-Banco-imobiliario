#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TadLocalidade.h"

void inicializaLocalidade(Localidade* localidade, const char* endereco, const char* cor,const char* nomeDono ,int custoDaCompra, int valorDeAluguel,char tipoDaConstrucao){
    strcpy(localidade->endereco, endereco);
    strcpy(localidade->cor, cor);
    strcpy(localidade->nomeDono, nomeDono);
    localidade->custoDaCompra = custoDaCompra;
    localidade->valorDeAluguel = valorDeAluguel;
    localidade->numeroDono = 0;
    localidade->tipoDaConstrucao = tipoDaConstrucao;

}
