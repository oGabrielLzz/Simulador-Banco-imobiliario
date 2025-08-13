#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TadJogo.h"
#include "TadLocalidade.h"
#include "TadJogador.h"
#include <time.h>
/*
Para meio de correção se for usados outros arquvios diferente do dado , mudar o nome do arquivo na função abaixo
preencheTabuleiro e na seguinte adicionaJogadores. O programa fará o restante
*/
//---------------------------------------------------------------------------------------
 void preencheTabuleiro(ListaTabuleiro *tabuleiro) {
    inicializaTabuleiro(tabuleiro);

    FILE *file = fopen("localidades.txt", "r");
    if (file == NULL) {
        printf("Erro ao abrir o arquivo localidades.txt\n");
        exit(EXIT_FAILURE);
    }
    int numCasas;

    fscanf(file, "%d", &numCasas);
    char linha[256];
    fgets(linha, sizeof(linha), file);


    
    Localidade inicio;
    inicializaLocalidade(&inicio, "Inicio", "", "", 0, 0, 'L');
    insereLocalidade(tabuleiro, inicio);

    for (int i = 0; i < numCasas && fgets(linha, sizeof(linha), file); i++){
        char endereco[100];
        char cor[20];
        char nomeDono[50] = "";
        char tipoDaConstrucao = 'L'; // Inicializando como tipo inicial e sem dono
        int custoDaCompra;
        int valorDeAluguel;

        sscanf(linha, "%[^;];%[^;];%d;%d", endereco, cor, &custoDaCompra, &valorDeAluguel);//formatação para nao ocorrer erros com string

        Localidade localidade;
        inicializaLocalidade(&localidade, endereco, cor, nomeDono, custoDaCompra, valorDeAluguel, tipoDaConstrucao);
        insereLocalidade(tabuleiro, localidade);
    }

    fclose(file);
} 
//---------------------------------------------------------------------------------------

void adicionaJogadores(Jogador jogadores[], int *numJogadores) {
    FILE *file = fopen("jogadores.txt", "r");
    if (file == NULL) {
        printf("Erro ao abrir o arquivo jogadores.txt\n");
        exit(EXIT_FAILURE);
    }
    
    
    fscanf(file, "%d", numJogadores);

    char linha[100];
    fgets(linha, sizeof(linha), file);

    for (int i = 0; i < *numJogadores; i++) {
        char linha[100];
        char nome[50];
        int saldoInicial, numero;

        if (fgets(linha, sizeof(linha), file) != NULL) {
            sscanf(linha, "%[^;];%d;%d", nome, &saldoInicial, &numero);
            inicializaJogador(&jogadores[i], nome, saldoInicial, numero);
            jogadores[i].posicaoTabuleiro = 0;
        }
    }

    fclose(file);
}
//---------------------------------------------------------------------------------------

void inicializaJogo(Jogo *jogo, ListaTabuleiro tabuleiro, Jogador jogadores[], int numJogadores){
    printf("Inicializando jogo...\n");
    jogo->tabuleiro = tabuleiro;
    jogo->num_jogadores = numJogadores;
    jogo->jogador_atual = 0;
    for (int i = 0; i < numJogadores; i++) {
        jogo->jogadores[i] = jogadores[i];
    }
}
//---------------------------------------------------------------------------------------
int rolaDados(){
   
    int dado1 = rand() % 6 + 1;
    int dado2 = rand() % 6 + 1;
    return dado1 + dado2;
}
//---------------------------------------------------------------------------------------

void movimentaJogador(Jogo *jogo,int somaDados){
    Jogador *jogador = &jogo->jogadores[jogo->jogador_atual];
    int posicaoAnterior = jogador->posicaoTabuleiro;//salvando a posicao anterior para verificar se ja passou pelo inicio

    jogador->posicaoTabuleiro = (jogador->posicaoTabuleiro + somaDados) % jogo->tabuleiro.tamanho;
    Apontador *novaLocalidade = avancaCasas(jogo->tabuleiro.primeiro, jogador->posicaoTabuleiro);

    // Verifica se passou pela casa de início
    if (jogador->posicaoTabuleiro < posicaoAnterior && jogador->posicaoTabuleiro != 0){
        printf("Voce ganhou %d de bonus por passar no inicio\n", BONUS_PASSA_INICIO);
        jogador->saldo += BONUS_PASSA_INICIO;
    }

    // Se parou exatamente na casa de início
    if (jogador->posicaoTabuleiro == 0){
        printf("Voce ganhou %d de bonus por parar na casa inicio\n", BONUS_CASA_INICIO);
        jogador->saldo += BONUS_CASA_INICIO;
    }
}

