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

    IloNumVarArray x(env, mochilas.size(), 0.0, IloInfinity);    // variáveis Xi pra representar o uso da mochila i

    // restrições
    IloRangeArray restricoes(env);

    for(int i = 0; i < data.n; i++) {
        IloExpr restricao(env);

        for(int m = 0; m < mochilas.size(); m++) {
            restricao += x[m]*mochilas[m][i];
        }

        restricoes.add(restricao == 1);     // Σ (x[m] * mochilas[m][i]) = 1

        cout << "Restricao " << i << ": " << restricao << " = 1\n";
        restricao.end();
    }

    model.add(restricoes);

    IloExpr somatorio = IloSum(x);
    
    // função objetivo
    model.add(IloMinimize(env, somatorio));
    
    somatorio.end();

    // resolver e pegar o dual
    IloCplex cplex(env);

    cplex.extract(model);
    if (!cplex.solve()) {
        cout << "Deu problema no resolvedor.\n";
        exit(1);
    }

    cout << "Sucesso no resolvedor!\n";

    IloNumArray duais(env);
    cplex.getDuals(duais, restricoes);

    for(IloInt i = 0; i < duais.getSize(); i++) {
        cout << "Dual da retricao " << i << ": " << duais[i] << endl;
    }

    restricoes.end();
    duais.end();

    double val = cplex.getObjValue();
    cout << "Val: " << val << endl;

    cplex.clear();
    env.end();

}