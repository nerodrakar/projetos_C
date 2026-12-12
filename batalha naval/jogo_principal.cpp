#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <iostream>
#include <clocale>
#include <time.h>

using namespace std;

// Cabeçalho de funções
void menuInicial();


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
void exibe_tabuleiro(char tabuleiro[10][10], char mascara[10][10], bool mostraGabarito){
    
    char blue[] = { 0x1b, '[', '3', '4', 'm', '\0' };
    char green[] = { 0x1b, '[', '3', '2', 'm', '\0' };
    char normal[] = { 0x1b, '[', '0', 'm', '\0' };

    // Mapa indicador de colunas
    for(int i = 0; i < 10; i++){
        if(i == 0){
            cout << "    ";       
        }
        cout << " " << i;  
    }

    cout << '\n';

    for(int linha = 0; linha < 10; linha++){
        cout << linha << " - ";
        for(int coluna = 0; coluna < 10; coluna++){
            switch (mascara[linha][coluna]){
            case '~':
                cout << blue << " " << mascara[linha][coluna] << normal;
                break;
            case 'P':
                cout << green << " " << mascara[linha][coluna] << normal;
                break;
            default:
                cout << " " << mascara[linha][coluna];
                break;
            }
        }
        cout << "\n";
    }

    if (mostraGabarito == true){
        for(int linha = 0; linha < 10; linha++){
            for(int coluna = 0; coluna < 10; coluna++){
                cout << " " << tabuleiro[linha][coluna];
            }
            cout << "\n";
    }
    }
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
void jogo(string nomeJogador){
    char tabuleiro[10][10], mascara[10][10];
    int linhaJogada = -1, colunaJogada = -1;
    int estadoDeJogo = 1;    // 1 = jogo acontecendo, 0 = fim de jogo
    int pontos = 0;
    int tentativas = 0, maxTentativas = 5;
    int opcao;    // Opção de fim de jogo
    bool mostraGabarito = false;
    string mensagem = "Bem vindo ao jogo!";

    inicia_tabuleiro(tabuleiro, mascara);

    //Posiciona barcos aleatoriamente
    possiciona_barcos(tabuleiro);

    while (tentativas < maxTentativas){

        limpaTela();

        exibe_tabuleiro(tabuleiro, mascara, mostraGabarito);

        cout << "\nPontuação: " << pontos << ", Tentativas restantes: " << maxTentativas - tentativas;
        cout << "\n" << mensagem;

        // Verificação de dados 
        while ((linhaJogada < 0 || colunaJogada < 0) || (linhaJogada > 9 || colunaJogada > 9)){
            cout << "\n" << nomeJogador << ", digite uma linha: ";
            cin >> linhaJogada;

            cout << "\n" << nomeJogador << ", digite uma coluna: ";
            cin >> colunaJogada;  
        }
         

        // Verifica se o jogador acertou e adiciona sua pontuação
        verifica_tiro(tabuleiro, linhaJogada, colunaJogada, &pontos, &mensagem);
        
        // Revela o que está no tabuleiro
        mascara[linhaJogada][colunaJogada] = tabuleiro[linhaJogada][colunaJogada];

        // 
        tentativas++;
    }
    cout << "\nFim de jogo!";
    cout << "\n1 - Tentar de novo.";
    cout << "\n2 - Ir para o menu.";
    cout << "\n3 - Sair.";
    cout << "\nEscolha uma opção e tecle ENTER: ";
    cin >> opcao;

    switch (opcao){
    case 1:
        jogo(nomeJogador);
        break;
    case 2:
        menuInicial();
        break;    
    default:
        break;
    }
}


void menuInicial(){
    // Opcção escolhida pelo usuário
    int opcao = 0;
    string nomeJogador;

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
                cout << "Qual o seu nome? ";
                cin >> nomeJogador;                
                jogo(nomeJogador);
                break;
            case 2:
                cout << "Info do Jogo";
                cout << "Jogo criado por Nerodrakar em 08/12/26";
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