//------------------------------------------------------------------------------------------------
void compraPropriedade(Jogo *jogo){

    Jogador *jogador_atual = &jogo->jogadores[jogo->jogador_atual];
    Apontador *localidade_atual = avancaCasas(jogo->tabuleiro.primeiro, jogador_atual->posicaoTabuleiro);
    
    printf("Saldo de %s antes da compra: %d\n", jogador_atual->nome, jogador_atual->saldo);

    if (localidade_atual->localidade.numeroDono == 0) {  // 0 significa sem dono
        if (jogador_atual->saldo >= localidade_atual->localidade.custoDaCompra) {
            jogador_atual->saldo -= localidade_atual->localidade.custoDaCompra;
            strcpy(localidade_atual->localidade.nomeDono, jogador_atual->nome);
            localidade_atual->localidade.numeroDono = jogador_atual->numero;
            localidade_atual->localidade.tipoDaConstrucao = 'L'; // dando tipo da construção nível 1
            
            
            printf("%s comprou a propriedade %s por %d.\n", jogador_atual->nome, localidade_atual->localidade.endereco, localidade_atual->localidade.custoDaCompra);
            printf("Saldo de %s depois da compra: %d\n", jogador_atual->nome, jogador_atual->saldo);
        } else {
            printf("%s não tem saldo suficiente para comprar a propriedade %s.\n", jogador_atual->nome, localidade_atual->localidade.endereco);
        }
    } else {
        // propriedade tem dono
        printf("A propriedade %s já pertence a outro jogador.\n", localidade_atual->localidade.endereco);
    }
  
}

//---------------------------------------------------------------------------------------------------
void verificaFalencia(Jogo *jogo, int indiceJogador){
    Jogador *jogador = &jogo->jogadores[indiceJogador];
    Apontador *localidade_atual = avancaCasas(jogo->tabuleiro.primeiro, jogador->posicaoTabuleiro);

    // Verificar se o jogador está falido
    if(jogador->saldo < 0 || jogador->saldo < localidade_atual->localidade.valorDeAluguel){
        printf("Jogador %s está falido e será removido do jogo e suas propriedades liberadas.\n", jogador->nome);
        
        // Liberar propriedades do jogador
        Apontador *localidade = jogo->tabuleiro.primeiro;
        for(int i = 0; i < jogo->tabuleiro.tamanho; i++){
            if(localidade->localidade.numeroDono == jogador->numero){
                localidade->localidade.numeroDono = 0;
            }
            localidade = avancaCasas(localidade, 1); // Avançar para a próxima casa
        }
        
        // Remover jogador do jogo
        for(int i = indiceJogador; i < jogo->num_jogadores - 1; i++){
            jogo->jogadores[i] = jogo->jogadores[i + 1];
        }
        jogo->num_jogadores--;
    }
}

