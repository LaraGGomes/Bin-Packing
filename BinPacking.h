#ifndef BIN_PACKING_H
#define BIN_PACKING_H

#include "leitor-instancias/Leitor.h"
#include <ilcplex/ilocplex.h>
#include <ilcplex/cplex.h>

const double C = 1e6;

class BinPacking{
public:
    vector<vector<bool>> mochilas;

    BinPacking(Data &);

    double Resolvedor(Data &);

private: 
    double PMR(Data &, vector<int> &);
    double SP(Data &, vector<int> &);
};

#endif