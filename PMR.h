#ifndef PMR_H
#define PMR_H

#include "leitor-instancias/Leitor.h"
#include <ilcplex/ilocplex.h>
#include <ilcplex/cplex.h>

class PMR{
public:
    vector<vector<bool>> mochilas;

    PMR(Data &data);

    void Resolvedor(Data &data);
};

#endif