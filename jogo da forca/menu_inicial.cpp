#include <iostream>
#include <string>
#include <locale.h>

using namespace std;

void limpaTela(){
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}


void menu_inicial(){
    // Opção escolhida pelo usuário
    int opcao = 0;

    // Enquanto o jogador não digita uma opção válida mostra o menu novamente
    while(opcao < 1 || opcao > 3){

        cout << "Bem vindo ao jogo";
        cout << "\n1 - Jogar";
        cout << "\n2 - Sobre";
        cout << "\n3 - Sair";
        cout << "\nEscolha uma opção e tecle ENTER: ";
        

        cin >> opcao;

        // Faz uma operação de acordo com a opção escolhida
        switch (opcao)
        {
        case 1:
            // Inicia o jogo
            cout << "Jogo iniciado.";
            break;
        case 2:
            cout << "Informações do jogo.";
            break;
        case 3:
            cout << "Até mais.";
            break;    
        }
    }
}

int main(){
    setlocale(LC_ALL, ".UTF8");

    menu_inicial();

    return 0;
}