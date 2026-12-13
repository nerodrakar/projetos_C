#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <iostream>
#include <clocale>
#include <time.h>

using namespace std;

// Definição do cabeçalho 
void menuInicial();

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
            cout << tabuleiro[linha][coluna];
            
            // Imprime o separador apenas depois das colunas 0 e 1
            if(coluna < 2){
                cout << " | ";
            }
        }
        cout << "\n";
    }
}



// Verifica a vitória de um dos jogadores: 0 - nada aconteceu, 1 - X venceu, 2 - O venceu
int confereTabuleiro(char tabuleiro[3][3]){
    // Confere as linhas
    for(int linha = 0; linha < 3; linha++){
        if(tabuleiro[linha][0] == 'X' && tabuleiro[linha][0] == tabuleiro[linha][1] && tabuleiro[linha][1] == tabuleiro[linha][2]){
            return 1;
        } else if(tabuleiro[linha][0] == 'O' && tabuleiro[linha][0] == tabuleiro[linha][1] && tabuleiro[linha][1] == tabuleiro[linha][2]){
            return 2;
        }
    }

        // Confere as colunas
    for(int coluna = 0; coluna < 3; coluna++){
        if(tabuleiro[0][coluna] == 'X' && tabuleiro[0][coluna] == tabuleiro[1][coluna] && tabuleiro[1][coluna] == tabuleiro[2][coluna]){
            return 1;
        } else if(tabuleiro[0][coluna] == 'O' && tabuleiro[0][coluna] == tabuleiro[1][coluna] && tabuleiro[1][coluna] == tabuleiro[2][coluna]){
            return 2;
        }
    }    
    
    // Confere a diagonal principal 
    if(tabuleiro[0][0] != '-' && tabuleiro[0][0] == tabuleiro[1][1] && tabuleiro[1][1] == tabuleiro[2][2]){
        if(tabuleiro[0][0] == 'X'){
            return 1;
        } else {
            return 2;
        }
    }

    // Confere a diagonal secundaria 
    if(tabuleiro[2][0] != '-' && tabuleiro[2][0] == tabuleiro[1][1] && tabuleiro[1][1] == tabuleiro[2][0]){
        if(tabuleiro[0][2] == 'X'){
            return 1;
        } else {
            return 2;
        }
    }

    return 0;
}


void exibeInstrucao(){
    cout << "\nMapa de posições:";
    cout << "\n7 | 8 | 9";
    cout << "\n4 | 5 | 6";
    cout << "\n1 | 2 | 3";
    cout << "\n";
}


void jogo(string nomeJogador1, string nomeJogador2, int pontuacaoJogador1, int pontuacaoJogador2){
    // Variáveis gerais 
    string nomeJogadorAtual;
    char tabuleiro[3][3];          // Tabuleiro do jogo
    int linhaJogada, ColunaJogada, posicaoJogada; // Posição informada pelo jogador
    int turnoJogador = 1;          // 1 - X, 2 - O
    int rodada = 0;                // Quantas vezes os jogadores já jogaram
    int estadoDeJogo = 1;
    int opcao;                     // Opção para reinicializar o jogo
    bool jogadaPermitida;  // Verifica se o jogador posicionou uma marcação no tabuleiro
    
    iniciaTabuleiro(tabuleiro);    // Preenche o tabuleiro vazio
    
    while (rodada < 9 && estadoDeJogo == 1){
        limpaTela();
        exibeTabuleiro(tabuleiro);     // Exibe o tabuleiro   
        // Exibe qual numero corresponde as posições
        
        cout << "\nRodada: " << rodada;
        cout << "\nPontuação: " << nomeJogador1 << " - " << pontuacaoJogador1 << " x " << pontuacaoJogador2 << " " << nomeJogador2;
        cout << "\n";
        
        exibeInstrucao();
        
        jogadaPermitida = false;

        // Identifica os jogadores pelo nome
        if(turnoJogador == 1){
            nomeJogadorAtual = nomeJogador1;
        } else {
            nomeJogadorAtual = nomeJogador2;         
        }
        
        // Matriz de posições possiveis 
        int posicoes[9][2] ={{2,0}, {2,1}, {2,2}, {1,0}, {1,1}, {1,2}, {0,0}, {0,1}, {0,2}};

        while (jogadaPermitida == false){
            cout << "\n" << nomeJogadorAtual << ", digite uma posição conforme o mapa acima: ";
            cin >> posicaoJogada;

            linhaJogada = posicaoJogada[posicoes-1][0];
            ColunaJogada = posicaoJogada[posicoes-1][1];

            // Verificando se a linha e coluna estão vazias 
            if(tabuleiro[linhaJogada][ColunaJogada] == '-'){
                // O jogador conseguiu posicionar uma marcação correta
                jogadaPermitida = true;

                // Posiciona os marcadores alternadamente 
                if(turnoJogador == 1){
                    tabuleiro[linhaJogada][ColunaJogada] = 'X';  
                    turnoJogador = 2;
                } else {
                    tabuleiro[linhaJogada][ColunaJogada] = 'O'; 
                    turnoJogador = 1;
                }
            }

        }
        
        // Verifica se o jogo acabou
        if(confereTabuleiro(tabuleiro) == 1){
            cout << "\n" << nomeJogador1 << " venceu!";
            pontuacaoJogador1++;
            estadoDeJogo = 0;
        } else if(confereTabuleiro(tabuleiro) == 2){
            cout << "\n" << nomeJogador2 << " venceu!";
            pontuacaoJogador2++;
            estadoDeJogo = 0;            
        }

        // Aumenta uma rodada 
        rodada++;
              
    }

    cout << " Fim de jogo.";
    cout << "\n";
    exibeTabuleiro(tabuleiro);
    cout << "\nO que deseja fazer? ";
    cout << "\n1 - Continuar jogando.";
    cout << "\n2 - Reiniciar o jogo.";
    cout << "\n3 - Sair.";
    cout << "\nEscolha uma opção e tecle ENTER: ";
    cin >> opcao;

    if(opcao == 1){
        jogo(nomeJogador1, nomeJogador2, pontuacaoJogador1, pontuacaoJogador2); 
    } else if(opcao == 2){
        menuInicial();
    }
}


void menuInicial(){
    // Opcção escolhida pelo usuário
    int opcao = 0;
    string nomeJogador1, nomeJogador2;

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
                cout << "Digite o nome do Jogador 1: ";
                cin >> nomeJogador1;

                cout << "Digite o nome do Jogador 2: ";
                cin >> nomeJogador2;

                jogo(nomeJogador1, nomeJogador2, 0, 0);          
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