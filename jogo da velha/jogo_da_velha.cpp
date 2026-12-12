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

    iniciaTabuleiro(tabuleiro);    // Preenche o tabuleiro vazio
    exibeTabuleiro(tabuleiro);     // Exibe o tabuleiro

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