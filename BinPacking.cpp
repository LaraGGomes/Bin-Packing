#include "BinPacking.h"
#include "combo.c"

BinPacking::BinPacking(Data &data) { n = data.n; }

// modelo pra resolver o problema da mochila sem o combo 
double BinPacking::knapsack(Data &data, vector<int> &duals) {
    /*
    n itens - cada um com peso e valor
    capacidade k da mochila
    objetivo: maior soma dos valores dos itens que cabem na capacidade
    */

    IloEnv env;
    IloModel model(env);

    IloBoolVarArray var(env, n); // variáveis binárias de itens nas mochilas

    // função obj e restrições
    IloExpr valorTotal(env);
    IloExpr pesoTotal(env);

    for(int i = 0; i < n; i++) {
        if(duals[i] > 0) valorTotal += (var[i] * duals[i]);
        pesoTotal += (var[i] * data.itens[i]);
    }

    model.add(IloMaximize(env, valorTotal));        // obj
    model.add(IloRange(env, 0, pesoTotal, data.k)); // restrição - somatório dos pesos dos itens na mochila >= 0 e <= k

    valorTotal.end();
    pesoTotal.end();

    IloCplex cplex(model);

    if (!cplex.solve()) {
        cout << "Deu problema no resolvedor.\n";
        exit(1);
    }

    double val = static_cast<double>(cplex.getObjValue()) / C;

    if(val > 1.0) {
        IloNumColumn col = obj(1.0);
        for(int i = 0; i < n; i++) {
            if (cplex.getValue(var[i]) > 0.5) {
                col += restricoes[i](1.0);
            }
        }

        x.add(IloNumVar(col, 0, IloInfinity));

        col.end();
    }

    env.end();

    return val;
}

double BinPacking::SP(Data &data, vector<int> &duals) {
    /*
    Chamar função combo() pra resolver o subproblema com:

    combo(item *f, item *l, stype c, stype lb, stype ub, boolean def, boolean relx)
        f,l : first, last item                                               
        c   : capacity of knapsack                                              - k
        lb  : lower bound. Solution vector is only updated if better z found 
        ub  : upper bound. When upper bound is reached terminate immediately 
        def : should solution vector be defined or just find objective value    - 1
        relx: relaxed problem is solved (no more relaxations will be made)                    
    */

    /*
    struct item:
        p - preço (dual)
        w - peso
        x - bool da solução
        index - no vetor de itens
    */
    vector<item> itens;
    for(int i = 0; i < n; i++) {
        if (duals[i] <= 0) continue;
        item x = {duals[i], data.itens[i], 0, i};

        itens.push_back(x);
        // cout << "combo " << i << ": " << x.p << ' ' << x.w << endl;
    }

    if(itens.empty()) return 0.0;

    // c = data.k       lb = 0      up = 0      def = true      rlx = false
    stype res = combo(&itens[0], &itens[itens.size() - 1], data.k, 0, 0, true, false);

    double retorno = static_cast<double>(res) / C;

    if(retorno > 1.0) {
        IloNumColumn col = obj(1.0);
        for(auto &it : itens) {
            if (it.x) {
                col += restricoes[it.index](1.0);
            }
        }

        x.add(IloNumVar(col, 0, IloInfinity));

        col.end();
    }

    return retorno;
}

double BinPacking::Resolvedor(Data &data) {
    // PMR !!!

    IloEnv env;
    IloModel model(env);

    // restrições
    restricoes = IloRangeArray(env, n);

    for(int i = 0; i < n; i++) {
        restricoes[i] = IloRange(env, 1, 1);     // Σ (x[m] * mochilas[m][i]) = 1
    }

    model.add(restricoes);
    
    // função objetivo
    obj = IloMinimize(env);    // obj minimizar
    model.add(obj);

    // variáveis (colunas)
    x = (env);

    for(int i = 0; i < n; i++) {
        // adicionar as primeiras variáveis (mochilas com 1 elemento)

        IloNumColumn col = obj(1.0);    // custo na função obj
        col += restricoes[i](1.0);      // na restrição i, tem coeficiente 1 (tem o item i na mochila)

        x.add(IloNumVar(col, 0, IloInfinity));  // add coluna nas variáveis
        
        col.end();
    }

    /*
        Resolver o subproblema, obter a nova coluna gerada e adicionar nas mochilas 
            min 1 - D1 - D2 - D3 - D4 : D -> dual
        Se o resultado < 0, não é ótimo ainda
    
        Loopa chamando PMR e resolvendo o SP até tem >= 0, então resolve o PMR uma última 
        vez e retorna a quantidade de mochilas utilizadas
    */
    
    IloNumArray duais(env, n);
    vector<int> duals(n);
    IloCplex cplex(env);
    double val;

    if (!cplex.solve()) {
        cout << "Deu problema no resolvedor.\n";
        exit(1);
    }

    cplex.getDuals(duais, restricoes);
    for(IloInt i = 0; i < duais.getSize(); i++) {
        duals[i] = static_cast<int>(C*duais[i]);
    }

    val = cplex.getObjValue();
    double res = 1.0 - SP(data, duals);
    
    while(res < 0) {
        cplex.extract(model);
        if (!cplex.solve()) {
            cout << "Deu problema no resolvedor.\n";
            exit(1);
        }
        
        cplex.getDuals(duais, restricoes);
        for(IloInt i = 0; i < duais.getSize(); i++) {
            duals[i] = static_cast<int>(C*duais[i]);
        }
        
        val = cplex.getObjValue();
        
        res = 1 - SP(data, duals);
        cout << "res: " << res << endl;
    }
    
    // Saiu do loop, então não tem como melhorar a solução
    // cout << "fim!\n";
    // cout << "res: " << res << endl;

    restricoes.end();
    duais.end();

    cout << "Val: " << val << endl << endl;

    cplex.clear();
    env.end();

    return val;

}