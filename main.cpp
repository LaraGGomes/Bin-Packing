#include "leitor-instancias/Leitor.h"

int main(int argc, char ** argv) {
    auto data = Data(argc, argv[1]);
    data.read();

    return 0;
}