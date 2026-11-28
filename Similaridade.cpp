#include <iostream>
#include <ctime>
#include "dados.h"

using namespace std;

// Retorna o tempo que levou para construir a matriz de similaridade
double construirMatrizSimilaridade(Dados *dados, int otimizado=1) {
    clock_t inicio = clock();

    int i, j, k;

    int qntClientes = dados->clientes.size(), qntProdutos = dados->produtos.size();

    vector<vector<int>> matrizCompleta;

    // Preenche a matriz com 0 (não comprou o produto)
    matrizCompleta.resize(qntClientes);
    for (i = 0; i < qntClientes; ++i) {
        matrizCompleta[i].resize(qntProdutos);
    }

    // Preenche os produtos comprados com 1 (comprou o produto)
    for (i = 0; i < qntClientes; ++i) {
        for (int indiceProduto : dados->produtosComprados[i]) {
            matrizCompleta[i][indiceProduto] = 1;
        }
    }

    vector<vector<int>> matrizIntersecao;

    // Redimensiona a matriz interseção
    matrizIntersecao.resize(qntClientes);
    for (i = 0; i < qntClientes; ++i) {
        matrizIntersecao[i].resize(qntClientes);
    }

    // Constrói a matriz interseção, de forma otimizada ou não.
    if (otimizado) {
        int soma;

        // Constrói a matriz interseção de maneira otimizada
        for (i = 0; i < qntClientes; ++i) {
            for (j=0; j < qntClientes; ++j) {
                soma = 0;
                for (k = 0; k < qntProdutos; ++k) {
                    soma += matrizCompleta[i][k] * matrizCompleta[j][k];
                }
            matrizIntersecao[i][j] = soma;
            matrizIntersecao[j][i] = soma;
            }
        }
    } else {
        vector<vector<int>> transpostaCompleta;

        // Redimensiona a matriz transposta
        transpostaCompleta.resize(qntProdutos);
        for (i = 0; i < qntProdutos; ++i) {
            transpostaCompleta[i].resize(qntClientes);
        }

        // Preenche a matriz transposta
        for (i = 0; i < qntClientes; ++i) {
            for (j = 0; j < qntProdutos; ++j) {
                transpostaCompleta[j][i] = matrizCompleta[i][j];
            }
        }

        // Multiplica a matriz Completa pela transposta para criar a interseção
        for (i = 0; i < qntClientes; ++i) {
            for (j = 0; j < qntClientes; ++j) {
                matrizIntersecao[i][j] = 0;
                for (k = 0; k < qntProdutos; ++k) {
                    matrizIntersecao[i][j] = matrizIntersecao[i][j] + (matrizCompleta[i][k] * transpostaCompleta[k][j]);
                }
            }
        }
    }

    // Redimensiona a matriz similaridade
    dados->matrizSimilaridade.resize(qntClientes);
    for (i = 0; i < qntClientes; ++i) {
        dados->matrizSimilaridade[i].resize(qntClientes);
    }

    // Preenche a matriz similaridade
    for (i = 0; i < qntClientes; ++i) {
        for (j = 0; j < qntClientes; ++j) {
            dados->matrizSimilaridade[i][j] = 1 - ((float)matrizIntersecao[i][j] / dados->produtosComprados[i].size());
        }
    }

    clock_t fim = clock();

    return double(fim - inicio) / CLOCKS_PER_SEC;
}

void testeSimilaridade(Dados *dados, char* codCliente) {
    int i;
    int indiceCliente, maisSimilar;
    float valorMaisSimilar;

    indiceCliente = dados->mapaClientes[codCliente];
    if (indiceCliente != 0) {
        maisSimilar = 0;
        valorMaisSimilar = dados->matrizSimilaridade[indiceCliente][maisSimilar];
    }
    else {
        maisSimilar = 1;
        valorMaisSimilar = dados->matrizSimilaridade[indiceCliente][maisSimilar];
    }

    for (i = maisSimilar + 1; i < dados->matrizSimilaridade.size(); ++i) {
        if (i != indiceCliente) {
            if (dados->matrizSimilaridade[indiceCliente][i] < valorMaisSimilar) {
                maisSimilar = i;
                valorMaisSimilar = dados->matrizSimilaridade[indiceCliente][i];
            }
        }
    }

    cout << "O comprador mais similar a " << codCliente << " é " << dados->clientes[maisSimilar] << endl;
}

