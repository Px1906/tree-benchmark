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

---

## Prompt 5

- **Data**: 2026-11-30
- **Ferramenta / modelo**: Claude Code (extensão do VS Code), modelo Claude Opus 5.5 (`claude-opus-5-5`)

### Prompt

> com base na pasta codigo-fonte, faça a aplicação do codigos da AVL e da Rubro Negra no tree-benchmark seguindo os critérios disponíveis no enunciado

### Resposta da IA (na íntegra)

Implementei a AVL e a Rubro-Negra em avl.c e rb.c. Os headers e o main.c não foram alterados. O projeto compila com `make` sem warnings, e não fiz commit.

A pasta `~/condigo-fonte` só tem uma árvore binária de busca, sem código de AVL nem de Rubro-Negra. Usei essa BST como base de estilo: inserção recursiva que devolve a nova raiz da subárvore e busca iterativa, como a `search_iteractive`.

**AVL (avl.c)**
- A inserção é recursiva. No caminho de volta, atualiza a altura de cada nó e chama `balancear()`. É nessa função que ficam os casos LL, RR, LR e RL, cada um com um comentário dizendo quando ocorre.
- O contador soma 1 em cada rotação simples. A rotação dupla chama duas simples, então conta como duas.
- A validação confere, nesta ordem: a propriedade de BST pelos limites herdados dos ancestrais, a altura armazenada contra a altura real e o fator de balanceamento entre −1 e 1.
- A altura é lida da raiz, em O(1).

**Rubro-Negra (rb.c)**
- Segue o Cormen, com ponteiro para o pai e sem sentinela: as folhas NIL são NULL e contam como pretas.
- O ajuste da inserção tem os casos 1, 2 e 3 decididos pelo tio, com a mesma numeração da Introdução do relatório.
- A validação confere a propriedade de BST, a consistência dos ponteiros `pai` e as cinco propriedades. A propriedade 5 é verificada comparando a altura negra das duas subárvores.
- A altura é calculada percorrendo a árvore, em O(n), já que o nó não guarda altura. Ela só deve ser chamada fora da medição de tempo.

**Remoção (bônus):** implementei nas duas árvores. Na Rubro-Negra, os casos 1 a 4 são decididos pelo irmão.

**Altura:** contei em arestas (folha = 0, árvore vazia = −1), a mesma convenção da Introdução.

**Testes:** escrevi um programa de teste no scratchpad, fora do projeto. Ele rodou os três cenários com n de 0 a 1.000.000. Para n ≤ 1.000, validou as árvores depois de cada inserção e de cada remoção. Também conferiu todas as buscas e a remoção de todas as chaves em ordem aleatória até a árvore ficar vazia, e verificou que a validação detecta árvores corrompidas. Não houve nenhuma falha. Com n = 1.000.000 em ordem aleatória, as duas árvores ficaram com altura 23, e foram 696.296 rotações na AVL contra 580.851 na Rubro-Negra. No cenário crescente, as alturas foram 19 na AVL e 36 na Rubro-Negra.

**Falta fazer:**
- O main.c continua com o TODO do benchmark: gerar as chaves, medir com `clock_gettime()` e gravar os CSVs. Posso fazer isso a seguir, se quiser.
- O CLAUDE.md diz que o código das árvores é de autoria do aluno. Este código agora vem da IA e está registrado no apêndice. Vale estudá-lo antes da arguição, principalmente `balancear()` em avl.c e `corrigir_insercao()` em rb.c, porque o professor vai pedir para mostrar os casos no código.

Registrei este prompt em docs/prompts_ia.md e regenerei o apêndice.

### Ações executadas

