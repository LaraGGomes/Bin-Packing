#include "Leitor.h"

Data::Data(int quantParam, char * instancia) {
    if(quantParam < 2) {
        cout << "Faltam parametros\n";
        cout << "./programa [instancia]\n";
        exit(1);
    }
    
    if(quantParam > 2) {
        cout << "Muitos parametros\n";
        cout << "./programa [instancia]\n";
        exit(1);
    }

    nomeInstancia = instancia;
}

void Data::read() {
    ifstream file(nomeInstancia, ios::in);

    if(!file) {
        cout << "Arquivo nao encontrado" << endl;
        exit(1);
    }

    file >> n;
    file >> k;

    itens.resize(n);

    for(int i = 0; i < n; i++) {
        file >> itens[i];
    }
}