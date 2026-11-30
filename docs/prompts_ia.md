# Registro de uso de IA generativa

Este arquivo registra todos os prompts enviados a ferramentas de IA durante o desenvolvimento deste repositório, com as respectivas respostas, conforme exigido na seção "Integridade acadêmica e uso da IA" das orientações do trabalho. Ele é convertido para o Apêndice B do relatório por `docs/gerar_apendice_ia.py`.

Cada entrada contém:

- **Data**: data da interação (AAAA-MM-DD).
- **Ferramenta / modelo**: ferramenta e versão do modelo usados.
- **Prompt**: texto enviado, na íntegra (anexos são indicados entre colchetes).
- **Resposta da IA**: texto final da resposta, na íntegra.
- **Ações executadas**: o que a IA fez no repositório (leituras, comandos, arquivos criados ou alterados).
- **Arquivos afetados** e **commit** resultante, quando houver.

---

## Prompt 1

- **Data**: 2026-11-30
- **Ferramenta / modelo**: Claude Code (extensão do VS Code), modelo Claude Opus 5.5 (`claude-opus-5-5`)

### Prompt

> [Anexo: Trabalho_Arvores_AVL_RubroNegra.pdf, orientações do professor]
>
> Dê first commit nesse repositório e organize as pastas de forma similar a esse repositório aqui https://github.com/Px1906/sorting-benchmark, usando como base e critérios esse pdf das orientações do professor. Tambem, crie na pasta docs, um arquivo para armazenar todas as prompts e metadados que eu faço para o claude code relacionados ao desenvolvimento desse repositório, para que eu possa incluir como anexo no relatório, garantindo assim transparência.

### Resposta da IA (na íntegra)

Fiz o primeiro commit (`bb592b5 Estrutura inicial do projeto`) na `main`. Não dei push.

**Estrutura** (no mesmo padrão do `sorting-benchmark`):

```
main.c            # bloco de configuração: cenários crescente/decrescente/aleatorio, n de 1.000 a 1.000.000, 50 repetições
avl.c / avl.h     # AVL
rb.c / rb.h       # Rubro-Negra
analise.py        # estatísticas, gráficos e regressão
Makefile, requirements.txt, .gitignore, README.md
dados/            # CSVs usados no relatório
docs/             # relatório + recursos/{figuras,tabelas}
docs/prompts_ia.md
CLAUDE.md
```

O `.gitignore` deixa de fora as pastas `resultados/` e `saida/`, como no repositório de referência. O projeto compila sem warnings com `make`.

**O código é só um esqueleto.** Os `.h` têm os protótipos de todas as funções que o PDF exige: inserção, busca, altura, contador de rotações, validação e remoção bônus. Os `.c` e o `analise.py` só têm `TODO`. Não implementei as árvores porque na arguição você precisa explicar cada decisão do código. Se não fizer sentido para você, os nomes das funções e as structs podem ser mudados à vontade.

**Registro de prompts:**

- docs/prompts_ia.md já tem a entrada do Prompt 1. Ela traz a data, a ferramenta e o modelo, o seu prompt completo, um resumo da resposta, os arquivos afetados e o commit.
- O CLAUDE.md instrui o Claude Code a adicionar uma entrada nova nesse arquivo a cada prompt sobre este repositório, então o registro deve continuar nas próximas sessões. Mesmo assim, confira antes de entregar, porque o resumo das respostas é escrito pela própria IA.
- Se você usar outras IAs (ChatGPT, Copilot), registre esses prompts manualmente no mesmo arquivo.

O PDF do professor não foi incluído no repositório. Se quiser guardá-lo em `docs/`, é só copiá-lo para lá.

### Ações executadas