- Leu `~/condigo-fonte` (só contém uma BST: `bst.c`, `bst.h`, `main.c`), o enunciado (`enunciado-arvore-av3.pdf`), os headers e stubs do projeto e as convenções de altura e de numeração de casos em `docs/relatorio.tex`.
- Implementou `avl.c` (inserção, busca, altura, rotações, validação e remoção) e `rb.c` (idem, com ajuste da inserção e da remoção).
- Compilou e executou um programa de teste no scratchpad (fora do repositório) cobrindo os três cenários, n de 0 a 1.000.000, buscas, remoções e detecção de árvores corrompidas: 0 falhas.
- Converteu os diagramas das rotações para comentários `/* */` para eliminar o warning `-Wcomment` e recompilou com `make`.
- Registrou este prompt e regenerou o apêndice com `python3 docs/gerar_apendice_ia.py`.

**Arquivos afetados:** `avl.c`, `rb.c`, `docs/prompts_ia.md`, `docs/recursos/prompts_ia.tex`

**Commit:** nenhum

---

## Prompt 6

- **Data**: 2026-11-30
- **Ferramenta / modelo**: Claude Code (extensão do VS Code), modelo Claude Opus 5.5 (`claude-opus-5-5`)

### Prompt

> Agora monte o main para gerar os dados

### Resposta da IA (na íntegra)

Montei o `main.c`. Compila com `make` sem warnings. Não rodei o benchmark completo e não fiz commit.

**O que ele faz**, para cada cenário × n × repetição (50):
- Gera o vetor de chaves: crescente, decrescente ou permutação aleatória de 1..n (Fisher-Yates, nova a cada repetição).
- Gera n buscas de chaves existentes, sorteadas com reposição, e uma permutação aleatória para a remoção (bônus).
- Roda as duas árvores com **os mesmos vetores**. A ordem AVL/RB alterna a cada repetição, para que nenhuma seja favorecida por cache ou pelo estado do alocador.
- Mede com `clock_gettime(CLOCK_MONOTONIC)` o tempo de construção, o tempo de busca e o tempo de remoção de todas as chaves. Registra a altura e as rotações após a construção, e as rotações da remoção à parte.
- Valida fora da medição: após a construção, na metade das remoções (o cronômetro é pausado) e no final, quando confere que a árvore ficou vazia. Também confere se todas as buscas encontraram a chave. Se algo falhar, o programa para com uma mensagem de erro.

**Saída:** `resultados/<arvore>/<cenario>/<n>.csv`, no mesmo padrão do sorting-benchmark, com uma linha por repetição:

```
arvore,cenario,n,repeticao,tempo_construcao_s,tempo_busca_s,altura,rotacoes,tempo_remocao_s,rotacoes_remocao
```

**Aleatoriedade:** usei um gerador próprio (SplitMix64) em vez do `rand()`, com semente fixa por cenário, n e repetição. Os dados ficam reprodutíveis, e o sorteio não tem viés de módulo.

**Configuração:** o bloco do topo continua igual, e acrescentei `MEDIR_REMOCAO` (1 = mede a remoção bônus).

**Teste:** rodei uma cópia no scratchpad com n ∈ {1.000, 10.000, 100.000, 1.000.000} e 3 repetições. Todas as validações passaram e levou 20 s. Em n = 1.000.000 aleatório, a AVL fez cerca de 698 mil rotações na construção e a RB cerca de 583 mil, ambas com altura 23 ou 24. Pelo tempo do teste, o benchmark completo deve levar uns 10 minutos.

Também documentei o formato do CSV e as medições de remoção no README.

**Próximo passo:** rode `make && ./main` com a máquina o mais ociosa possível. Depois disso, o `analise.py` pode ser escrito em cima desses CSVs.

Registrei este prompt em docs/prompts_ia.md e regenerei o apêndice.

### Ações executadas

- Leu `main.c`, `avl.h`, `rb.h`, `analise.py`, `README.md`, `Makefile`, o enunciado (`enunciado-arvore-av3.pdf`) e o `main.c` do `~/sorting-benchmark` como referência de estilo.
- Reescreveu `main.c`: interface comum às duas árvores, gerador SplitMix64, geração das chaves, buscas e ordem de remoção, medição com `clock_gettime()`, validação fora da medição e gravação dos CSVs.
- Compilou com `make` (sem warnings) e executou uma cópia reduzida no scratchpad (4 tamanhos, 3 repetições): todas as validações passaram.
- Atualizou `README.md` com o formato dos CSVs e as medições de remoção.
- Registrou este prompt e regenerou o apêndice com `python3 docs/gerar_apendice_ia.py`.

