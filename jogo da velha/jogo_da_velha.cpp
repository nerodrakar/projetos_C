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

void iniciaTabuleiro(char tabuleiro[3][3]){
    // Populando a matriz do tabuleiro 
    for(int linha = 0; linha < 3; linha++){
        for(int coluna = 0; coluna < 3; coluna++){
            tabuleiro[linha][coluna] = '-';    // Coloca o caractere em todas as posições da matriz
        }
    }
}


void exibeTabuleiro(char tabuleiro[3][3]){
    cout << "\n";
    // Imprimindo a matriz do tabuleiro 
    for(int linha = 0; linha < 3; linha++){
        for(int coluna = 0; coluna < 3; coluna++){
            cout << tabuleiro[linha][coluna] << " ";
        }
        cout << "\n";
    }
}


void jogo(){
    // Variáveis gerais 
    char tabuleiro[3][3];    // Tabuleiro do jogo
    int linhaJogada, ColunaJogada; // Posição informada pelo jogador
    int turnoJogador = 1;          // 1 - X, 2 - O
    int rodada = 0;                // Quantas vezes os jogadores já jogaram
    int estadoDeJogo = 1;
    iniciaTabuleiro(tabuleiro);    // Preenche o tabuleiro vazio


    while (rodada < 9 && estadoDeJogo == 1){
        exibeTabuleiro(tabuleiro);     // Exibe o tabuleiro   

        cout << "\nRodada: " << rodada;

        cout << "\nDigite uma linha: ";
        cin >> linhaJogada;

        cout << "\nDigite uma coluna: ";
        cin >> ColunaJogada;

        // Posiciona os marcadores alternadamente 
        if(turnoJogador == 1){
            tabuleiro[linhaJogada][ColunaJogada] = 'X';  
            turnoJogador = 2;
        } else {
            tabuleiro[linhaJogada][ColunaJogada] = 'O'; 
            turnoJogador = 1;
        }

        // Verifica a vitória de um dos jogadores 
        // Confere as linhas
        for(int linha = 0; linha < 3; linha++){
            if(tabuleiro[linha][0] == 'X' && tabuleiro[linha][0] == tabuleiro[linha][1] && tabuleiro[linha][1] == tabuleiro[linha][2]){
                estadoDeJogo = 0;
                cout << "\nJogador X venceu!";
            } else if(tabuleiro[linha][0] == 'O' && tabuleiro[linha][0] == tabuleiro[linha][1] && tabuleiro[linha][1] == tabuleiro[linha][2]){
                estadoDeJogo = 0;
                cout << "\nJogador O venceu!";
            }
        }

         // Confere as colunas
        for(int coluna = 0; coluna < 3; coluna++){
            if(tabuleiro[0][coluna] == 'X' && tabuleiro[0][coluna] == tabuleiro[1][coluna] && tabuleiro[1][coluna] == tabuleiro[2][coluna]){
                estadoDeJogo = 0;
                cout << "\nJogador X venceu!";
            } else if(tabuleiro[0][coluna] == 'O' && tabuleiro[0][coluna] == tabuleiro[1][coluna] && tabuleiro[1][coluna] == tabuleiro[2][coluna]){
                estadoDeJogo = 0;
                cout << "\nJogador O venceu!";
            }
        }       
        // Aumenta uma rodada 
        rodada++;
              
    }

    exibeTabuleiro(tabuleiro);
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
        // leitura da opção escolhida
        cin >> opcao;

        switch(opcao){
            case 1:
                cout << "Jogo Iniciado.\n"; 
                jogo();          
                break;
            case 2:
                cout << "Info do Jogo. \n";
                cout << "Jogo criado por Nerodrakar em 12/12/26";
                break;
            case 3:
                cout << "Até mais.";
                break;
        }   
    }
}


int main (){
    setlocale(LC_ALL, ".UTF8");

    menuInicial();

    return 0;
}