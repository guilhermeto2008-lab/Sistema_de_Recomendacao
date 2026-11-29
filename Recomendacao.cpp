#include "Recomendacao.h"
#include <algorithm>
#include <vector>
#include <iostream>
#include <string>
using namespace std;

bool comparaProdutos(const ranking &a, const ranking &b){
    if (a.score != b.score) {
        return a.score < b.score;
    }
    else {
        return a.produto < b.produto;  
    }
}

void aplicarVizinho(Dados *dados, int v, double s,const vector<bool> &comprou,vector<ranking> &rankingProdutos) {
    vector<bool> jaAplicou(dados->produtos.size(), false);

    for (int p : dados->produtosComprados[v]) {
        if (!comprou[p] && !jaAplicou[p]) {
            rankingProdutos[p].score *= s;
            jaAplicou[p] = true;
        }
    }
}

std::vector<int> recomendarProdutos(Dados *dados, int c, int k){
    int qntProdutos = dados->produtos.size();
    
    vector <ranking> rankingProdutos(qntProdutos);

    for (int p = 0; p < qntProdutos; p++) {
        rankingProdutos[p].produto = p;
        rankingProdutos[p].score = 1.0;
    }

    vector<bool> comprou(qntProdutos, false);

    for (int p : dados->produtosComprados[c]) {
        comprou[p] = true;
    }

    const CSR &S = dados->similaridadeCSR;

    if (!S.rowPtr.empty()) {
       
        for (int i = S.rowPtr[c]; i < S.rowPtr[c + 1]; i++) {int v = S.colIndex[i];double s = S.values[i];
            if (v == c || s >= 1) continue;
            aplicarVizinho(dados, v, s, comprou, rankingProdutos);
        }
    } else {
       
        for (int v = 0; v < (int) dados->clientes.size(); v++) {
            double s = dados->matrizSimilaridade[c][v];
            if (v == c || s >= 1) continue;
            aplicarVizinho(dados, v, s, comprou, rankingProdutos);
        }
    }

    vector <ranking> candidatos;

    for (int p = 0; p < qntProdutos; p++) {
        if (!comprou[p] && rankingProdutos[p].score < 1.0) {
            candidatos.push_back(rankingProdutos[p]);
        }
    }

    sort(candidatos.begin(), candidatos.end(), comparaProdutos);

    vector<int> resultado;

    for (int i = 0; i < k && i < candidatos.size(); i++) {
        resultado.push_back(candidatos[i].produto);
    }

    return resultado;
}

void testeRecomendacao(Dados *dados, int k, char *codigos[], int qtd) {
    for (int i = 0; i < qtd; i++) {
        string codigo = codigos[i];

        auto it = dados->mapaClientes.find(codigo);
        if (it == dados->mapaClientes.end()) {
            cout << "Cliente " << codigo << " nao encontrado." << endl;
            continue;
        }

        int indice = it->second;
        vector<int> recomendados = recomendarProdutos(dados, indice, k);

        // Printar com nome

        cout << "Recomendacoes para o cliente " << codigo << ":" << endl;
        if (recomendados.empty()) {
            cout << "  nenhuma recomendacao" << endl;
        } else {
            for (int ip : recomendados) {
                cout << "  - " << dados->nomesProdutos[ip] << endl;
            }
        }
        cout << endl;
    }
}