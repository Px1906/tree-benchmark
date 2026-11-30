"""Converte docs/prompts_ia.md em docs/recursos/prompts_ia.tex (apêndice do relatório).

Uso (a partir da raiz do projeto):  python3 docs/gerar_apendice_ia.py

Só converte o subconjunto de Markdown usado no registro: títulos (##, ###),
listas (-, 1.), citações (>), blocos de código (```), **negrito**, `código`
e [links](url). O cabeçalho do .md (tudo antes da primeira linha "---") é
ignorado, pois o apêndice tem a própria introdução no relatorio.tex.
"""

import re
from pathlib import Path

DOCS = Path(__file__).resolve().parent
ENTRADA = DOCS / "prompts_ia.md"
SAIDA = DOCS / "recursos" / "prompts_ia.tex"

LARGURA_CODIGO = 85  # colunas antes de quebrar linhas de blocos de código

# Caracteres fora do Latin-1 que o pdflatex não conhece; os demais viram "?"
UNICODE = {
    "—": "---", "–": "--", "…": r"\ldots{}", "→": r"$\rightarrow$",
    "←": r"$\leftarrow$", "×": r"$\times$", "≈": r"$\approx$", "≤": r"$\leq$",
    "≥": r"$\geq$", "−": "$-$", "∈": r"$\in$", "“": "``", "”": "''",
    "‘": "`", "’": "'", "•": r"\textbullet{}", "₂": r"$_2$",
}
UNICODE_CODIGO = {"├": "+", "└": "+", "│": "|", "─": "-", "→": "->", "—": "-",
                  "–": "-", "…": "...", "“": '"', "”": '"', "‘": "'", "’": "'"}


def escapar(texto):
    especiais = {"\\": r"\textbackslash{}", "{": r"\{", "}": r"\}", "$": r"\$",
                 "&": r"\&", "#": r"\#", "%": r"\%", "_": r"\_",
                 "~": r"\textasciitilde{}", "^": r"\textasciicircum{}",
                 "<": r"\textless{}", ">": r"\textgreater{}"}
    saida = []
    for c in texto:
        if c in especiais:
            saida.append(especiais[c])
        elif c in UNICODE:
            saida.append(UNICODE[c])
        elif ord(c) > 0xFF:
            saida.append("?")
        else:
            saida.append(c)
    return "".join(saida)


def codigo_inline(texto):
    # \texttt com quebra permitida após / . _ para caminhos longos
    t = escapar(texto)
    for sep in ("/", ".", "-", r"\_"):
        t = t.replace(sep, sep + r"\allowbreak{}")
    return r"\texttt{" + t + "}"


def inline(texto):
    """Formata **negrito**, `código` e [link](url) numa linha de texto."""
    partes = re.split(r"(`[^`]+`|\*\*[^*]+\*\*|\[[^\]]+\]\([^)]+\))", texto)
    saida = []
    for p in partes:
        if p.startswith("`") and p.endswith("`") and len(p) > 1:
            saida.append(codigo_inline(p[1:-1]))
        elif p.startswith("**") and p.endswith("**") and len(p) > 3:
            saida.append(r"\textbf{" + inline(p[2:-2]) + "}")
        elif re.fullmatch(r"\[[^\]]+\]\([^)]+\)", p):
            rotulo, url = re.fullmatch(r"\[([^\]]+)\]\(([^)]+)\)", p).groups()
            if url.startswith("http"):
                saida.append(inline(rotulo) + r" (\url{" + url.replace("%", r"\%").replace("#", r"\#") + "})")
            else:
                saida.append(inline(rotulo))
        else:
            # URLs soltas no texto
            pedacos = re.split(r"(https?://\S*[^\s.,;:!?)])", p)
            for q in pedacos:
                if re.fullmatch(r"https?://\S*[^\s.,;:!?)]", q):
                    saida.append(r"\url{" + q.replace("%", r"\%").replace("#", r"\#") + "}")
                else:
                    saida.append(escapar(q))
    return "".join(saida)


def quebrar(linha, largura):
    if len(linha) <= largura:
        return [linha]
    return [linha[i:i + largura] for i in range(0, len(linha), largura)]


