#include "PMR.h"

PMR::PMR(Data &data) {
    int n = data.n;
    mochilas.resize(n);

    for(int i = 0; i < n; i++) {
        vector<bool> m(n, false);

        m[i] = true;
        mochilas[i] = m;
    }
}

void PMR::Resolvedor(Data &data) {
    IloEnv env;
    IloModel model(env);

    IloBoolVarArray x(env, mochilas.size());    // variáveis binárias Xi pra representar o uso da mochila i

    // restrições
    for(int i = 0; i < data.n; i++) {
        IloExpr restricao(env);

        for(int m = 0; m < mochilas.size(); m++) {
            restricao += x[m]*mochilas[m][i];
        }

        model.add(IloRange(env, 1,  restricao, 1)); // Σ (x[m] * mochilas[m][i]) = 1
        restricao.end();
    }

    IloExpr somatorio = IloSum(x);
    
    // função objetivo
    model.add(IloMinimize(env, somatorio));
    
    somatorio.end();

    // resolver e pegar o dual
}