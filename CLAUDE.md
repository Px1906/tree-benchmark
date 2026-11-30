# Instruções para o Claude Code

Trabalho acadêmico (Construção e Análise de Algoritmos, Unifor): AVL x Rubro-Negra em C. O uso de IA precisa ser declarado em apêndice do relatório, com todos os prompts e respostas.

## Registro obrigatório de prompts

A cada prompt do usuário relacionado a este repositório, acrescente uma nova entrada ao final de `docs/prompts_ia.md`, seguindo o formato das entradas existentes:

- número sequencial (`## Prompt N`), data (AAAA-MM-DD), ferramenta e modelo exato usado;
- `### Prompt`: o prompt do usuário **na íntegra**, como citação (anexos indicados entre colchetes);
- `### Resposta da IA (na íntegra)`: o texto da resposta final, **idêntico** ao enviado ao usuário (fora de citação, para preservar listas e blocos de código);
- `### Ações executadas`: lista do que foi feito (leituras, comandos, arquivos criados/alterados);
- arquivos afetados e commit resultante, quando houver.

Não reescreva nem apague entradas anteriores. Escreva em português.

Depois de atualizar o registro, regenere o apêndice com `python3 docs/gerar_apendice_ia.py` (ou `make relatorio`).

## Relatório

`docs/relatorio.tex` (abnTeX2). Marcadores `\pendente{...}` indicam o que o aluno ainda precisa escrever; o texto do relatório e o código das árvores são de autoria do aluno.
