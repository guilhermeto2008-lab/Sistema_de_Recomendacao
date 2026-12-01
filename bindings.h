#ifndef BINDINGS_H
#define BINDINGS_H

double construir_similaridade(const std::vector<std::vector<int>> &compras, int qtd_produtos, int modo);
int mais_similar(int cliente_id);
std::vector<int> recomendar_produtos(int cliente_id, int k);

#endif