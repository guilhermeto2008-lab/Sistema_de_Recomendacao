#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "bindings.h"

namespace py = pybind11;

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