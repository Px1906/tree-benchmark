"""Análise dos CSVs gerados pelo ./main.

Lê resultados/<arvore>/<cenario>/<n>.csv e produz:
  - dados/estatisticas.csv: por árvore, cenário e n, média, desvio padrão,
    IC 95% (t de Student), mínimo e máximo dos tempos (em ms) de construção,
    busca e remoção, e média, mínimo e máximo da altura e das rotações;
  - dados/regressao_construcao.csv: ajuste T(n) = a·f(n) + b do tempo médio de
    construção, com f(n) = n·log2(n) e, para comparação, f(n) = n;
  - dados/regressao_altura.csv: ajuste h(n) = a·log2(n) + b da altura média;
  - saida/*.png: gráficos comparativos AVL x Rubro-Negra.

As funções de gráfico também são usadas por docs/gerar_recursos.py, que gera as
tabelas e figuras do relatório.
"""

import os

import numpy as np
import pandas as pd
from scipy import stats
import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt  # noqa: E402

# ====================== CONFIGURAÇÃO ======================
PASTA_RESULTADOS = "resultados"
PASTA_DADOS = "dados"
PASTA_SAIDA = "saida"
CONFIANCA = 0.95
# ==========================================================

ARVORES = {"avl": "AVL", "rb": "Rubro-Negra"}
CENARIOS = {"crescente": "crescente", "decrescente": "decrescente", "aleatorio": "aleatória"}

# Identidade de cada árvore: cor (slots 1 e 2 da paleta categórica validada)
# e marcador diferente, para o gráfico continuar legível impresso em P&B.
CORES = {"avl": "#257de0", "rb": "#f47230"}
MARCADORES = {"avl": "o", "rb": "s"}

# métrica -> coluna do CSV bruto (tempos em segundos)
TEMPOS = {
    "construcao": "tempo_construcao_s",
    "busca": "tempo_busca_s",
    "remocao": "tempo_remocao_s",
}
CONTAGENS = {
    "altura": "altura",
    "rotacoes": "rotacoes",
    "rotacoes_remocao": "rotacoes_remocao",
}

ROTULOS = {
    "construcao": "Tempo de construção (ms)",
    "busca": "Tempo de busca (ms)",
    "remocao": "Tempo de remoção (ms)",
    "altura": "Altura",
    "rotacoes": "Rotações na construção",
    "rotacoes_remocao": "Rotações na remoção",
}


# ---------------------------------------------------------------- leitura

def carregar(pasta=PASTA_RESULTADOS):
    """Concatena todos os CSVs brutos e converte os tempos para ms."""
    arquivos = []
    for raiz, _, nomes in os.walk(pasta):
        arquivos += [os.path.join(raiz, nome) for nome in nomes if nome.endswith(".csv")]
    if not arquivos:
        raise SystemExit(f"Nenhum CSV encontrado em {pasta}/. Rode ./main primeiro.")
    df = pd.concat((pd.read_csv(a) for a in sorted(arquivos)), ignore_index=True)
    for metrica, coluna in TEMPOS.items():
        df[metrica] = df[coluna] * 1000.0
    return df


# ---------------------------------------------------------------- estatística

def resumir_tempo(valores):
    """Média, desvio padrão amostral, IC (t de Student), mínimo e máximo."""
    r = len(valores)
    media = valores.mean()
    dp = valores.std(ddof=1)
    meia = stats.t.ppf((1 + CONFIANCA) / 2, r - 1) * dp / np.sqrt(r)
    return {
        "media": media,
        "dp": dp,
        "ic_inf": media - meia,
        "ic_sup": media + meia,
        "min": valores.min(),
        "max": valores.max(),
    }


def estatisticas(df):
    linhas = []
    for (arvore, cenario, n), grupo in df.groupby(["arvore", "cenario", "n"]):
        linha = {"arvore": arvore, "cenario": cenario, "n": n, "repeticoes": len(grupo)}
        for metrica in TEMPOS:
            for chave, valor in resumir_tempo(grupo[metrica]).items():
                linha[f"{metrica}_{chave}"] = valor
        for metrica, coluna in CONTAGENS.items():
            linha[f"{metrica}_media"] = grupo[coluna].mean()
            linha[f"{metrica}_min"] = grupo[coluna].min()
            linha[f"{metrica}_max"] = grupo[coluna].max()
        linhas.append(linha)
    return pd.DataFrame(linhas).sort_values(["arvore", "cenario", "n"], ignore_index=True)


# ---------------------------------------------------------------- regressão

MODELOS_CONSTRUCAO = {
    "n_log_n": lambda n: n * np.log2(n),
    "linear": lambda n: n.astype(float),
}