double construirSimilaridadeCSR(Dados *dados) {
    clock_t inicio = clock();

    int i, j;
    int cont = 0;
    int qntClientes = dados->clientes.size();

    CSR matrizCompras;
    matrizCompras.rowPtr.push_back(0);

    for (i = 0; i < qntClientes; ++i) {
        for (int indiceProduto : dados->produtosComprados[i]) {
            matrizCompras.values.push_back(1);
            matrizCompras.colIndex.push_back(indiceProduto);
            ++cont;
        }
        matrizCompras.rowPtr.push_back(cont);
    }

    CSR matrizIntersecao;
    matrizIntersecao.rowPtr.push_back(0);

    cont = 0;
    int soma;
    int linhaAtual, colunaAtual;

    // Percorre todos os clientes (rowPtr)
    for (i = 0; i < qntClientes; ++i) {
        for (j = 0; j < qntClientes; ++j) {
            
            // Verifica as linhas e colunas não nulas para determinar a soma
            soma = 0;
            for (linhaAtual = matrizCompras.rowPtr[i]; linhaAtual < matrizCompras.rowPtr[i + 1]; ++linhaAtual) {
                for (colunaAtual = matrizCompras.rowPtr[j]; colunaAtual < matrizCompras.rowPtr[j + 1]; ++colunaAtual) {
                    if (matrizCompras.colIndex[linhaAtual] == matrizCompras.colIndex[colunaAtual]) {
                        soma += matrizCompras.values[linhaAtual] * matrizCompras.values[colunaAtual];
                    }
                }
            }

            if (soma != 0) {
                matrizIntersecao.values.push_back(soma);
                matrizIntersecao.colIndex.push_back(j);
                ++cont;
            }
        }
        matrizIntersecao.rowPtr.push_back(cont);
    }

    dados->similaridadeCSR.rowPtr.push_back(0);
    cont = 0;

    int colunasZeradas;
    float similaridade;
    
    for (i = 0; i < qntClientes; ++i) {
        for (j = matrizIntersecao.rowPtr[i]; j < matrizIntersecao.rowPtr[i + 1]; ++j) {
            similaridade = 1 - ((float)matrizIntersecao.values[j] / (matrizCompras.rowPtr[i + 1] - matrizCompras.rowPtr[i]));


                dados->similaridadeCSR.values.push_back(similaridade);
                dados->similaridadeCSR.colIndex.push_back(matrizIntersecao.colIndex[j]);
                ++cont;
        

            // Percorre os valores da matriz interseção que são 0
            if (j + 1 < matrizIntersecao.rowPtr[i + 1]) {
                for (colunasZeradas = matrizIntersecao.colIndex[j] + 1; colunasZeradas < matrizIntersecao.colIndex[j + 1]; ++colunasZeradas) {
                    dados->similaridadeCSR.values.push_back(1);
                    dados->similaridadeCSR.colIndex.push_back(colunasZeradas);
                    ++cont;
                }
            }
        }
        dados->similaridadeCSR.rowPtr.push_back(cont);
    }    
    clock_t fim = clock();
    return double(fim - inicio) / CLOCKS_PER_SEC;
}

void testeSimilaridadeCSR(Dados *dados, char *codCliente) {
    int indiceCliente = dados->mapaClientes[codCliente], j;
    int maisSimilar;
    float valorMaisSimilar = 1;
    if (indiceCliente != 0) {
        maisSimilar = 0;
    } else {
        maisSimilar = 1;
    }

    for (j = dados->similaridadeCSR.rowPtr[indiceCliente]; j < dados->similaridadeCSR.rowPtr[indiceCliente + 1]; ++j) {
        if (dados->similaridadeCSR.colIndex[j] == indiceCliente){
            continue;
        }

        if (j != dados->similaridadeCSR.rowPtr[indiceCliente + 1] - 1 && dados->similaridadeCSR.colIndex[j] + 1 != indiceCliente) {
            if (dados->similaridadeCSR.colIndex[j + 1] != dados->similaridadeCSR.colIndex[j] + 1) {
                maisSimilar = dados->similaridadeCSR.colIndex[j] + 1;
                valorMaisSimilar = 0;
                break;
            }
        }

        if (dados->similaridadeCSR.values[j] < valorMaisSimilar) {
            maisSimilar = dados->similaridadeCSR.colIndex[j];
            valorMaisSimilar = dados->similaridadeCSR.values[j];
        }
    }

    cout << "O comprador mais similar a " << codCliente << " é " << dados->clientes[maisSimilar] << endl;
}