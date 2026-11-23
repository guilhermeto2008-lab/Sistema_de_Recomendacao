#ifndef DADOS_H
#define DADOS_H

#include <vector>
#include <string>
#include <map>
#include <list>

using namespace std;

struct CSR {
    vector<float> values;
    vector<int> colIndex;
    vector<int> rowPtr;
};

struct Dados {
    vector <string> clientes;
    map <string, int> mapaClientes;
    
    vector <string> produtos;
    map <string, int> mapaProdutos;
    vector<string> nomesProdutos;

    vector<list<int>> produtosComprados;

    vector<vector<float>> matrizSimilaridade;
    CSR similaridadeCSR;
};

#endif