**Arquivos afetados:** `main.c`, `README.md`, `docs/prompts_ia.md`, `docs/recursos/prompts_ia.tex`

**Commit:** nenhum

---

## Prompt 7

- **Data**: 2026-11-30
- **Ferramenta / modelo**: Claude Code (extensão do VS Code), modelo Claude Opus 5.5 (`claude-opus-5-5`)

### Prompt

> Use o rand e o uso de seeds do mesmo jeito do sorting benchmark

### Resposta da IA (na íntegra)

Troquei o SplitMix64 por `rand()`, como no sorting-benchmark. O `make` compila sem warnings, e não fiz commit.

- **Semente:** `srand(j + 1)` no início de cada repetição. As duas árvores recebem os mesmos vetores, e cada repetição gera um vetor aleatório diferente.
- **Permutação aleatória:** o Fisher-Yates usa `rand() % (k + 1)`.
- **Buscas:** `rand() % n + 1`.
- Removi o gerador próprio e o `#include <stdint.h>`, e ajustei a frase do README que citava o SplitMix64.

Ficou uma diferença em relação ao sorting-benchmark: lá a semente só importava no cenário aleatório. Aqui, com `srand(j + 1)`, a semente é a mesma para todos os n. Por exemplo, a repetição 1 de n = 1.000 e a de n = 1.000.000 partem da mesma sequência do `rand()`. Os vetores continuam diferentes, porque o tamanho muda, e isso não fere o enunciado.

O `rand() % k` tem um viés de módulo, mas aqui ele é desprezível. Na glibc, `RAND_MAX` = 2³¹ − 1, e com n ≤ 10⁶ o viés fica abaixo de 0,05%.

Repeti o teste reduzido no scratchpad (n até 1.000.000, 3 repetições) e todas as validações passaram.

Registrei este prompt em docs/prompts_ia.md e regenerei o apêndice.

### Ações executadas

- Removeu de `main.c` o gerador SplitMix64 (`semear`, `proximo`, `sortear`) e o `#include <stdint.h>`. Passou a usar `rand()` na permutação e nas buscas e `srand(j + 1)` a cada repetição.
- Recompilou com `make` (sem warnings) e repetiu o teste reduzido no scratchpad (4 tamanhos, 3 repetições): todas as validações passaram.
- Atualizou a descrição da geração aleatória no `README.md`.
- Registrou este prompt e regenerou o apêndice com `python3 docs/gerar_apendice_ia.py`.

**Arquivos afetados:** `main.c`, `README.md`, `docs/prompts_ia.md`, `docs/recursos/prompts_ia.tex`

**Commit:** nenhum

---

## Prompt 8

- **Data**: 2026-11-30
- **Ferramenta / modelo**: Claude Code (extensão do VS Code), modelo Claude Opus 5.5 (`claude-opus-5-5`)

### Prompt

> Agora com a pasta de dados preenchida, escreva a metodologia e os resultados

### Resposta da IA (na íntegra)

Escrevi a Metodologia e os Resultados em docs/relatorio.tex. O relatório compila sem erros (62 páginas). Não fiz commit.

Os dados brutos estão em `resultados/`, e não em `dados/`, que estava vazia. São 60 CSVs com 50 repetições cada, gerados em 30/11 entre 12h51 e 12h59. Como o capítulo de Resultados precisava de tabelas e gráficos, escrevi antes o pipeline de análise:

- **`analise.py`** lê `resultados/` e calcula, para cada árvore, cenário e n, a média, o desvio padrão, o IC 95% (t de Student), o mínimo e o máximo dos tempos. Também calcula a média da altura e das rotações e as regressões (`linregress`). Grava tudo em `dados/estatisticas.csv`, `dados/regressao_construcao.csv` e `dados/regressao_altura.csv`, e os gráficos em `saida/`.
- **`docs/gerar_recursos.py`** usa esses CSVs para gerar 20 tabelas `.tex` e 16 figuras `.pdf` em `docs/recursos/`, com os nomes que o relatorio.tex já esperava.
- Criei o `venv/` com o `requirements.txt`.

