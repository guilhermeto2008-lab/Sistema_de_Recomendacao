#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <stdexcept>
#include "dados.h"
#include "Similaridade.h"
#include "Recomendacao.h"

namespace py = pybind11;

static Dados dados;          
static bool pronto = false;

double construir_similaridade(const std::vector<std::vector<int>> &compras,
                              int qtd_produtos, int modo) {
    dados = Dados();
    dados.clientes.resize(compras.size());
    dados.produtos.resize(qtd_produtos);
    dados.produtosComprados.resize(compras.size());

    for (size_t i = 0; i < compras.size(); i++) {
        for (int p : compras[i]) {
            if (p < 0 || p >= qtd_produtos)
                throw py::value_error("indice de produto fora do intervalo");
            dados.produtosComprados[i].push_back(p);
        }
    }

    double tempo;
    if (modo == 0 || modo == 1) {
        tempo = construirMatrizSimilaridade(&dados, modo);   
    } else if (modo == 2) {
        tempo = construirSimilaridadeCSR(&dados);                 
    } else {
        throw py::value_error("algoritmo deve ser 0, 1 ou 2");
    }

    pronto = true;
    return tempo;
}

int mais_similar(int cliente_id) {
    if (!pronto)
        throw std::runtime_error("chame construir_similaridade antes");
    if (cliente_id < 0 || cliente_id >= (int) dados.clientes.size())
        throw py::index_error("cliente_id invalido");

    int melhor = -1;
    float menorDistancia = 2.0f;           
    const CSR &S = dados.similaridadeCSR;

    if (!S.rowPtr.empty()) {
        for (int idx = S.rowPtr[cliente_id]; idx < S.rowPtr[cliente_id + 1]; idx++) {
            int v = S.colIndex[idx];
            float s = S.values[idx];
            if (v == cliente_id || s >= 1){
                 continue;
            }     
            if (s < menorDistancia) {
                menorDistancia = s;
                melhor = v;
            }
        }
    } else {
        for (int v = 0; v < (int) dados.clientes.size(); v++) {
            float s = dados.matrizSimilaridade[cliente_id][v];
            if (v == cliente_id || s >= 1) continue;
            if (s < menorDistancia) {
                menorDistancia = s;
                melhor = v;
            }
        }
    }

    return melhor;
}
   
std::vector<int> recomendar_produtos(int cliente_id, int k) {
    if (!pronto)
        throw std::runtime_error("chame construir_similaridade antes");
    if (cliente_id < 0 || cliente_id >= (int) dados.clientes.size())
        throw py::index_error("cliente_id invalido");
    return recomendarProdutos(&dados, cliente_id, k);
}

PYBIND11_MODULE(recomendacao, m) {
    m.doc() = "Sistema de recomendacao (similaridade CSR + recomendacao)";
    m.def("construir_similaridade", &construir_similaridade,
          "Constroi a similaridade: 0 = densa padrao, 1 = densa adaptada, 2 = CSR",
          py::arg("compras"), py::arg("qtd_produtos"), py::arg("algoritmo") = 2);
    m.def("mais_similar", &mais_similar,
          "Retorna o indice do cliente mais similar (-1 se nenhum)",
          py::arg("cliente_id"));
    m.def("recomendar_produtos", &recomendar_produtos,
          "Retorna os k produtos mais bem ranqueados para o cliente",
          py::arg("cliente_id"), py::arg("k"));
}