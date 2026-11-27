#include "BinPacking.h"

int main(int argc, char ** argv) {
    auto data = Data(argc, argv[1]);
    data.read();

    BinPacking p(data);

    cout << "load sucesso\n";
    
    for (int i = 0; i < data.itens.size(); i++) {
        cout << "item " << i << ": " << data.itens[i] << endl;
    }
    cout << endl;

    p.Resolvedor(data);

    return 0;
}