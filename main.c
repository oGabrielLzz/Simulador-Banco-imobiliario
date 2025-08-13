#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "TadJogo.h"
#include "TadJogador.h"
#include "TadTabuleiro.h"


int main() {
    srand(time(NULL));
    ListaTabuleiro tabuleiro;
    int numCasas;

    int numRodadasMax = 10;

    printf("Preenchendo tabuleiro...\n");
    preencheTabuleiro(&tabuleiro);

    int numJogadores;
    Jogador jogadores[MAX_JOGADORES];
    printf("Adicionando jogadores...\n");
    adicionaJogadores(jogadores, &numJogadores);


   Jogo jogo;
   inicializaJogo(&jogo, tabuleiro, jogadores, numJogadores);


    printf("Jogadores:\n");
    for (int i = 0; i < numJogadores; i++) {
        printf("Nome: %s, Saldo: %d ,Numero %d\n", jogo.jogadores[i].nome, jogo.jogadores[i].saldo ,jogo.jogadores[i].numero);
    }

    printf("___________________________________________________________\n");
    printf("Tabuleiro Montado\n");
    imprimirTabuleiro(&tabuleiro);
    printf("___________________________________________________________\n");

    printf("\n|----------INICIO JOGO-----------|\n");

    for (int rodada = 1; rodada <= numRodadasMax; rodada++) {
        printf("|------------------Rodada %d--------------------|\n", rodada);

        for (int j = 0; j < numJogadores; j++) {
            printf("Vez do jogador %s. Pressione 1 para rolar os dados: ", jogo.jogadores[jogo.jogador_atual].nome);
            int comando;
            scanf("%d", &comando);
            if (comando == 1) {
                int x = rolaDados();
                printf("Numero sorteado: %d\n", x);

                movimentaJogador(&jogo, x);

                Jogador *jogador_atual = &jogo.jogadores[jogo.jogador_atual];
                Apontador *localidade_atual = avancaCasas(jogo.tabuleiro.primeiro, jogador_atual->posicaoTabuleiro);
                
             if(strcmp(localidade_atual->localidade.endereco, "Inicio") != 0){
                if (localidade_atual->localidade.numeroDono == 0){
                    char decisaodecompra;
                    printf("Voce esta em %s que custa R$%d,00 \n ",localidade_atual->localidade.endereco,localidade_atual->localidade.custoDaCompra);
                    printf("Essa propriedade nao tem dono: Deseja compra-la por? (s -> sim / n -> nao): ");
                    scanf(" %c", &decisaodecompra);
                    if (decisaodecompra == 's') {
                        compraPropriedade(&jogo);
                    } else {
                        printf("Nao comprou.\n");
                    }

                } else if(localidade_atual->localidade.numeroDono == jogador_atual->numero){
                    printf("Propriedade do jogador atual\n");
                    int custoConstrucao = localidade_atual->localidade.custoDaCompra;
                    char tipoConstrucao = localidade_atual->localidade.tipoDaConstrucao;
                     
                   char decisaodeevoluir;  
                   printf("Voce deseja evoluir sua construcao para CASA ou HOTEL por R$%d,00  ,(s->sim,n->nao): ",localidade_atual->localidade.custoDaCompra);
                   scanf(" %c",&decisaodeevoluir);
                   
                    if(decisaodeevoluir == 's'){
                         constroiCasaHotel(jogador_atual, &localidade_atual->localidade, custoConstrucao, tipoConstrucao);
                    }else{
                        printf("Nao evoluiu.");
                    }    
       
                } else {
                    printf("Propriedade de jogador(a) %s , pagando aluguel de R$%d,00 automaticamente!\n",localidade_atual->localidade.nomeDono,localidade_atual->localidade.valorDeAluguel);
                    pagaAluguel(&jogo);
                }
             }else{
                printf("Voce esta no inicio do tabuleiro.\n");
             }

                imprimeEstadoJogo(&jogo);
                printf("\n\n");
                proximaRodada(&jogo);
            }
        }
    }

    printf("|-------------------------------------|\n");
    printf("Fim do jogo após %d rodadas\n", numRodadasMax);

    int vencedores[MAX_JOGADORES], numVencedores;
    encontrarVencedores(&jogo, vencedores, &numVencedores);

    printf("Vencedor(es):\n");
    for (int i = 0; i < numVencedores; i++) {
        printf("%s\n", jogo.jogadores[vencedores[i]].nome);
    }
    printf("\n");
    printf("___________________________________________\n");
    printf("\n");
//--------------------------------------------------------------------------------
    escreveEstadoFinalJogo(&jogo);
    escreveFinalTabuleiro(&jogo);

//apenas para mostrar o resultado no arquivo teste antes de fechar o programa
    int a;
    printf("Digite o valor de a:");
    scanf("%d",&a);

return 0;
}