def ajustar(x, y):
    """Mínimos quadrados de y = a·x + b (scipy.stats.linregress)."""
    r = stats.linregress(x, y)
    return {"a": r.slope, "b": r.intercept, "r2": r.rvalue ** 2}


def regressao_construcao(est):
    linhas = []
    for (arvore, cenario), grupo in est.groupby(["arvore", "cenario"]):
        n = grupo["n"].to_numpy()
        for modelo, f in MODELOS_CONSTRUCAO.items():
            linhas.append({"arvore": arvore, "cenario": cenario, "modelo": modelo,
                           **ajustar(f(n), grupo["construcao_media"].to_numpy())})
    return pd.DataFrame(linhas)


def regressao_altura(est):
    linhas = []
    for (arvore, cenario), grupo in est.groupby(["arvore", "cenario"]):
        n = grupo["n"].to_numpy()
        linhas.append({"arvore": arvore, "cenario": cenario,
                       **ajustar(np.log2(n), grupo["altura_media"].to_numpy())})
    return pd.DataFrame(linhas)


# ---------------------------------------------------------------- gráficos

def estilo():
    plt.rcParams.update({
        "font.size": 10,
        "axes.spines.top": False,
        "axes.spines.right": False,
        "axes.edgecolor": "#666666",
        "axes.labelcolor": "#191919",
        "xtick.color": "#666666",
        "ytick.color": "#666666",
        "axes.grid": True,
        "grid.color": "#e5e5e5",
        "grid.linewidth": 0.6,
        "legend.frameon": False,
        "pdf.fonttype": 42,
        "savefig.bbox": "tight",
    })


def _serie(ax, grupo, arvore, metrica, com_ic):
    x = grupo["n"]
    y = grupo[f"{metrica}_media"]
    kwargs = dict(color=CORES[arvore], marker=MARCADORES[arvore], markersize=5,
                  linewidth=1.5, label=ARVORES[arvore])
    if com_ic:
        erro = [y - grupo[f"{metrica}_ic_inf"], grupo[f"{metrica}_ic_sup"] - y]
        ax.errorbar(x, y, yerr=erro, capsize=3, elinewidth=1, **kwargs)
    else:
        ax.plot(x, y, **kwargs)


def grafico(est, metrica, cenario, caminho):
    """Uma métrica num cenário: AVL x Rubro-Negra em função de n."""
    estilo()
    eh_tempo = metrica in TEMPOS
    fig, ax = plt.subplots(figsize=(6.3, 3.4))
    for arvore in ARVORES:
        grupo = est[(est["arvore"] == arvore) & (est["cenario"] == cenario)]
        _serie(ax, grupo, arvore, metrica, com_ic=eh_tempo)
    ax.set_xscale("log")
    if metrica != "altura":
        ax.set_yscale("log")
    ax.set_xlabel("Número de chaves (n)")
    ax.set_ylabel(ROTULOS[metrica])
    ax.legend()
    fig.savefig(caminho)
    plt.close(fig)


def legenda_abaixo(fig, ax, ncol):
    """Legenda única abaixo dos painéis, sem cobrir dados nem rótulos."""
    fig.legend(*ax.get_legend_handles_labels(), loc="upper center", ncol=ncol,
               bbox_to_anchor=(0.5, -0.04), fontsize=8)


def grafico_cenarios(est, metrica, caminho):
    """Uma métrica nos três cenários, lado a lado (usado na remoção)."""
    estilo()
    eh_tempo = metrica in TEMPOS
    fig, eixos = plt.subplots(1, 3, figsize=(6.3, 2.8), sharey=True)
    for ax, (cenario, nome) in zip(eixos, CENARIOS.items()):
        for arvore in ARVORES:
            grupo = est[(est["arvore"] == arvore) & (est["cenario"] == cenario)]
            _serie(ax, grupo, arvore, metrica, com_ic=eh_tempo)
        ax.set_xscale("log")
        ax.set_yscale("log")
        ax.set_title(f"Inserção {nome}", fontsize=10)
        ax.set_xlabel("n")
    eixos[0].set_ylabel(ROTULOS[metrica])
    legenda_abaixo(fig, eixos[0], 2)
    fig.savefig(caminho)
    plt.close(fig)