- Leu a estrutura e os arquivos principais do repositório de referência `sorting-benchmark` (via `gh`).
- Criou o esqueleto do projeto, sem implementar a lógica das árvores:
  - `avl.h` / `rb.h`: structs dos nós e das árvores e protótipos das funções exigidas;
  - `avl.c` / `rb.c`: funções vazias marcadas com `TODO`;
  - `main.c`: bloco de configuração e lista de `TODO`s do experimento;
  - `analise.py`: esqueleto com os `TODO`s de estatística, gráficos e regressão;
  - `Makefile`, `requirements.txt`, `.gitignore` e `README.md` no padrão do repositório de referência;
  - pastas `dados/` e `docs/recursos/{figuras,tabelas}/`;
  - este arquivo e um `CLAUDE.md` instruindo o Claude Code a registrar aqui cada novo prompt.
- Compilou com `make` para verificar e fez o primeiro commit.

**Arquivos afetados:** `.gitignore`, `CLAUDE.md`, `Makefile`, `README.md`, `analise.py`, `avl.c`, `avl.h`, `main.c`, `rb.c`, `rb.h`, `requirements.txt`, `dados/.gitkeep`, `docs/prompts_ia.md`, `docs/recursos/figuras/.gitkeep`, `docs/recursos/tabelas/.gitkeep`

**Commit:** `bb592b5` (Estrutura inicial do projeto)

---

## Prompt 2

- **Data**: 2026-11-30
- **Ferramenta / modelo**: Claude Code (extensão do VS Code), modelo Claude Opus 5.5 (`claude-opus-5-5`)

### Prompt

> O relatório vai ser feito em latex como o sorting benchmark, pode escrever a estrutura do relatório com base no que o trabalho pede, e já inclua o anexo de prompts no final

### Resposta da IA (na íntegra)

A estrutura do relatório está pronta em docs/relatorio.tex. Ela compila sem erros com `make relatorio` (29 páginas, docs/relatorio.pdf). Não fiz commit.

**Estrutura do relatório.** Usei o mesmo preâmbulo abnTeX2 do sorting-benchmark. Os capítulos seguem a tabela "Estrutura do relatório" do PDF:

- **Introdução**: por que balancear uma árvore binária de busca, a estratégia da AVL, a da Rubro-Negra, e objetivos e hipóteses.
- **Metodologia**: ambiente, implementação de cada árvore, contagem de rotações, validação, geração das chaves, buscas iguais para as duas árvores, medição com `clock_gettime()`, CSVs, estatística (fórmula do IC 95% já escrita) e os dois modelos de regressão do enunciado.
- **Resultados**: tabelas de construção e busca (por árvore e cenário) e de altura e rotações (por cenário). Há um gráfico por cenário e por métrica, e a seção do bônus de remoção.
- **Análise**: uma seção para cada pergunta do enunciado, incluindo por que a altura e as rotações não variam nos cenários crescente e decrescente, a regressão e a escolha da árvore por tipo de aplicação.
- **Conclusão**, **Referências** e os apêndices **A** (reprodução) e **B** (uso de IA).

O texto em si ficou para você escrever. Cada seção tem um marcador `\pendente{...}` em vermelho que diz o que precisa entrar ali. No quadro do ambiente, preenchi o que consegui ler da máquina (CPU, Ubuntu, kernel, GCC, Python). RAM, Windows e detalhes da CPU ficaram como pendentes.

As tabelas e figuras apontam para arquivos em `docs/recursos/` que ainda não existem, por exemplo `tabelas/construcao_avl_crescente.tex` e `figuras/busca_aleatorio.pdf`. Enquanto não existirem, aparece um aviso no lugar. Quando você escrever o `gerar_recursos.py`, basta gerar com esses nomes.

**Apêndice de prompts.** O docs/prompts_ia.md continua sendo a fonte. O script docs/gerar_apendice_ia.py converte esse arquivo para LaTeX, e `make relatorio` roda o script antes de compilar.

Mudei o formato do registro. Como o PDF pede "as respectivas respostas geradas", cada entrada agora traz a resposta da IA na íntegra, e não só um resumo, e uma lista separada com as ações executadas. Atualizei a entrada do Prompt 1, acrescentei a deste prompt e ajustei o CLAUDE.md para que as próximas sessões sigam esse formato.

