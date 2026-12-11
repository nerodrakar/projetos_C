char blue[] = { 0x1b, '[', '3', '4', 'm', '\0' };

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
            if(mascara[linha][coluna] == '~'){
                cout << blue << " " << mascara[linha][coluna];
            } else {
                cout << " " << mascara[linha][coluna];
            }

        }
        cout << "\n";
    }