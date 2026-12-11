#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <iostream>
#include <clocale>
#include <time.h>

using namespace std;


void limpaTela(){
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}


// Inicializando o tabuleiro do jogo de batalha naval
void inicia_tabuleiro(char tabuleiro[10][10], char mascara[10][10]){
    // Populando a matriz com água, representado como "A"
    for(int linha = 0; linha < 10; linha++){
        for(int coluna = 0; coluna < 10; coluna++){
            tabuleiro[linha][coluna] = '~';
            mascara[linha][coluna] = '*';
        }
    }
}


// Imprimindo o tabuleiro
void exibe_tabuleiro(char tabuleiro[10][10], char mascara[10][10]){
    for(int linha = 0; linha < 10; linha++){
        for(int coluna = 0; coluna < 10; coluna++){
            cout << " " << mascara[linha][coluna];
        }
        cout << "\n";
    }

    for(int linha = 0; linha < 10; linha++){
        for(int coluna = 0; coluna < 10; coluna++){
            cout << " " << tabuleiro[linha][coluna];
        }
        cout << "\n";
    }
    // 
}


// Função para posicionar barcos de forma aleatória no tabuleiro
void possiciona_barcos(char tabuleiro[10][10]){
    int quantidade = 10, quantidadePosicionada = 0;

    // Enquanto o numero de barcos não for igual a quantidade informada o loop continua
    while (quantidadePosicionada < quantidade){
        int linhaAleatoria= rand() % 10;    // Gera um numero aleatórioa de 0 a 9
        int colunaAleatoria = rand() % 10;

        if(tabuleiro[linhaAleatoria][colunaAleatoria] == '~'){
            // Posicioana os barcos aleatóriamente
            tabuleiro[linhaAleatoria][colunaAleatoria] = 'P';
            quantidadePosicionada++;    // Aumenta a quantidade de barcos posicionadas
        }       
    }
    
}


void verifica_tiro(char tabuleiro[10][10], int linhaJogada, int colunaJogada, int *pontos, string *mensagem){
        // Verifica se o jogador acertou um barco e adiciona seus pontos
        switch (tabuleiro[linhaJogada][colunaJogada]){
        case 'P':
            *pontos = *pontos + 10;    // Atualiza o ponteiro com a pontuação
            *mensagem = "Você acertou um barco pequeno! (10 pts)";
            break;
        
        case '~':
            *mensagem = "Você acertou a água!";
            break;
                   
        default:
            break;
        }
}


// Função principal do jogo
void jogo(){
    char tabuleiro[10][10], mascara[10][10];
    int linhaJogada, colunaJogada;
    int estadoDeJogo = 1;    // 1 = jogo acontecendo, 0 = fim de jogo
    int pontos = 0;
    int tentativas = 0, maxTentativas = 5;
    string mensagem = "Bem vindo ao jogo!";

    inicia_tabuleiro(tabuleiro, mascara);

    //Posiciona barcos aleatoriamente
    possiciona_barcos(tabuleiro);

    while (tentativas < maxTentativas){

        limpaTela();

        exibe_tabuleiro(tabuleiro, mascara);

        cout << "\nPontuação: " << pontos << ", Tentativas restantes: " << maxTentativas - tentativas;
        cout << "\n" << mensagem;

        cout << "\nDigite uma linha: ";
        cin >> linhaJogada;

        cout << "\nDigite uma coluna: ";
        cin >> colunaJogada;    

        // Verifica se o jogador acertou e adiciona sua pontuação
        verifica_tiro(tabuleiro, linhaJogada, colunaJogada, &pontos, &mensagem);
        
        // Revela o que está no tabuleiro
        mascara[linhaJogada][colunaJogada] = tabuleiro[linhaJogada][colunaJogada];

        // 
        tentativas++;
    }
    cout << "\nFim de jogo!";
}


void menuInicial(){
    // Opcção escolhida pelo usuário
    int opcao = 0;

    // Enquanto o jogador não digita uma opção valida o menu será mostrado novamente
    while (opcao < 1 || opcao > 3){
        limpaTela();
        cout << "Bem vindo ao Jogo.";
        cout << "\n1 - Jogar.";
        cout << "\n2 - Sobre.";
        cout << "\n3 - Sair.";
        cout << "\nEscolha uma opção e tecle ENTER: ";
        cin >> opcao;

        switch(opcao){
            case 1:
                cout << "Jogo Iniciado.\n";
                jogo();
                break;
            case 2:
                cout << "Info do Jogo";
                break;
            case 3:
                cout << "Até mais.";
                break;
        }   
    }
}


int main(){
    setlocale(LC_ALL, ".UTF8");
    srand((unsigned)time(NULL));   // Gerador de numeros aleatórios

    menuInicial();

    return 0;
}