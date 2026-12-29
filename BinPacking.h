#ifndef BIN_PACKING_H
#define BIN_PACKING_H

#include "leitor-instancias/Leitor.h"
#include <ilcplex/ilocplex.h>
#include <ilcplex/cplex.h>

const double C = 1e6;

class BinPacking{
public:
    int n;
    BinPacking(Data &);

    double knapsack(Data &, vector<int> &);
    double Resolvedor(Data &);

private: 
    IloObjective obj;
    IloRangeArray restricoes;
    IloNumVarArray x;

    double SP(Data &, vector<int> &);
};

#endif