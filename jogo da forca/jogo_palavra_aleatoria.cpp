#include <iostream>
#include <string>
#include <locale.h>
#include <time.h>

using namespace std;

void limpaTela(){
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

string retorna_palavra_aleatoria(){
    // Vetor com palavras disponíveis
    string palavras[3] = {"Abacaxi", "Manga", "Morango"};

    // Indicie gerado pelo intervalo: [0, 1, 2]
    int indicieAleatorio = rand() % 3;
    //cout << palavras[indicieAleatorio];

    return palavras[indicieAleatorio];
}

string retorna_palavra_mascara(string palavra, int tamanhoPalavra){
    int i = 0;
    string palavraMascara; 

    // Adiciona uma mascara para ocultar a palavra escolhida
    while(i < tamanhoPalavra) {
        palavraMascara += "_";
        i++;
    }

    return palavraMascara;

}


void jogar_sozinho(){
    string palavra = retorna_palavra_aleatoria();

    // Tamanho da palavra
    int tamanhoPalavra = palavra.size();

    string palavraMascara = retorna_palavra_mascara(palavra, tamanhoPalavra);

    cout << "A palavra secreta é: " << palavra << " Tamanho: " << tamanhoPalavra;
    cout << " Mascara: " << palavraMascara;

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
            cout << "Jogo iniciado. \n";
            jogar_sozinho();
            break;
        case 2:
            cout << "Informações do jogo. \n";
            break;
        case 3:
            cout << "Até mais.\n";
            break;    
        }
    }
}

int main(){
    setlocale(LC_ALL, ".UTF8");
    srand((unsigned)time(NULL));   // Gerador de numeros aleatórios

    menu_inicial();

    return 0;
}