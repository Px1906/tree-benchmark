# Tree Benchmark

Comparação experimental das árvores **AVL** e **Rubro-Negra** em C (inserção, busca, altura e rotações), com análise estatística e regressão em Python.

## Cenários

| Cenário       | Entrada                                                      |
|---------------|--------------------------------------------------------------|
| `crescente`   | chaves 1, 2, ..., n                                          |
| `decrescente` | chaves n, ..., 2, 1                                          |
| `aleatorio`   | permutação aleatória de 1..n (nova a cada repetição)         |

Tamanhos testados: 1.000, 2.000, 5.000, 10.000, 20.000, 50.000, 100.000, 200.000, 500.000 e 1.000.000 chaves, com 50 repetições cada. As duas árvores recebem o mesmo vetor de chaves, na mesma ordem, e as mesmas buscas em cada repetição.

## Medições

| Medição              | Descrição                                                        |
|----------------------|------------------------------------------------------------------|
| Tempo de construção  | tempo total para inserir as n chaves numa árvore vazia           |
| Tempo de busca       | tempo total de n buscas de chaves existentes, sorteadas          |
| Altura               | altura da árvore após a construção                               |
| Rotações             | total de rotações na construção (rotação dupla conta como duas)  |
| Tempo de remoção     | (bônus) tempo total para remover as n chaves em ordem aleatória  |
| Rotações na remoção  | (bônus) total de rotações durante as remoções                    |

Os tempos são medidos com `clock_gettime()`. A validação das propriedades das árvores é executada fora da medição.

Cada combinação gera um CSV em `resultados/<arvore>/<cenario>/<n>.csv` (ex.: `resultados/avl/aleatorio/1000000.csv`), com uma linha por repetição:

```
arvore,cenario,n,repeticao,tempo_construcao_s,tempo_busca_s,altura,rotacoes,tempo_remocao_s,rotacoes_remocao
```

As entradas aleatórias usam `rand()`, com `srand(repetição)` no início de cada repetição (como no sorting-benchmark): os vetores são reprodutíveis, diferentes a cada repetição e iguais para as duas árvores. A validação roda após a construção, na metade das remoções e ao final (árvore vazia); se falhar, o programa para com erro.

## Estrutura

```
.
├── main.c            # benchmark: gera as entradas, mede e grava os CSVs
├── avl.c / avl.h     # árvore AVL
├── rb.c / rb.h       # árvore Rubro-Negra
├── analise.py        # estatísticas e regressões (dados/) e gráficos (saida/)
├── Makefile
├── requirements.txt  # dependências do Python
├── docs/             # relatório (LaTeX/abnTeX2): relatorio.tex, referencias.bib,
│   │                 # recursos/ (figuras e tabelas geradas)
│   ├── prompts_ia.md # registro de prompts de IA (fonte do Apêndice B)
│   ├── gerar_recursos.py     # tabelas (.tex) e figuras (.pdf) do relatório em recursos/
│   └── gerar_apendice_ia.py  # converte prompts_ia.md em recursos/prompts_ia.tex
├── dados/            # CSVs derivados usados no relatório
├── resultados/       # CSVs brutos gerados pelo ./main (não versionado)
└── saida/            # tabelas e gráficos gerados pelo analise.py (não versionado)
```

## Como executar

### 1. Benchmark (C)

```bash
make        # compila
./main      # grava os CSVs em resultados/
```

Árvores, cenários, tamanhos e número de repetições ficam no bloco de configuração no topo do `main.c`.

### 2. Análise (Python)

```bash
python3 -m venv venv
source venv/bin/activate
pip install -r requirements.txt
python analise.py                # dados/*.csv e saida/*.png
python docs/gerar_recursos.py    # docs/recursos/tabelas e docs/recursos/figuras
```

### 3. Relatório (LaTeX)

```bash
make relatorio   # gera o apêndice de IA a partir de docs/prompts_ia.md e compila docs/relatorio.pdf
```

Requer TeX Live com abnTeX2 (`texlive-publishers`). Equivale a `python3 docs/gerar_apendice_ia.py` seguido de `cd docs && latexmk -pdf relatorio.tex`.

## Uso de IA

Todos os prompts enviados a ferramentas de IA durante o desenvolvimento, com as respectivas respostas, estão registrados em [docs/prompts_ia.md](docs/prompts_ia.md).
