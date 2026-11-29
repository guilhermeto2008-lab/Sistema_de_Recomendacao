import pandas as pd
import recomendacao as rec
import sys

def ler_dados(caminhos):
    df = pd.concat(
        (pd.read_csv(c, dtype=str, keep_default_na=False, encoding="utf-8",
                     encoding_errors="ignore") for c in caminhos),
        ignore_index=True,
    )
    df["NOME_PRODUTO"] = df["NOME_PRODUTO"].str.strip()

    df["cli"], clientes = pd.factorize(df["COD_CLIENTE"])
    df["prod"], _ = pd.factorize(df["COD_PRODUTO"])

    idx_cliente = {cod: i for i, cod in enumerate(clientes)}

    nomes = df.drop_duplicates("COD_PRODUTO")["NOME_PRODUTO"].tolist()

    pares = df[["cli", "prod"]].drop_duplicates()

    compras = []
    for i in range(len(clientes)):
        compras.append([])

    for cli, prod in zip(pares["cli"], pares["prod"]):
        compras[cli].append(int(prod))

    return list(clientes), idx_cliente, nomes, compras

def main():
    mostrar_compras = "--compras" in sys.argv
    mostrar_similar = "--similar" in sys.argv

    if mostrar_compras:
        sys.argv.remove("--compras")
    if mostrar_similar:
        sys.argv.remove("--similar")
    
    if len(sys.argv) < 7:
        print(f"Uso: python {sys.argv[0]} <k> <algoritmo 0|1|2> <cod1> <cod2> <cod3> <arq1.csv> [arq2.csv ...]")
        sys.exit(1)

    k = int(sys.argv[1])
    algoritmo = int(sys.argv[2])
    codigos = sys.argv[3:6]
    arquivos = sys.argv[6:]

    clientes, idx_cliente, nomes, compras = ler_dados(arquivos)

    tempo = rec.construir_similaridade(compras, len(nomes), algoritmo)
    print(f"Similaridade construida em {tempo:.3f} s ({len(clientes)} clientes)\n")
    
    for cod in codigos:
        if cod not in idx_cliente:
            print(f"Cliente {cod} nao encontrado.\n")
            continue

        ic = idx_cliente[cod]

        if mostrar_compras:
            print(f"Produtos comprados por {cod}:")
            for ip in compras[ic]:
                print(f"  - {nomes[ip]}")
            print()

        recomendados = rec.recomendar_produtos(cliente_id=ic, k=k)

        print(f"Recomendacoes para o cliente {cod}:")
        if not recomendados:
            print("  nenhuma recomendacao")
        for ip in recomendados:
            print(f"  - {nomes[ip]}")

        
        if mostrar_similar:
            v = rec.mais_similar(ic)
            if v != -1:
                print(f"  Cliente mais similar: {clientes[v]}")
            else:
                print("  Nenhum cliente similar")

if __name__ == "__main__":
    main()
