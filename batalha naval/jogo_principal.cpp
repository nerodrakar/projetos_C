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
                cout << "Jogo Iniciado.";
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