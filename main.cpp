#include "leitor-instancias/Leitor.h"
#include "PMR.h"

int main(int argc, char ** argv) {
    auto data = Data(argc, argv[1]);
    data.read();

    PMR p(data);

    cout << "load sucesso\n";
    for (int i = 0; i < p.mochilas.size(); i++) {
        cout << "mochila " << i << ": ";
        for(auto x : p.mochilas[i]) cout << x << ' ';
        cout << endl;
    }

    p.Resolvedor(data);

    return 0;
}