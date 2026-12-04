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
    string palavras[3] = {"abacaxi", "manga", "morango"};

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


void exibeStatus(string palavraMascara, int tamanhoPalavra, int tentativasRestantes){
    // Exibe o status atual do jogo
    //cout << "A palavra secreta é: " << palavra << " Tamanho: " << tamanhoPalavra;
    cout << "Palavra: " << palavraMascara << " Tamanho: " << tamanhoPalavra;
    cout << "\nTentativas restantes: " << tentativasRestantes;
        
}

void jogar_sozinho(){
    string palavra = retorna_palavra_aleatoria();

    // Tamanho da palavra
    int tamanhoPalavra = palavra.size();

    string palavraMascara = retorna_palavra_mascara(palavra, tamanhoPalavra);

    // Variáveis Gerais
    int tentativas = 0, maximoTentativa = 5; 
    char letra;

    // Laço para rodar o jogo enquanto tiver tentativas
    while(palavra != palavraMascara && maximoTentativa - tentativas > 0){
        limpaTela();

        exibeStatus(palavraMascara, tamanhoPalavra, maximoTentativa - tentativas);

        cout << "\nDigite uma letra: ";
        cin >> letra;

        // Percorre a palavra real
        for(int i = 0; i < tamanhoPalavra; i++){
            // Se a letra existir muda a palavraMascara
            if(palavra[i] == letra){
                // Faz a letra aparecer na mascara
                palavraMascara[i] = palavra[i];
            }
        }

        // Conta o numero de tentativas realizadas 
        tentativas++;
    }

    if(palavra == palavraMascara){
        limpaTela();
        cout << "\nParabéns, você venceu!!";
    } else {
        limpaTela();
        cout << "\nPerdeu!!";
    }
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
            jogar_sozinho();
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
    srand((unsigned)time(NULL));   // Gerador de numeros aleatórios

    menu_inicial();

    return 0;
}