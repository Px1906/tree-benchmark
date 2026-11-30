"""Gera as tabelas (.tex) e figuras (.pdf) do relatório em docs/recursos/.

Lê os CSVs derivados em dados/ (gerados por analise.py) e usa as mesmas funções
de gráfico do analise.py. Executar a partir da raiz do projeto:

    venv/bin/python analise.py
    venv/bin/python docs/gerar_recursos.py

Cada tabela contém apenas o ambiente tabular; legenda, rótulo e fonte ficam no
relatorio.tex (macro \\tabela).
"""

import os
import sys

import pandas as pd

RAIZ = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, RAIZ)

import analise  # noqa: E402

PASTA_DADOS = os.path.join(RAIZ, analise.PASTA_DADOS)
PASTA_TABELAS = os.path.join(RAIZ, "docs", "recursos", "tabelas")
PASTA_FIGURAS = os.path.join(RAIZ, "docs", "recursos", "figuras")


# ---------------------------------------------------------------- formatação

def num(valor, casas):
    """Número para o siunitx (vírgula decimal e separador de milhar no LaTeX)."""
    return f"\\num{{{valor:.{casas}f}}}"


def cientifico(valor):
    return f"\\num{{{valor:.3e}}}"


def coluna(valores, casas):
    """Formata uma coluna inteira: sem casas decimais se todos os valores forem
    inteiros (cenários determinísticos), senão com o mesmo número de casas."""
    inteiros = all(float(v).is_integer() for v in valores)
    return [num(v, 0 if inteiros else casas) for v in valores]


def escrever(nome, colunas, cabecalho, linhas):
    caminho = os.path.join(PASTA_TABELAS, nome)
    with open(caminho, "w", encoding="utf-8") as f:
        f.write(f"\\begin{{tabular}}{{{colunas}}}\n\\toprule\n")
        f.write(cabecalho + "\n\\midrule\n")
        for linha in linhas:
            f.write(" & ".join(linha) + " \\\\\n")
        f.write("\\bottomrule\n\\end{tabular}\n")


# ---------------------------------------------------------------- tabelas

def tabela_tempo(est, metrica, arvore, cenario):
    """Estatísticas de um tempo (ms) para uma árvore e um cenário."""
    grupo = est[(est["arvore"] == arvore) & (est["cenario"] == cenario)]
    cabecalho = ("$n$ & Média & \\cabecalho{Desvio\\\\padrão} & IC 95\\,\\% "
                 "& Mínimo & Máximo \\\\")
    linhas = []
    for _, r in grupo.iterrows():
        linhas.append([
            num(r["n"], 0),
            num(r[f"{metrica}_media"], 3),
            num(r[f"{metrica}_dp"], 3),
            f"[{num(r[f'{metrica}_ic_inf'], 3)}; {num(r[f'{metrica}_ic_sup'], 3)}]",
            num(r[f"{metrica}_min"], 3),
            num(r[f"{metrica}_max"], 3),
        ])
    escrever(f"{metrica}_{arvore}_{cenario}.tex", "rrrcrr", cabecalho, linhas)


def tabela_altura_rotacoes(est, cenario):
    avl = est[(est["arvore"] == "avl") & (est["cenario"] == cenario)].set_index("n")
    rb = est[(est["arvore"] == "rb") & (est["cenario"] == cenario)].set_index("n")
    cabecalho = ("& \\multicolumn{2}{c}{Altura média} & \\multicolumn{2}{c}{Rotações (média)} \\\\\n"
                 "\\cmidrule(lr){2-3} \\cmidrule(lr){4-5}\n"
                 "$n$ & AVL & Rubro-Negra & AVL & Rubro-Negra \\\\")
    colunas = [
        [num(n, 0) for n in avl.index],
        coluna(avl["altura_media"], 2),
        coluna(rb["altura_media"], 2),
        coluna(avl["rotacoes_media"], 1),
        coluna(rb["rotacoes_media"], 1),
    ]
    linhas = [list(linha) for linha in zip(*colunas)]
    escrever(f"altura_rotacoes_{cenario}.tex", "rrrrr", cabecalho, linhas)


