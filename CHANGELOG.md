# Histórico de alterações

Todas as mudanças relevantes deste projeto são registradas neste arquivo.
O formato segue as recomendações de [Keep a Changelog](https://keepachangelog.com/pt-BR/1.1.0/) e o projeto usa [Versionamento Semântico](https://semver.org/lang/pt-BR/).

## [1.0.0] – 2026-12-11

Primeira versão publicada.

### Adicionado

- Cadastro dos conjuntos A e B com inteiros positivos, negativos e zero, sem elementos duplicados (até 50 elementos cada).
- Exibição dos conjuntos com a cardinalidade (|A|, |B|, |U|).
- Operações: união (A ∪ B), interseção (A ∩ B), diferença (A − B e B − A).
- Definição do conjunto universo U (não vazio), com verificação de A ⊆ U e B ⊆ U.
- Complementares A' = U − A e B' = U − B.
- Explicação do motivo quando um resultado é o conjunto vazio (∅).
- Busca linear nos conjuntos A e B, com a posição e o número de comparações.
- Ordenação crescente com Bubble Sort (com parada antecipada) de A, B, U e do resultado de qualquer operação.
- Módulo de relações binárias: produto cartesiano A × B, verificação de R ⊆ A × B, verificação de função e classificação em injetora, sobrejetora e bijetora, com observação sobre o Princípio da Casa dos Pombos.
- Leitura segura de dados com `scanf`, rejeitando entradas não numéricas e valores fora dos limites.
- Arquivos de exemplo na pasta `exemplos/`.
- README, licença MIT, documentação em Word e compilação automática no GitHub Actions (Ubuntu e Windows).