//---------------------------------------------------------------------------------------------------
 
 /*
tipo de construção
l -> localidade normal
c -> casa
h -> hotel
*/
void constroiCasaHotel(Jogador *jogador, Localidade *localidade, int custoConstrucao, char tipoConstrucao){
    
    if (localidade->numeroDono == jogador->numero && jogador->saldo >= custoConstrucao){
        jogador->saldo -= custoConstrucao;

        if (tipoConstrucao == 'L') { // Construir Casa
            localidade->tipoDaConstrucao = 'C';
            localidade->valorDeAluguel = localidade->valorDeAluguel * 5;
        } else if (tipoConstrucao == 'C') { // Construir Hotel
            localidade->tipoDaConstrucao = 'H';
            localidade->valorDeAluguel = localidade->valorDeAluguel * 10;
        }
    }
}
//---------------------------------------------------------------------------------------------------- 
    void pagaAluguel(Jogo *jogo){
    Jogador *jogador_atual = &jogo->jogadores[jogo->jogador_atual];
    Apontador *localidade_atual = avancaCasas(jogo->tabuleiro.primeiro, jogador_atual->posicaoTabuleiro);
    
    if (localidade_atual->localidade.numeroDono != 0 && localidade_atual->localidade.numeroDono != jogador_atual->numero){
        Jogador *proprietario = &jogo->jogadores[localidade_atual->localidade.numeroDono - 1];
        int valor_aluguel = localidade_atual->localidade.valorDeAluguel;


        // Retirando valor do aluguel do jogador atual
        if (jogador_atual->saldo >= valor_aluguel) {
            jogador_atual->saldo -= valor_aluguel;
            proprietario->saldo += valor_aluguel;
            printf("Jogador %s pagou %d de aluguel para o jogador %s\n", jogador_atual->nome, valor_aluguel, proprietario->nome);
        } else{
            printf("Jogador %s não tem fundos suficientes para pagar %d de aluguel ao jogador %s\n", jogador_atual->nome, valor_aluguel, proprietario->nome);
            verificaFalencia(jogo, jogo->jogador_atual);
        }
    } else{
        // Localidade sem dono ou do próprio jogador
        printf("A propriedade %s não tem dono ou é do próprio jogador.\n", localidade_atual->localidade.endereco);
    }
}

//------------------------------------------------------------------------------
void proximaRodada(Jogo *jogo){
    jogo->jogador_atual = (jogo->jogador_atual + 1) % jogo->num_jogadores;

    // Verificar se resta apenas um jogador não falido
    int jogadoresNaoFalidos = 0;
    for (int i = 0; i < jogo->num_jogadores; i++){
        if (jogo->jogadores[i].saldo >= 0){
            jogadoresNaoFalidos++;
        }
    }

    if (jogadoresNaoFalidos <= 1){
        printf("Temos um vencedor!\n");
        // Lógica para determinar o vencedor
        // Pode ser apenas imprimir o nome do jogador vencedor
        for (int i = 0; i < jogo->num_jogadores; i++){
            if (jogo->jogadores[i].saldo >= 0){
                printf("O vencedor é: %s\n", jogo->jogadores[i].nome);
            }
        }
        exit(0); // Termina o jogo
    }
}

//------------------------------------------------------------------------------
void imprimeEstadoJogo(Jogo *jogo){
    printf("Estado Atual do Jogo:\n");
    for (int i = 0; i < jogo->num_jogadores; i++){
        Jogador *jogador = &jogo->jogadores[i];
        printf("Jogador %d: %s, Saldo: %d, Posição: %d\n", jogador->numero, jogador->nome, jogador->saldo, jogador->posicaoTabuleiro);
         printf("Propriedades: ");
        
        Apontador *atual = jogo->tabuleiro.primeiro;
        for(int j = 0; j <= jogo->tabuleiro.tamanho; j++){
            if (atual->localidade.numeroDono == jogador->numero){
                printf("%s, ", atual->localidade.endereco);
            }
            atual = avancaCasas(atual, 1); // Avançar para a próxima casa
        }
        
        printf("\n");
    }

    printf("Estado das Localidades:\n");

    // Imprimir o estado das localidades
     Apontador *atual = jogo->tabuleiro.primeiro;
     for(int i = 0; i <= jogo->tabuleiro.tamanho - 1; i++){// -1 pra nao printar o inicio 2 vezes , no caso mais vezes que o necessario
        Localidade *localidade = &atual->localidade;
        char *donoNome = localidade->numeroDono > 0 ? jogo->jogadores[localidade->numeroDono - 1].nome : "Nenhum";
        printf("%d -> Localidade: %s, Aluguel: %d, Dono: %s\n", i, localidade->endereco, localidade->valorDeAluguel, donoNome);
        
        atual = avancaCasas(atual, 1); // Avançar para a próxima casa
     }
     printf("0 -> Inicio");
}  