def converter(linhas):
    out = []
    listas = []         # pilha de (ambiente, recuo) das listas abertas
    citacao = False
    codigo = False

    def fechar_lista(recuo=-1):
        """Fecha as listas com recuo maior que `recuo` (todas, por padrão)."""
        while listas and listas[-1][1] > recuo:
            out.append(r"\end{" + listas.pop()[0] + "}")

    def item(ambiente, recuo, texto):
        fechar_lista(recuo)
        if listas and listas[-1][1] == recuo and listas[-1][0] != ambiente:
            fechar_lista(recuo - 1)
        if not listas or listas[-1][1] < recuo:
            out.append(r"\begin{" + ambiente + "}")
            listas.append((ambiente, recuo))
        out.append(r"\item " + inline(texto))

    def fechar_citacao():
        nonlocal citacao
        if citacao:
            fechar_lista()
            out.append(r"\end{quote}")
            citacao = False

    for bruta in linhas:
        linha = bruta.rstrip("\n")

        if codigo:
            if linha.strip().startswith("```"):
                out.extend([r"\end{verbatim}", "}"])  # memoir descarta o que vem após \end{verbatim}
                codigo = False
            else:
                for c, r in UNICODE_CODIGO.items():
                    linha = linha.replace(c, r)
                linha = "".join(c if ord(c) <= 0xFF else "?" for c in linha)
                out.extend(quebrar(linha, LARGURA_CODIGO))
            continue

        # Linhas dentro de citação: remove o "> " e processa o resto normalmente
        em_citacao = linha.lstrip().startswith(">")
        if em_citacao:
            if not citacao:
                fechar_lista()
                out.append(r"\begin{quote}")
                citacao = True
            linha = re.sub(r"^\s*>\s?", "", linha)
        elif citacao and linha.strip() == "":
            fechar_citacao()
            out.append("")
            continue
        elif citacao:
            fechar_citacao()

        s = linha.strip()

        if s.startswith("```"):
            fechar_lista()
            out.append(r"{\footnotesize\begin{verbatim}")
            codigo = True
        elif s == "---":
            fechar_lista()
            fechar_citacao()
            out.append(r"\bigskip\hrule\bigskip")
        elif s.startswith("### "):
            fechar_lista()
            out.append(r"\subsection{" + inline(s[4:]) + "}")
        elif s.startswith("## "):
            fechar_lista()
            out.append(r"\section{" + inline(s[3:]) + "}")
        elif s.startswith("# "):
            fechar_lista()
            out.append(r"\section*{" + inline(s[2:]) + "}")
        elif re.match(r"^[-*] ", s):
            item("itemize", len(linha) - len(linha.lstrip()), s[2:])
        elif re.match(r"^\d+\. ", s):
            item("enumerate", len(linha) - len(linha.lstrip()), re.sub(r"^\d+\. ", "", s))
        elif s == "":
            fechar_lista()
            out.append("")
        else:
            if listas and bruta.startswith("  "):
                out.append(inline(s))  # continuação de item de lista
            else:
                fechar_lista()
                out.append(inline(s))

    if codigo:
        out.extend([r"\end{verbatim}", "}"])  # memoir descarta o que vem após \end{verbatim}
    fechar_lista()
    fechar_citacao()
    return out


def main():
    linhas = ENTRADA.read_text(encoding="utf-8").splitlines()
    try:
        inicio = linhas.index("---") + 1  # pula o cabeçalho do .md
    except ValueError:
        inicio = 0
    corpo = converter(linhas[inicio:])
    SAIDA.parent.mkdir(parents=True, exist_ok=True)
    SAIDA.write_text(
        "% Gerado automaticamente por docs/gerar_apendice_ia.py a partir de docs/prompts_ia.md.\n"
        "% Não edite este arquivo: edite o .md e rode o script de novo.\n\n"
        + "\n".join(corpo) + "\n",
        encoding="utf-8",
    )
    print(f"{SAIDA.relative_to(DOCS.parent)} gerado")


if __name__ == "__main__":
    main()