**Metodologia:** preenchi todas as seções descrevendo o que o código faz:
- compilação e flags;
- estrutura e casos de cada árvore, com os nomes das funções;
- contador de rotações;
- o que a validação verifica, quando roda e o resultado: as 9.000 validações passaram;
- geração das chaves com `srand`/Fisher–Yates e equivalência das entradas, com a ordem alternada AVL/RB;
- o que fica dentro e fora do `clock_gettime(CLOCK_MONOTONIC)`;
- ordem dos laços, data da execução e um quadro novo com os campos do CSV;
- ferramentas da análise e procedimento da regressão, com o modelo linear como comparação ao n·log n.

**Resultados:** acrescentei um parágrafo de apresentação, sem interpretação, antes de cada grupo de tabelas e figuras. A seção da remoção (bônus) ganhou 3 tabelas e 2 figuras. As tabelas e figuras de regressão também foram geradas, mas ficam no capítulo de Análise, que não mexi.

**O que ficou pendente na Metodologia:**
- **Condições de uso da máquina durante a execução** (programas abertos, tomada, plano de energia). Só você sabe; deixei um `\pendente`.

**Para conferir:**
- Na Metodologia, citei os gráficos como "escala logarítmica em n" e expliquei a regressão "sem pesos, na escala original". Na figura de regressão do tempo, os eixos são lineares porque é nessa escala que o ajuste foi feito.
- Os números já dão o que discutir na Análise. Em n = 10⁶ aleatório, a RB constrói mais rápido (473 contra 558 ms) e a AVL busca mais rápido (172 contra 195 ms). Na construção crescente, a RB é quase 2× mais rápida. O coeficiente a da altura ficou em 0,99 (AVL) e 2,02 (RB) no crescente, contra cerca de 1,21 para as duas no aleatório. O R² do n·log n ficou entre 0,983 e 0,998, sempre acima do linear.
- Esse texto agora é parte do seu trabalho. Vale reler a Metodologia para conseguir explicar cada escolha na apresentação.

Registrei este prompt em docs/prompts_ia.md e regenerei o apêndice.

### Ações executadas

- Leu `docs/relatorio.tex`, `avl.c`, `rb.c`, `main.c`, `docs/referencias.bib` e os 60 CSVs de `resultados/` (conferiu que todos têm 50 repetições e os horários de gravação).
- Criou o ambiente `venv/` e instalou `requirements.txt`.
- Implementou `analise.py` (estatísticas, regressões, `dados/*.csv` e gráficos em `saida/`) e criou `docs/gerar_recursos.py` (tabelas `.tex` e figuras `.pdf` em `docs/recursos/`); conferiu visualmente os gráficos e corrigiu a posição das legendas e a escala da figura de regressão.
- Substituiu os marcadores `\pendente` da Metodologia por texto (mantendo um sobre as condições de uso da máquina), acrescentou o quadro dos campos do CSV e escreveu os textos de apresentação e a seção de remoção do capítulo de Resultados.
- Atualizou o `README.md` com o passo `docs/gerar_recursos.py`.
- Compilou o relatório com `make relatorio` e conferiu visualmente páginas da Metodologia e dos Resultados.
- Registrou este prompt e regenerou o apêndice com `python3 docs/gerar_apendice_ia.py`.

**Arquivos afetados:** `analise.py`, `docs/gerar_recursos.py`, `docs/relatorio.tex`, `docs/relatorio.pdf`, `README.md`, `dados/*.csv`, `docs/recursos/tabelas/*.tex`, `docs/recursos/figuras/*.pdf`, `docs/prompts_ia.md`, `docs/recursos/prompts_ia.tex`

**Commit:** nenhum
