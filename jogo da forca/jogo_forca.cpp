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


void exibeStatus(string palavraMascara, string letrasArriscadas, int tamanhoPalavra, int tentativasRestantes, string mensagem){
    // Exibe o status atual do jogo
    //cout << "A palavra secreta é: " << palavra << " Tamanho: " << tamanhoPalavra;
    cout << mensagem;
    cout << "\nPalavra: " << palavraMascara << " Tamanho: " << tamanhoPalavra;
    cout << "\nTentativas restantes: " << tentativasRestantes;

    // Exibe todas as letras informadas pelo jogador
    cout << "\nLetras arriscadas: ";
    for(size_t i = 0; i < letrasArriscadas.size(); i++) {
        cout << letrasArriscadas[i] << ", ";
    }
}

int jogar(int numJogadores){

    string palavra; 

    // Conferir o numero de jogadores 
    if(numJogadores == 1) {
        string palavra = retorna_palavra_aleatoria();
    } else {
        cout << "\nDigite uma palavra: ";
        cin >> palavra;
    }
    

    // Tamanho da palavra
    int tamanhoPalavra = palavra.size();

    string palavraMascara = retorna_palavra_mascara(palavra, tamanhoPalavra);

    // Variáveis Gerais
    int tentativas = 0, maximoTentativa = 5, opcao; 
    char letra;
    string letrasArriscadas, palavraArriscada;
    string mensagem = "\nJogo iniciado."; 
    bool letraJaDigitada = false, letraAcertada = false;

    // Laço para rodar o jogo enquanto tiver tentativas
    while(palavra != palavraMascara && maximoTentativa - tentativas > 0){

        exibeStatus(palavraMascara, letrasArriscadas, tamanhoPalavra, maximoTentativa - tentativas, mensagem);

        cout << "\nDigite uma letra (ou digite 1 para arriscar a palavra): ";
        cin >> letra;

        // Se digitar 1, deixa o usuário arriscar a palavra inteira
        if(letra == '1'){
            cout << "\nDigite a palavra inteira: ";
            cin >> palavraArriscada; 
            if(palavraArriscada == palavra){
                palavraMascara = palavraArriscada;
            } else {
                tentativas = maximoTentativa;
            }
        }

        // Verifica se a letra informada pelo usuário já foi digitada
        for(int i = 0; i < tentativas; i++){
            if(letrasArriscadas[i] == tolower(letra)){
                mensagem = "\nEssa letra já foi digitada!";
                letraJaDigitada = true;
            }
        }

        // Adicione no vetor somente se a letra for nova 
        if(letraJaDigitada == false){
            letrasArriscadas += tolower(letra);       
            
            // Percorre a palavra real
            for(int i = 0; i < tamanhoPalavra; i++){
                // Se a letra existir muda a palavraMascara
                if(palavra[i] == tolower(letra)){
                    // Faz a letra aparecer na mascara
                    palavraMascara[i] = palavra[i];

                    letraAcertada = true;
                } 
            }

            // Exibe mensagens de acertou/erro para o usuário 
            if(letraAcertada == false){
                mensagem = "\nVocê errou uma letra!";
            } else {
                mensagem = "\nVocê acertou uma letra!";
            }

            // Conta o numero de tentativas realizadas 
            tentativas++;
            }

            // Reiniciar axiliares 
            letraJaDigitada = false;
            letraAcertada = false;
    }

    if(palavra == palavraMascara){
        limpaTela();
        cout << "\nParabéns, você venceu!!";
        cout << "\nDeseja reiniciar(1 - sim, 2 - não)? ";
        cin >> opcao;
        if(opcao == 1){
            return opcao;
        } else{
            cout << "\nAté mais.";
        }
    } else {
        limpaTela();
        cout << "\nPerdeu!!";
        cout << "\nDeseja reiniciar(1 - sim, 2 - não)? ";
        cin >> opcao;

        return opcao;
    }
}

void menu_inicial(){
    // Opção escolhida pelo usuário
    int opcao = 0;

    // Enquanto o jogador não digita uma opção válida mostra o menu novamente
    while(opcao < 1 || opcao > 3){

        cout << "Bem vindo ao jogo";
        cout << "\n1 - Jogar Sozinho";
        cout << "\n2 - Jogar em Dupla";
        cout << "\n3 - Sobre";
        cout << "\n4 - Sair";
        cout << "\nEscolha uma opção e tecle ENTER: ";
        
        cin >> opcao;

        // Faz uma operação de acordo com a opção escolhida
        switch (opcao)
        {
        case 1:
            // Inicia o jogo
            if(jogar(1) == 1){
                menu_inicial();
            }
            break;

        case 2:
            // Inicia o jogo
            if(jogar(2) == 1){
                menu_inicial();
            }
            break;

        case 3:
            limpaTela();
            cout << "Joguinho desenvolvido em C++, por Nerodrakar em 2026";
            cout << "\n1 - Voltar";
            cout << "\n2 - Sair";
            cout << "\nEscolha uma opção e tecle ENTER: ";

            cin >> opcao;

            if(opcao == 1){
                menu_inicial();
            } else{
                break;
            }

        case 4:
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