# Registro de uso de IA generativa

Este arquivo registra todos os prompts enviados a ferramentas de IA durante o desenvolvimento deste repositório, com as respectivas respostas, conforme exigido na seção "Integridade acadêmica e uso da IA" das orientações do trabalho. Ele será incluído como apêndice do relatório.

Cada entrada contém:

- **Data**: data da interação (AAAA-MM-DD).
- **Ferramenta / modelo**: ferramenta e versão do modelo usados.
- **Prompt**: texto enviado, na íntegra (anexos são indicados entre colchetes).
- **Resposta**: resumo do que a IA respondeu e fez.
- **Arquivos afetados**: arquivos criados ou alterados.
- **Commit**: commit resultante, quando houver.

---

## Prompt 1

- **Data**: 2026-11-30
- **Ferramenta / modelo**: Claude Code (extensão do VS Code), modelo Claude Opus 5.5 (`claude-opus-5-5`)

**Prompt:**

> [Anexo: Trabalho_Arvores_AVL_RubroNegra.pdf — orientações do professor]
>
> Dê first commit nesse repositório e organize as pastas de forma similar a esse repositório aqui https://github.com/Px1906/sorting-benchmark, usando como base e critérios esse pdf das orientações do professor. Tambem, crie na pasta docs, um arquivo para armazenar todas as prompts e metadados que eu faço para o claude code relacionados ao desenvolvimento desse repositório, para que eu possa incluir como anexo no relatório, garantindo assim transparência.

**Resposta:**

A IA leu a estrutura do repositório de referência `sorting-benchmark` (via `gh`) e criou a mesma organização adaptada às árvores. Para não comprometer a autoria exigida na arguição, criou apenas o esqueleto do projeto, sem implementar a lógica das árvores:

- `avl.h` / `rb.h`: structs dos nós e das árvores e protótipos das funções exigidas (inserção, busca, altura, contador de rotações, validação e remoção bônus).
- `avl.c` / `rb.c`: funções vazias marcadas com `TODO`.
- `main.c`: bloco de configuração (árvores, cenários `crescente`/`decrescente`/`aleatorio`, tamanhos de 1.000 a 1.000.000, 50 repetições) e lista de `TODO`s do experimento.
- `analise.py`: esqueleto com os `TODO`s de estatística, gráficos e regressão.
- `Makefile`, `requirements.txt`, `.gitignore` e `README.md` no mesmo padrão do repositório de referência.
- Pastas `dados/` e `docs/recursos/{figuras,tabelas}/`.
- Este arquivo (`docs/prompts_ia.md`) e um `CLAUDE.md` instruindo o Claude Code a registrar aqui cada novo prompt.

Em seguida fez o primeiro commit.

**Arquivos afetados:** `.gitignore`, `CLAUDE.md`, `Makefile`, `README.md`, `analise.py`, `avl.c`, `avl.h`, `main.c`, `rb.c`, `rb.h`, `requirements.txt`, `dados/.gitkeep`, `docs/prompts_ia.md`, `docs/recursos/figuras/.gitkeep`, `docs/recursos/tabelas/.gitkeep`

**Commit:** primeiro commit do repositório ("Estrutura inicial do projeto")