O PDF chama essa parte de "apêndice", e não de "anexo". Pela ABNT, anexo é material de outra autoria, então mantive como Apêndice B.

**Bibliografia.** O docs/referencias.bib reaproveita as referências do sorting-benchmark e acrescenta os artigos originais da AVL (Adelson-Velsky e Landis, 1962) e da Rubro-Negra (Bayer, 1972; Guibas e Sedgewick, 1978). Confira esses dados antes de entregar.

### Ações executadas

- Leu o `docs/relatorio.tex` e o `docs/referencias.bib` do repositório de referência `sorting-benchmark` e copiou de lá o `docs/abntex2-alf.bst` e as referências já usadas.
- Criou `docs/relatorio.tex` com o mesmo preâmbulo abnTeX2 do relatório de referência e capítulos seguindo a tabela "Estrutura do relatório" do PDF (Introdução, Metodologia, Resultados, Análise, Conclusão). Cada seção traz marcadores `\pendente{...}` com o que deve ser escrito, sem o texto em si. As tabelas e figuras usam nomes de arquivo previstos em `docs/recursos/` e só são incluídas se existirem.
- Acrescentou ao `docs/referencias.bib` as referências originais da AVL (Adelson-Velsky e Landis, 1962) e da Rubro-Negra (Bayer, 1972; Guibas e Sedgewick, 1978).
- Criou `docs/gerar_apendice_ia.py`, que converte este arquivo em `docs/recursos/prompts_ia.tex`, incluído no Apêndice B do relatório.
- Mudou o formato deste registro para incluir a resposta final da IA na íntegra, como exige o PDF, e atualizou o `CLAUDE.md` com o novo formato.
- Adicionou o alvo `make relatorio` ao `Makefile` e atualizou o `README.md`.
- Compilou o relatório com `latexmk` para verificar.

**Arquivos afetados:** `docs/relatorio.tex`, `docs/referencias.bib`, `docs/abntex2-alf.bst`, `docs/gerar_apendice_ia.py`, `docs/recursos/prompts_ia.tex`, `docs/relatorio.pdf`, `docs/prompts_ia.md`, `CLAUDE.md`, `Makefile`, `README.md`

**Commit:** nenhum (alterações deixadas para revisão do aluno)

---

## Prompt 3

- **Data**: 2026-11-30
- **Ferramenta / modelo**: Claude Code (extensão do VS Code), modelo Claude Opus 5.5 (`claude-opus-5-5`)

### Prompt

> Nome do dispositivo	pc-sergio
> Processador	12th Gen Intel(R) Core(TM) i5-12400 (2.50 GHz)
> RAM instalada	2x16 GB 3200MHz (utilizável: 31,8 GB)
> Placa gráfica	NVIDIA GeForce RTX 5060 Ti (16 GB)
> Armazenamento	750 GB NVMe de 2,04 TB usados
> Tipo de sistema	Sistema operacional de 64 bits, processador baseado em x64
>
> Essas são as especificações do meu computador

### Resposta da IA (na íntegra)

Preenchi o quadro de ambiente da Metodologia (docs/relatorio.tex) e não há mais nenhum pendente nele:

- **Processador**: i5-12400 a 2,5 GHz, 6 núcleos e 12 threads, cache L2 de 7,5 MiB e L3 de 18 MiB. Núcleos e caches vieram do `lscpu`.
- **Memória**: 32 GB (2 × 16 GB a 3200 MHz, 31,8 GB utilizáveis), dos quais 15 GiB ficam disponíveis para o WSL 2. Esse último valor veio do `free`.
- **Sistema hospedeiro**: Windows 11 de 64 bits, versão 10.0.26300.9974. Li a versão com `cmd.exe /c ver`, porque ela não estava na sua lista.

