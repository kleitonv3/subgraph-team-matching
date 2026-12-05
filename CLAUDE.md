# Subgraph Team Matching

Escopo, decisões e fases do projeto: ver [SPEC.md](SPEC.md).

## Idioma

- **Código em inglês:** nomes de variáveis, funções, classes, enums, arquivos, pastas, alvos do Makefile,
  palavras-chave do formato dos arquivos de dados e colunas do CSV.
- **Texto para pessoas em português:** comentários, documentação (README, SPEC), textos da interface
  gráfica, mensagens da CLI e mensagens de erro. Usar acentuação correta (a fonte da interface suporta).

```cpp
// Retorna false se a busca deve ser interrompida (tempo limite).
bool step(const int* map, int k, StepResult r);
DrawText("Equipe formada", x, y, 20, DARKGRAY);
```

## Regras do projeto

- A força bruta (`src/solvers/brute_force.cpp`) foi escrita pelo Kleiton: o Claude nunca altera esse arquivo.
- O algoritmo genético (`src/solvers/genetic.cpp`, Etapa 4) é escrito pelo Claude, em passos pequenos. Cada
  passo para para o Kleiton revisar e entender, e só é commitado depois do ok dele. Siga o estilo do
  `brute_force.cpp`: chaves na linha seguinte, comentários `/** ... */` em português antes de cada função,
  funções auxiliares num `namespace { }` e C++ simples.
- Na Etapa 4 não há branches nem PRs: os commits vão direto na `main`.
- Commits seguem o gitmoji com shortcode e mensagem em inglês (`:sparkles: Add preset loader`).
