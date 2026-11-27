#ifndef BIN_PACKING_H
#define BIN_PACKING_H

#include "leitor-instancias/Leitor.h"
#include <ilcplex/ilocplex.h>
#include <ilcplex/cplex.h>

class BinPacking{
public:
    vector<vector<bool>> mochilas;

    BinPacking(Data &);

    int Resolvedor(Data &);

private: 
    int BinPacking::PMR(Data &, vector<int> &);
    int SP(Data &, vector<int> &, int &);
};

#endif