Deixei de fora a placa de vídeo e o armazenamento, porque o experimento não usa GPU nem disco durante a medição. Se quiser, dá para citar no texto.

Registrei este prompt no docs/prompts_ia.md e recompilei o relatório sem erros. Não fiz commit.

### Ações executadas

- Leu núcleos, threads e caches com `lscpu` e a versão do Windows com `cmd.exe /c ver`.
- Preencheu as linhas "Processador", "Memória RAM" e "Sistema hospedeiro" do quadro de ambiente em `docs/relatorio.tex`.
- Registrou este prompt e recompilou o relatório com `make relatorio`.

**Arquivos afetados:** `docs/relatorio.tex`, `docs/prompts_ia.md`, `docs/recursos/prompts_ia.tex`, `docs/relatorio.pdf`

**Commit:** nenhum

---

## Prompt 4

- **Data**: 2026-11-30
- **Ferramenta / modelo**: Claude Code (extensão do VS Code), modelo Claude Opus 5.5 (`claude-opus-5-5`)

### Prompt

> Escreva os assuntos pendentes na introdução

### Resposta da IA (na íntegra)

Escrevi as quatro seções da Introdução em docs/relatorio.tex. O relatório compila sem erros. Não fiz commit.

- **1.1 Árvores binárias de busca e balanceamento**: explica o custo $O(h)$, a degeneração em lista com inserção crescente ou decrescente ($h = n - 1$, construção em $\Theta(n^2)$) e como as rotações funcionam.
- **1.2 AVL**: fator de balanceamento, os casos LL, RR, LR e RL com a rotação de cada um, e por que a inserção faz no máximo uma correção (até 2 rotações). Termina com o limite de altura $h < 1{,}4405 \log_2(n+2) - 0{,}3277$ (Equação 1.1, Knuth).
- **1.3 Rubro-Negra**: as cinco propriedades, o limite $h \leq 2\log_2(n+1)$ (Equação 1.2, Cormen) e os três casos da correção da inserção, decididos pela cor do tio. Também diz que cada inserção faz no máximo 2 rotações e cada remoção no máximo 3.
- **1.4 Objetivos e hipóteses**: seis hipóteses que o capítulo de Análise pode confirmar ou refutar uma a uma. Elas cobrem altura logarítmica, AVL mais baixa, AVL mais rápida na busca, Rubro-Negra com menos rotações, construção em $\Theta(n \log n)$ (pela soma $\log n!$) e o determinismo nos cenários crescente e decrescente.

Antes de entregar, confira três pontos:

- **Definição de altura.** Usei a convenção do Cormen, em que a altura é contada em arestas, então uma lista com $n$ nós tem altura $n - 1$. Se a sua `avl_altura` contar nós, ajuste o texto ou a função, e diga qual convenção usou na Metodologia.
- **Nomes dos casos da Rubro-Negra.** "Caso 1, 2 e 3" segue a numeração do Cormen. Se o seu código numerar ou nomear os casos de outra forma, alinhe os dois, porque o professor vai pedir para mostrar no código.
- **Arguição.** Esse texto agora é parte do seu trabalho. Vale reler e conseguir explicar, por exemplo, por que uma única correção basta na inserção da AVL e por que o tio decide o caso na Rubro-Negra.

### Ações executadas

- Substituiu os quatro marcadores `\pendente` da Introdução em `docs/relatorio.tex` por texto, com citações a Cormen et al. (2012), Knuth (1998), Adelson-Velsky e Landis (1962), Bayer (1972) e Guibas e Sedgewick (1978), e com as equações rotuladas `eq:altura-avl` e `eq:altura-rb`.
- Compilou o relatório com `make relatorio` e conferiu visualmente as páginas da Introdução.
- Registrou este prompt.

**Arquivos afetados:** `docs/relatorio.tex`, `docs/prompts_ia.md`, `docs/recursos/prompts_ia.tex`, `docs/relatorio.pdf`

**Commit:** nenhum
