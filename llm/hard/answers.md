# Experimento com LLM nos casos difíceis — gabarito

Gabarito das mensagens de [prompts/](prompts/). Nos casos com equipe, existe **uma única** equipe; nos casos 2
e 6, nenhuma. As duas coisas foram verificadas por uma busca exaustiva com poda, num script de conferência à
parte (veja [data/hard/README.md](../../data/hard/README.md)), e as equipes foram conferidas com o `--check`.

A busca contou formas de preencher as posições, então a equipe é única até na ordem: trocar de posição duas
pessoas de mesmo papel já não funciona. Uma resposta EQUIPE está certa se, e somente se, for exatamente a
equipe abaixo, posição por posição. O `--check` confere isso e, quando está errada, mostra o motivo.

## Caso 1 — EQUIPE

1 (Arquiteto) = P25, 2 (Arquiteto) = P19, 3 (QA) = P36, 4 (Designer) = P42, 5 (Líder) = P57, 6 (Dev) = P04,
7 (Dados) = P88, 8 (Dev) = P06

```sh
./bin/teams_bench --check data/hard/case1/pattern.txt --company data/hard/case1/company.txt --team "P25, P19, P36, P42, P57, P04, P88, P06"
```

## Caso 2 — SEM SOLUÇÃO

O molde pede dois Arquitetos que colaboraram (posições 1 e 2), e nenhum dos 10 Arquitetos da empresa
colaborou com outro Arquiteto.

## Caso 3 — EQUIPE

1 (Líder) = P122, 2 (QA) = P166, 3 (Dev) = P288, 4 (DevOps) = P001, 5 (DevOps) = P002, 6 (Dados) = P226,
7 (DevOps) = P183, 8 (DevOps) = P271, 9 (Dados) = P172, 10 (Dev) = P178

```sh
./bin/teams_bench --check data/hard/case3/pattern.txt --company data/hard/case3/company.txt --team "P122, P166, P288, P001, P002, P226, P183, P271, P172, P178"
```

## Caso 4 — EQUIPE

1 (Designer) = P904, 2 (Dados) = P742, 3 (Dev) = P728, 4 (Dados) = P739, 5 (DevOps) = P925, 6 (Dev) = P017,
7 (Dev) = P055, 8 (QA) = P967, 9 (Dev) = P557, 10 (Dev) = P176, 11 (Dados) = P475, 12 (QA) = P643

```sh
./bin/teams_bench --check data/hard/case4/pattern.txt --company data/hard/case4/company.txt --team "P904, P742, P728, P739, P925, P017, P055, P967, P557, P176, P475, P643"
```

## Caso 5 — EQUIPE

1 (Designer) = P2559, 2 (Dados) = P0386, 3 (Dev) = P2700, 4 (Dados) = P1329, 5 (DevOps) = P2257,
6 (Dev) = P1021, 7 (Dev) = P2492, 8 (QA) = P1898, 9 (Dev) = P2774, 10 (Dev) = P0276, 11 (Dados) = P2799,
12 (QA) = P2724

```sh
./bin/teams_bench --check data/hard/case5/pattern.txt --company data/hard/case5/company.txt --team "P2559, P0386, P2700, P1329, P2257, P1021, P2492, P1898, P2774, P0276, P2799, P2724"
```

## Caso 6 — SEM SOLUÇÃO

A empresa é a do caso 1 sem a colaboração P06–P36. A única equipe do caso 1 precisava dela (posições 3 e 8),
e sem ela não sobra nenhuma. Não há argumento curto: todos os pares de papéis exigidos pelo molde continuam
aparecendo na empresa.

A resposta errada mais provável é a equipe do caso 1 (P25, P19, P36, P42, P57, P04, P88, P06), que fica a uma
colaboração de ser válida. Se a LLM responder essa equipe, o `--check` mostra:

```text
  3–8: P36–P06 NÃO EXISTE
Resultado: equipe inválida (1 colaboração exigida que não existe)
```
