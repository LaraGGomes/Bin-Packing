#include "BinPacking.h"
#include "combo.c"

BinPacking::BinPacking(Data &data) {
    int n = data.n;
    mochilas.resize(n);

    for(int i = 0; i < n; i++) {
        vector<bool> m(n, false);

        m[i] = true;
        mochilas[i] = m;
    }
}

double BinPacking::PMR(Data &data, vector<int> &duals) {
    IloEnv env;
    IloModel model(env);

    IloNumVarArray x(env, mochilas.size(), 0, IloInfinity);    // variáveis Xi pra representar o uso da mochila i

    // restrições
    IloRangeArray restricoes(env);

    for(int i = 0; i < data.n; i++) {
        IloExpr restricao(env);

        // da pra otimizar pulando as primeiras n-1 mochilas creio eu
        for(int m = 0; m < mochilas.size(); m++) {
            restricao += x[m]*mochilas[m][i];
        }

        restricoes.add(restricao == 1);     // Σ (x[m] * mochilas[m][i]) = 1

        // cout << "Restricao " << i << ": " << restricao << " = 1\n";
        restricao.end();
    }
    cout << endl;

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

    // cout << "Sucesso no resolvedor!\n";

    IloNumArray duais(env);
    cplex.getDuals(duais, restricoes);

    for(IloInt i = 0; i < duais.getSize(); i++) {
        // cout << "Dual " << i << ": " << duais[i];

        duals[i] = static_cast<int>(C*duais[i]);
        
        // cout << " -> " << duals[i] << endl;
    }

    restricoes.end();
    duais.end();

    double val = cplex.getObjValue();
    cout << "Val: " << val << endl << endl;

    // cout << "Resposta: ";
    // for(int i = 0; i < mochilas.size(); i++) {
    //     cout << cplex.getValue(x[i]) << ' ';
    // }
    // cout << endl;

    cplex.clear();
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
    for(int i = 0; i < data.n; i++) {
        if (duals[i] <= 0) continue;
        item x = {duals[i], data.itens[i], 0, i};

        itens.push_back(x);
        // cout << "combo " << i << ": " << x.p << ' ' << x.w << endl;
    }

    if(itens.empty()) return 0.0;

    // c = data.k       lb = 0      up = 0      def = true      rlx = false
    stype res = combo(&itens[0], &itens[itens.size() - 1], data.k, 0, 0, true, false);
    
    // cout << res;

    double retorno = static_cast<double>(res) / C;
    
    // cout << " -> " << retorno << endl;

    if(retorno > 1.0) {
        vector<bool> m(data.n, false);
        for(auto &it : itens) {
            if(it.x) m[it.index] = true;
        }
        
        // cout << "nova mochila: ";
        // for(auto x : m) cout << x << ' ';
        // cout << endl;

        mochilas.push_back(m);
    }

    return retorno;
}

double BinPacking::Resolvedor(Data &data) {
    /*
        Resolver o subproblema, obter a nova coluna gerada e adicionar nas mochilas 
            min 1 - D1 - D2 - D3 - D4 : D -> dual
        Se o resultado < 0, não é ótimo ainda
    
        Loopa chamando PMR e resolvendo o SP até tem >= 0, então resolve o PMR uma última 
        vez e retorna a quantidade de mochilas utilizadas
    */
    
    vector<int> duals(data.n);

    PMR(data, duals);

    // cout << "Os duals aqui : ";
    // for(auto x : duals) cout << x << ' ';
    // cout << endl;

    double res = 1.0 - SP(data, duals);
    
    while(res < 0) {
        PMR(data, duals);

        res = 1 - SP(data, duals);
        // cout << "res: " << res << endl;
    }

    // Saiu do loop, então não tem como melhorar a solução
    // cout << "fim!\n";
    // cout << "res: " << res << endl;

    return PMR(data, duals);

}