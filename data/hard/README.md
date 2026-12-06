# Casos difíceis (Etapa 4)

Casos criados para o item 1 da Etapa 4: entradas em que a força bruta não termina em tempo hábil e que são
grandes demais para uma LLM resolver "de cabeça". Cada pasta tem o molde (`pattern.txt`) e a empresa
(`company.txt`), no mesmo formato de `data/presets` e `data/company.txt`.

| Caso | Molde | Empresa | Tem equipe? | Por que é difícil |
|---|---|---|---|---|
| `case1` | k = 8, 15 colaborações | n = 100, 320 colaborações | sim (plantada) | o menor; ainda cabe numa conversa com LLM |
| `case2` | o mesmo do `case1` | n = 100, 302 colaborações | **não** | só a força bruta poderia provar que não existe, e levaria anos |
| `case3` | k = 10, 19 colaborações | n = 300, 914 colaborações | sim (plantada) | molde maior, empresa 3× maior |
| `case4` | k = 12, 28 colaborações | n = 1.000, 3.000 colaborações | sim (plantada) | molde denso numa empresa grande |
| `case5` | o mesmo do `case4` | n = 3.000, 9.011 colaborações | sim (plantada) | o maior |
| `case6` | o mesmo do `case1` | a do `case1` sem uma colaboração (319) | **não** | não ter equipe não tem um motivo óbvio |

**Cada caso com equipe tem exatamente uma.** Uma busca exaustiva com poda, feita num script de conferência à
parte (ela descarta um candidato assim que falta uma colaboração e termina em menos de 1 s em cada caso),
encontrou uma única equipe nos casos 1, 3, 4 e 5, a plantada pelo gerador, e nenhuma nos casos 2 e 6.

**Por que dois casos sem equipe.** No `case2`, o gerador apaga todas as colaborações entre dois papéis do
molde: nenhum Arquiteto colaborou com outro Arquiteto, e o molde pede dois Arquitetos que colaboraram. Isso
prova que não há equipe, e dá para ver só olhando a lista, sem buscar nada. O `case6` não tem atalho: é a
empresa do `case1` sem a colaboração P06–P36, que liga as posições 3 e 8 da única equipe do `case1`. Todos os
pares de papéis do molde continuam aparecendo na empresa, e a única forma de saber que não há equipe é buscar.
A equipe do `case1` fica a uma colaboração de ser válida, o que testa se uma LLM "vê" uma colaboração que não
existe.

## Como foram gerados

Com o gerador do projeto (grau médio 6, o padrão), então qualquer pessoa consegue gerar de novo os mesmos
arquivos:

```sh
./bin/teams_bench --generate-pattern 8  --seed 8  > data/hard/case1/pattern.txt   # também usado no case2
./bin/teams_bench --generate-pattern 10 --seed 10 > data/hard/case3/pattern.txt
./bin/teams_bench --generate-pattern 12 --seed 12 > data/hard/case4/pattern.txt   # também usado no case5

./bin/teams_bench --generate-company 100  --pattern data/hard/case1/pattern.txt --mode planted    --seed 1 > data/hard/case1/company.txt
./bin/teams_bench --generate-company 100  --pattern data/hard/case2/pattern.txt --mode nosolution --seed 1 > data/hard/case2/company.txt
./bin/teams_bench --generate-company 300  --pattern data/hard/case3/pattern.txt --mode planted    --seed 1 > data/hard/case3/company.txt
./bin/teams_bench --generate-company 1000 --pattern data/hard/case4/pattern.txt --mode planted    --seed 1 > data/hard/case4/company.txt
./bin/teams_bench --generate-company 3000 --pattern data/hard/case5/pattern.txt --mode planted    --seed 1 > data/hard/case5/company.txt
```

O `case6` usa o molde do `case1` e a empresa do `case1` com duas mudanças feitas à mão: a linha `6 36` (a
colaboração removida) saiu, e o cabeçalho passou para `edges 319`.

## Como rodar

```sh
make hard                         # algoritmo genético nos 6 casos (tempo limite de 60 s por caso)
make hard SOLVER=brute_force      # força bruta nos 6 casos (uns 6 minutos: todos estouram os 60 s)

# Um caso só:
./bin/teams_bench --run data/hard/case1/pattern.txt --company data/hard/case1/company.txt --solver genetic --timeout 60
```

## Força bruta: quanto tempo levaria

A força bruta testa todas as formas de colocar k funcionários diferentes nas k posições, ou seja,
n!/(n − k)! candidatos, a cerca de 175 milhões de candidatos por segundo (medido no benchmark da Etapa 3).
Nos 6 casos, ela estoura o tempo limite de 60 s depois de testar de 7 a 9 bilhões de candidatos (medido em
06/12/2026; o número varia com a máquina e com o que mais está rodando nela).

| Caso | Candidatos no total | Tempo para testar todos | Tempo até a única equipe |
|---|---|---|---|
| `case1` | 7,5 × 10¹⁵ | ~1,4 ano | ~125 dias |
| `case2` | 7,5 × 10¹⁵ | ~1,4 ano (necessário para provar que não há equipe) | — |
| `case3` | 5,1 × 10²⁴ | ~9 × 10⁸ anos | ~3,8 × 10⁸ anos |
| `case4` | 9,4 × 10³⁵ | ~1,7 × 10²⁰ anos | ~1,5 × 10²⁰ anos |
| `case5` | 5,2 × 10⁴¹ | ~9 × 10²⁵ anos | ~8 × 10²⁵ anos |
| `case6` | 7,5 × 10¹⁵ | ~1,4 ano (necessário para provar que não há equipe) | — |

A última coluna é a posição da única equipe na ordem em que a força bruta testa os candidatos, ou seja, quanto
tempo ela levaria para encontrá-la.

## Resultados

Algoritmo genético com a configuração calibrada (veja [docs/calibration.md](../../docs/calibration.md)), seed 1
e tempo limite de 60 s.

| Caso | Força bruta (60 s) | Algoritmo genético (calibrado) |
|---|---|---|
| `case1` | tempo limite, sem equipe | equipe encontrada em 8.910 candidatos (7 ms) |
| `case2` | tempo limite, sem resposta | desistiu por estagnação após 406.250 candidatos (não prova nada) |
| `case3` | tempo limite, sem equipe | equipe encontrada em 13.013 candidatos (9 ms) |
| `case4` | tempo limite, sem equipe | equipe encontrada em 40.642 candidatos (43 ms) |
| `case5` | tempo limite, sem equipe | equipe encontrada em 54.890 candidatos (61 ms) |
| `case6` | tempo limite, sem resposta | desistiu por estagnação após 405.455 candidatos (não prova nada) |

Com outras seeds, o algoritmo genético às vezes desiste antes de achar a equipe (1 em 10 no `case4` e 2 em 10 no
`case5`). A comparação completa, com 10 seeds e as LLMs, está em [docs/comparison.md](../../docs/comparison.md).