def grafico_regressao_construcao(est, reg, caminho):
    """Médias medidas (pontos) e curva ajustada a·n·log2(n) + b (linha)."""
    estilo()
    fig, eixos = plt.subplots(1, 3, figsize=(6.3, 2.8), sharey=True)
    n_curva = np.linspace(1000, 1_000_000, 200)
    for ax, (cenario, nome) in zip(eixos, CENARIOS.items()):
        for arvore in ARVORES:
            grupo = est[(est["arvore"] == arvore) & (est["cenario"] == cenario)]
            ax.plot(grupo["n"] / 1e6, grupo["construcao_media"], linestyle="none",
                    marker=MARCADORES[arvore], markersize=5, color=CORES[arvore],
                    label=f"{ARVORES[arvore]} (medido)")
            r = reg[(reg["arvore"] == arvore) & (reg["cenario"] == cenario)
                    & (reg["modelo"] == "n_log_n")].iloc[0]
            ax.plot(n_curva / 1e6, r["a"] * n_curva * np.log2(n_curva) + r["b"],
                    color=CORES[arvore], linewidth=1.2, label=f"{ARVORES[arvore]} (ajuste)")
        # Escala linear: é nela que os mínimos quadrados são feitos.
        ax.set_title(f"Inserção {nome}", fontsize=10)
        ax.set_xlabel("n (milhões)")
    eixos[0].set_ylabel(ROTULOS["construcao"])
    legenda_abaixo(fig, eixos[0], 4)
    fig.savefig(caminho)
    plt.close(fig)


def grafico_regressao_altura(est, reg, caminho):
    """Altura média (pontos), ajuste a·log2(n) + b (linha) e limites teóricos."""
    estilo()
    fig, eixos = plt.subplots(1, 3, figsize=(6.3, 3.0), sharey=True)
    n_curva = np.logspace(3, 6, 200)
    for ax, (cenario, nome) in zip(eixos, CENARIOS.items()):
        ax.plot(n_curva, 1.4405 * np.log2(n_curva + 2) - 0.3277, color="#666666",
                linestyle="--", linewidth=1, label="Limite AVL")
        ax.plot(n_curva, 2 * np.log2(n_curva + 1), color="#666666",
                linestyle=":", linewidth=1.2, label="Limite Rubro-Negra")
        for arvore in ARVORES:
            grupo = est[(est["arvore"] == arvore) & (est["cenario"] == cenario)]
            ax.plot(grupo["n"], grupo["altura_media"], linestyle="none",
                    marker=MARCADORES[arvore], markersize=5, color=CORES[arvore],
                    label=f"{ARVORES[arvore]} (medido)")
            r = reg[(reg["arvore"] == arvore) & (reg["cenario"] == cenario)].iloc[0]
            ax.plot(n_curva, r["a"] * np.log2(n_curva) + r["b"], color=CORES[arvore],
                    linewidth=1.2, label=f"{ARVORES[arvore]} (ajuste)")
        ax.set_xscale("log")
        ax.set_title(f"Inserção {nome}", fontsize=10)
        ax.set_xlabel("n")
    eixos[0].set_ylabel(ROTULOS["altura"])
    legenda_abaixo(fig, eixos[0], 3)
    fig.savefig(caminho)
    plt.close(fig)


def gerar_graficos(est, reg_c, reg_h, pasta, extensao):
    os.makedirs(pasta, exist_ok=True)
    for metrica in ["construcao", "busca", "altura", "rotacoes"]:
        for cenario in CENARIOS:
            grafico(est, metrica, cenario, os.path.join(pasta, f"{metrica}_{cenario}.{extensao}"))
    grafico_cenarios(est, "remocao", os.path.join(pasta, f"remocao_tempo.{extensao}"))
    grafico_cenarios(est, "rotacoes_remocao", os.path.join(pasta, f"remocao_rotacoes.{extensao}"))
    grafico_regressao_construcao(est, reg_c, os.path.join(pasta, f"regressao_construcao.{extensao}"))
    grafico_regressao_altura(est, reg_h, os.path.join(pasta, f"regressao_altura.{extensao}"))


# ---------------------------------------------------------------- principal

def main():
    df = carregar()
    est = estatisticas(df)
    reg_c = regressao_construcao(est)
    reg_h = regressao_altura(est)

    os.makedirs(PASTA_DADOS, exist_ok=True)
    est.to_csv(os.path.join(PASTA_DADOS, "estatisticas.csv"), index=False)
    reg_c.to_csv(os.path.join(PASTA_DADOS, "regressao_construcao.csv"), index=False)
    reg_h.to_csv(os.path.join(PASTA_DADOS, "regressao_altura.csv"), index=False)

    gerar_graficos(est, reg_c, reg_h, PASTA_SAIDA, "png")

    print(f"{len(df)} medições, {len(est)} combinações (árvore x cenário x n).")
    print(f"Repetições por combinação: {sorted(est['repeticoes'].unique())}")
    print("\nRegressão do tempo de construção (R²):")
    print(reg_c.pivot_table(index=["arvore", "cenario"], columns="modelo", values="r2").round(5))
    print("\nRegressão da altura, h(n) = a·log2(n) + b:")
    print(reg_h.round(4).to_string(index=False))
    print(f"\nArquivos em {PASTA_DADOS}/ e {PASTA_SAIDA}/")


if __name__ == "__main__":
    main()
