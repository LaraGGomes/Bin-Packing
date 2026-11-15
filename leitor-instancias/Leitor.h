#ifndef LEITOR_H
#define LEITOR_H

#include <string>
#include <iostream>
#include <vector>
#include <fstream>

/*
Formato da entrada:
    quantidade de itens - n
    capacidade máxima das mochilas - k
    item 1
    item 2
    ...
    item n
*/

using namespace std;

class Data {
public:
    string nomeInstancia;
    vector<int> itens;
    int n, k;

    Data(int, char *);
    void read();
};

#endif