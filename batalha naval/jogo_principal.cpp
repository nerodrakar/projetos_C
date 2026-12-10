#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <iostream>
#include <clocale>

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
            tabuleiro[linha][coluna] = 'A';
            mascara[linha][coluna] = '*';
        }
    }
}


// Imprimindo o tabuleiro
void exibe_tabuleiro(char tabuleiro[10][10], char mascara[10][10]){
    for(int linha = 0; linha < 10; linha++){
        for(int coluna = 0; coluna < 10; coluna++){
            //cout << " " << tabuleiro[linha][coluna];
            cout << " " << mascara[linha][coluna];
        }
        cout << "\n";
    }

    // 
}

// Função principal do jogo
void jogo(){
    char tabuleiro[10][10], mascara[10][10];
    int linhaJogada, colunaJogada;
    int estadoDeJogo = 1;    // 1 = jogo acontecendo, 0 = fim de jogo

    inicia_tabuleiro(tabuleiro, mascara);

    while (estadoDeJogo == 1){

        limpaTela();

        exibe_tabuleiro(tabuleiro, mascara);

        cout << "\nDigite uma linha: ";
        cin >> linhaJogada;

        cout << "\nDigite uma coluna: ";
        cin >> colunaJogada;    
        
        // Revela o que está no tabuleiro
        mascara[linhaJogada][colunaJogada] = tabuleiro[linhaJogada][colunaJogada];
    }
    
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

    menuInicial();

    return 0;
}