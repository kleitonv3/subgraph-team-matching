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

## Como rodar

```sh
make hard                         # algoritmo genético nos 5 casos (tempo limite de 60 s por caso)
make hard SOLVER=brute_force      # força bruta nos 5 casos (uns 5 minutos: todos estouram os 60 s)

# Um caso só:
./bin/teams_bench --run data/hard/case1/pattern.txt --company data/hard/case1/company.txt --solver genetic --timeout 60
```

## Força bruta: quanto tempo levaria

A força bruta testa todas as formas de colocar k funcionários diferentes nas k posições, ou seja,
n!/(n − k)! candidatos, a cerca de 175 milhões de candidatos por segundo (medido no benchmark da Etapa 3).
Nos 5 casos, ela estoura o tempo limite de 60 s depois de testar de 5 a 6 bilhões de candidatos.

| Caso | Candidatos no total | Tempo para testar todos | Tempo até uma equipe que o AG encontrou |
|---|---|---|---|
| `case1` | 7,5 × 10¹⁵ | ~1,4 ano | ~125 dias |
| `case2` | 7,5 × 10¹⁵ | ~1,4 ano (necessário para provar que não há equipe) | — |
| `case3` | 5,1 × 10²⁴ | ~9 × 10⁸ anos | ~3,8 × 10⁸ anos |
| `case4` | 9,4 × 10³⁵ | ~1,7 × 10²⁰ anos | ~1,5 × 10²⁰ anos |
| `case5` | 5,2 × 10⁴¹ | ~9 × 10²⁵ anos | ~8 × 10²⁵ anos |

A última coluna é a posição, na ordem em que a força bruta testa os candidatos, de uma equipe válida que o
algoritmo genético encontrou. A força bruta para na primeira equipe válida, então ela pode achar outra antes, mas não
depois desse ponto.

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