def tabela_remocao(est, cenario):
    """Remoção de todas as chaves em ordem aleatória, a partir da árvore
    construída no cenário: tempo médio ± meia-largura do IC 95% e rotações."""
    avl = est[(est["arvore"] == "avl") & (est["cenario"] == cenario)].set_index("n")
    rb = est[(est["arvore"] == "rb") & (est["cenario"] == cenario)].set_index("n")
    cabecalho = ("& \\multicolumn{2}{c}{Tempo (ms), média $\\pm$ IC 95\\,\\%} "
                 "& \\multicolumn{2}{c}{Rotações (média)} \\\\\n"
                 "\\cmidrule(lr){2-3} \\cmidrule(lr){4-5}\n"
                 "$n$ & AVL & Rubro-Negra & AVL & Rubro-Negra \\\\")

    def tempo(t, n):
        meia = t.at[n, "remocao_ic_sup"] - t.at[n, "remocao_media"]
        return f"{num(t.at[n, 'remocao_media'], 3)} $\\pm$ {num(meia, 3)}"

    linhas = []
    for n in avl.index:
        linhas.append([
            num(n, 0),
            tempo(avl, n),
            tempo(rb, n),
            num(avl.at[n, "rotacoes_remocao_media"], 1),
            num(rb.at[n, "rotacoes_remocao_media"], 1),
        ])
    escrever(f"remocao_{cenario}.tex", "rrrrr", cabecalho, linhas)


def tabela_regressao_construcao(reg):
    cabecalho = ("& & \\multicolumn{3}{c}{$T(n) = a \\, n \\log_2 n + b$} & $T(n) = a \\, n + b$ \\\\\n"
                 "\\cmidrule(lr){3-5} \\cmidrule(lr){6-6}\n"
                 "Árvore & Cenário & $a$ (ms) & $b$ (ms) & $R^2$ & $R^2$ \\\\")
    linhas = []
    for arvore, nome_arvore in analise.ARVORES.items():
        for cenario, nome_cenario in analise.CENARIOS.items():
            sel = reg[(reg["arvore"] == arvore) & (reg["cenario"] == cenario)].set_index("modelo")
            linhas.append([
                nome_arvore, nome_cenario,
                cientifico(sel.at["n_log_n", "a"]),
                num(sel.at["n_log_n", "b"], 3),
                num(sel.at["n_log_n", "r2"], 5),
                num(sel.at["linear", "r2"], 5),
            ])
    escrever("regressao_construcao.tex", "llrrrr", cabecalho, linhas)


def tabela_regressao_altura(reg):
    cabecalho = "Árvore & Cenário & $a$ & $b$ & $R^2$ \\\\"
    linhas = []
    for arvore, nome_arvore in analise.ARVORES.items():
        for cenario, nome_cenario in analise.CENARIOS.items():
            r = reg[(reg["arvore"] == arvore) & (reg["cenario"] == cenario)].iloc[0]
            linhas.append([nome_arvore, nome_cenario,
                           num(r["a"], 4), num(r["b"], 4), num(r["r2"], 4)])
    escrever("regressao_altura.tex", "llrrr", cabecalho, linhas)


# ---------------------------------------------------------------- principal

def main():
    try:
        est = pd.read_csv(os.path.join(PASTA_DADOS, "estatisticas.csv"))
        reg_c = pd.read_csv(os.path.join(PASTA_DADOS, "regressao_construcao.csv"))
        reg_h = pd.read_csv(os.path.join(PASTA_DADOS, "regressao_altura.csv"))
    except FileNotFoundError:
        raise SystemExit("CSVs derivados não encontrados em dados/. Rode analise.py primeiro.")

    os.makedirs(PASTA_TABELAS, exist_ok=True)
    for metrica in ["construcao", "busca"]:
        for arvore in analise.ARVORES:
            for cenario in analise.CENARIOS:
                tabela_tempo(est, metrica, arvore, cenario)
    for cenario in analise.CENARIOS:
        tabela_altura_rotacoes(est, cenario)
        tabela_remocao(est, cenario)
    tabela_regressao_construcao(reg_c)
    tabela_regressao_altura(reg_h)

    analise.gerar_graficos(est, reg_c, reg_h, PASTA_FIGURAS, "pdf")
    print(f"Tabelas em {os.path.relpath(PASTA_TABELAS, RAIZ)}/ e figuras em "
          f"{os.path.relpath(PASTA_FIGURAS, RAIZ)}/")


if __name__ == "__main__":
    main()