//----------------------------------------------------------------------------
void encontrarVencedores(Jogo *jogo, int *vencedores, int *numVencedores){
    int maxSaldo = -1;
    *numVencedores = 0;//usando ponteiro para salvar o indice na posicao certa e nao perder o valor
    
    for (int i = 0; i < jogo->num_jogadores; i++){
        if (jogo->jogadores[i].saldo > maxSaldo){
            maxSaldo = jogo->jogadores[i].saldo;
            *numVencedores = 1;
            vencedores[0] = i;//salvando o indice
        }else if (jogo->jogadores[i].saldo == maxSaldo){
            vencedores[(*numVencedores)++] = i;
        }
    }
}
//---------------------------------------------------------------------------
void escreveEstadoFinalJogo(Jogo *jogo) {
    FILE *file = fopen("fim_de_jogo.txt", "w");
    if (file == NULL) {
        printf("Erro ao abrir o arquivo fim_de_jogo.txt\n");
        return;
    }

    fprintf(file, "Jogador;Saldo;Propriedades\n");

    int vencedores[jogo->num_jogadores];
    int numVencedores;
    encontrarVencedores(jogo, vencedores, &numVencedores);

    for (int v = 0; v < numVencedores; v++) {//for que imprime os jogadores que venceram 
        Jogador *jogador = &jogo->jogadores[vencedores[v]];
        fprintf(file, "*%s;%d;", jogador->nome, jogador->saldo);
        
        Apontador *atual = jogo->tabuleiro.primeiro;
        int primeiro = 1;

        do {
            if (atual->localidade.numeroDono == jogador->numero) {
                if (!primeiro) {
                    fprintf(file, ",");
                }
                fprintf(file, "%s", atual->localidade.endereco);
                primeiro = 0;
            }
            atual = atual->prox;
        } while (atual != jogo->tabuleiro.primeiro);

        fprintf(file, "\n");
    }

    for (int i = 0; i < jogo->num_jogadores; i++){//for para os jogadores que perderam a partida
        int ganhador = 0;
        for (int v = 0; v < numVencedores; v++){
            if (i == vencedores[v]) {
                ganhador = 1;
                break;
            }
        }
        if (!ganhador){ 
            Jogador *jogador = &jogo->jogadores[i];
            fprintf(file, "%s;%d;", jogador->nome, jogador->saldo);
            Apontador *atual = jogo->tabuleiro.primeiro;
            int primeiro = 1;

            do {
                if (atual->localidade.numeroDono == jogador->numero){
                    if (!primeiro) {
                        fprintf(file, ",");
                    }
                    fprintf(file, "%s", atual->localidade.endereco);
                    primeiro = 0;
                }
                atual = atual->prox;
            } while (atual != jogo->tabuleiro.primeiro);

            fprintf(file, "\n");
        }
    }
    printf("Arquivo de Jogadores escrito.\n");
    fclose(file);
}
//--------------------------------------------------------------------------------------
void escreveFinalTabuleiro(Jogo *jogo){
    FILE *arquivo = fopen("tabuleiro_final.txt", "w");
    if (arquivo == NULL){
        printf("Erro ao criar o arquivo tabuleiro_final.txt\n");
        return;
    }

    fprintf(arquivo, "Tabuleiro Final\n");
    fprintf(arquivo, "Inicio");

    Apontador *atual = jogo->tabuleiro.primeiro->prox;
    Apontador *inicio = jogo->tabuleiro.primeiro; // Guardar o início para detectar o loop

    do {
        Localidade *localidade = &atual->localidade;

        if(localidade->tipoDaConstrucao == 'L'){
            fprintf(arquivo, " -> %s", localidade->endereco);
        
        }else if (localidade->tipoDaConstrucao == 'C'){
            fprintf(arquivo, " -> %s [#] ", localidade->endereco);
            
        } else if (localidade->tipoDaConstrucao == 'H'){
            fprintf(arquivo, " -> %s [@] ", localidade->endereco);
        }
        
        atual = atual->prox; // Avançar para a próxima casa
    } while (atual != inicio); // Verificar se voltou ao início

    fprintf(arquivo, " -> Inicio\n");
    printf("Arquivo tabuleiro escrito.\n");
    fclose(arquivo);
}