# Calibração do algoritmo genético

Este documento registra como a melhor configuração do algoritmo genético (item 2 da Etapa 4) foi escolhida
empiricamente, e o que os experimentos mostraram. O resumo de cada opção testada está em
[calibration_summary.csv](calibration_summary.csv).

## Como rodar

```sh
make calibrate                               # uns 5 minutos; grava results/calibration.csv e results/calibration_summary.csv
make calibrate CALIB_ARGS="--reps 1"         # versão rápida (1 execução por instância, menos confiável)
```

O resultado é reprodutível: todas as seeds são fixas, e a mesma calibração dá sempre os mesmos números (só os
tempos variam de máquina para máquina).

## Método

**Instâncias de treino.** 27 instâncias geradas: moldes aleatórios com k = 8, 10 e 12 vértices, em empresas
com n = 300, 1.000 e 3.000 funcionários (grau médio 6) e uma equipe plantada, 3 instâncias de cada combinação.
As seeds começam em 101, então nenhuma instância repete os casos difíceis de [data/hard](../data/hard/README.md).
Os casos difíceis ficaram de fora de propósito: são o **teste** final, e calibrar com eles seria escolher uma
configuração "decorada" para eles.

**Execuções.** Cada configuração roda 5 vezes em cada instância (seeds 1 a 5 do algoritmo), ou seja, 135
execuções por opção testada. Cada execução tem um **orçamento fixo de 50.000 candidatos**: se não achar a
equipe até lá, conta como falha. Contar candidatos em vez de tempo deixa o resultado igual em qualquer máquina.

**Critério.** Vence a opção que acha a equipe mais vezes; no empate, a que gasta menos candidatos em média (as
falhas contam os 50.000).

**Busca coordenada.** Testar todas as combinações seria inviável (mais de 10.000). Por isso, os itens são
ajustados um de cada vez: partindo da configuração inicial, o item a) é testado com todas as opções, com os
outros fixos, e a melhor opção é adotada; depois o b), e assim até o f). A rodada se repete até nenhuma escolha
mudar (aconteceu na 3ª rodada).

**Item g à parte.** A parada por estagnação não muda a qualidade da busca, só decide quando desistir. Se ela
entrasse na busca coordenada, um limite em gerações puniria as populações pequenas (50 gerações de 20
indivíduos são só 1.000 candidatos) e contaminaria a escolha dos outros itens. Por isso ela foi avaliada no
fim, com os itens a–f já escolhidos e um orçamento 10 vezes maior (500.000 candidatos), para que a estagnação
tivesse chance de disparar.

## Resultado

| Item | Configuração inicial | Configuração calibrada |
|---|---|---|
| a) população | 100 | **800** |
| b) fitness | arestas satisfeitas (F1) | **arestas satisfeitas (F1)** |
| c) seleção | torneio, t = 2 | **torneio, t = 2** |
| d) cruzamento | um ponto, taxa 0,9 | **um ponto, taxa 0,8** |
| e) mutação | aleatória, taxa 0,1 | **guiada por vizinhança, taxa 0,1** |
| f) perpetuação | elitismo (2) | **elitismo (5)** |
| g) parada | 200 gerações sem melhora | **500 gerações sem melhora** (ou a equipe encontrada, ou o tempo limite) |

Com o orçamento de 50.000 candidatos, a configuração inicial achou a equipe em **13 de 135** execuções (10%), e
a calibrada em **102 de 135** (76%).

Caminho da busca coordenada:
- **Rodada 1:** a população foi de 100 para 400, a fitness passou para F2, a mutação para vizinhança 0,1 e a
  elite de 2 para 5.
- **Rodada 2:** a população foi para 800, a fitness voltou para F1 e a taxa de cruzamento foi de 0,9 para 0,8.
- **Rodada 3:** nada mudou.

## Cada item

As tabelas mostram a última rodada: cada opção testada com todos os outros itens já na configuração calibrada.
"Acertos" é em quantas das 135 execuções a equipe foi encontrada; "candidatos" é a média por execução.

**a) Tamanho da população**

| População | Acertos | Candidatos |
|---|---|---|
| 20 | 42 | 37.665 |
| 50 | 48 | 35.111 |
| 100 | 59 | 31.267 |
| 200 | 75 | 28.131 |
| 400 | 86 | 27.802 |
| **800** | **102** | 31.944 |
| 1.600 | 54 | 44.248 |

Populações maiores acharam mais vezes até 800. Com 1.600, o orçamento só dá para umas 30 gerações e o
resultado despenca. A melhor população depende do orçamento: com mais candidatos, populações maiores
provavelmente ganhariam espaço.

**b) Fitness**

| Fitness | Acertos | Candidatos |
|---|---|---|
| **F1: arestas satisfeitas** | **102** | 31.944 |
| F2: F1 + 0,5 por posição completa | 91 | 33.842 |

O bônus por posição completa não ajudou. Na rodada 1, a F2 chegou a vencer por 3 acertos (25 contra 22), e
depois perdeu: um exemplo de diferença pequena que era só ruído.

**c) Seleção**

| Seleção | Acertos | Candidatos | Tempo médio |
|---|---|---|---|
| Roleta | 81 | 33.940 | 63,0 ms |
| **Torneio, t = 2** | **102** | 31.944 | 29,6 ms |
| Torneio, t = 3 | 88 | 28.821 | 21,5 ms |
| Torneio, t = 5 | 86 | 26.587 | 18,6 ms |
| Ranking | 89 | 33.627 | 30,7 ms |

Torneios maiores (mais pressão seletiva) acharam menos vezes, mas gastaram menos candidatos em média: quando
acham, acham rápido, e quando falham, a população já convergiu para um ótimo local (convergência prematura). A
roleta foi a pior e a mais lenta (cada sorteio percorre os 800 indivíduos).

**d) Cruzamento**

| Cruzamento | Acertos | Candidatos |
|---|---|---|
| **Um ponto** | **102** | 31.944 |
| Dois pontos | 96 | 33.351 |
| Uniforme | 97 | 33.822 |

| Taxa de cruzamento | Acertos | Candidatos |
|---|---|---|
| 0,6 | 98 | 32.835 |
| **0,8** | **102** | 31.944 |
| 0,9 | 98 | 32.655 |
| 1,0 | 94 | 33.071 |

O tipo e a taxa de cruzamento fizeram pouca diferença (de 94 a 102), dentro do ruído.

**e) Mutação (tipo e taxa)**

| Taxa | Aleatória | Vizinhança |
|---|---|---|
| 0,02 | 17 | 53 |
| 0,05 | 26 | 69 |
| **0,1** | 20 | **102** |
| 0,2 | 0 | 70 |
| 0,3 | 0 | 42 |

**O item que mais pesou.** Na rodada 1, trocar a mutação aleatória pela guiada por vizinhança levou os acertos
de 25 para 90. A mutação aleatória nunca passou de 26 acertos, e com taxa de 0,2 ou mais ela não achou nenhuma
vez: muda tantos genes que destrói as partes boas que a seleção juntou. A vizinhança também piora acima de 0,1,
e fica mais lenta (cada mutação procura os colaboradores dos vizinhos).

**f) Perpetuação**

| Perpetuação | Acertos | Candidatos |
|---|---|---|
| Geracional | 81 | 38.254 |
| Elitismo (1) | 98 | 35.573 |
| Elitismo (2) | 93 | 34.589 |
| **Elitismo (5)** | **102** | 31.944 |
| Steady-state | 92 | 25.819 |

Guardar os melhores ajudou bastante (geracional 81 contra elitismo 93 a 102). O steady-state gastou menos
candidatos em média, mas achou menos vezes, provavelmente porque cópias de um mesmo bom indivíduo vão ocupando a
população.

**g) Parada por estagnação** (orçamento de 500.000 candidatos)

| Desiste após | Acertos | Candidatos |
|---|---|---|
| nunca | 120 | 89.740 |
| 50 gerações sem melhora | 113 | 34.973 |
| 100 gerações sem melhora | 114 | 42.138 |
| 200 gerações sem melhora | 118 | 52.928 |
| **500 gerações sem melhora** | **120** | 83.155 |

Desistir cedo economiza muito, mas perde equipes: 50 gerações gastam 61% menos candidatos e perdem 7 acertos.
Pelo critério (acertos primeiro), venceu 500 gerações, que não perde nenhum acerto. A economia é pequena (7%),
porque com população 800 isso já são 400.000 candidatos sem melhora. Se o objetivo fosse responder rápido
aceitando perder alguns casos, 200 gerações seria uma boa troca: −2 acertos, −41% de candidatos.

## Quanto confiar nesses números

- **Ruído.** Com 135 execuções e uns 75% de acerto, o desvio padrão da contagem é de umas 5 execuções.
  Diferenças de menos de ~10 acertos (como as do cruzamento ou t = 2 contra o ranking) não são conclusivas.
  As claramente maiores que o ruído: a mutação por vizinhança, o elitismo contra o geracional, os extremos da
  população e a roleta.
- **Interações.** A busca coordenada ajusta um item de cada vez e não testa todas as combinações; pode existir
  uma combinação melhor que ela não visitou.
- **Orçamento.** A configuração foi calibrada para 50.000 candidatos por execução. Com outro orçamento, em
  especial a população, a melhor escolha pode mudar.
- **Tipo de instância.** O treino usou moldes aleatórios em empresas com grau médio 6. Moldes com outra estrutura
  (como a estrela, em que uma posição colabora com todas) podem preferir outra mutação, como já apareceu no
  passo 5.

## Teste nos casos difíceis

Os casos de [data/hard](../data/hard/README.md), que não foram usados na calibração (seed 1, tempo limite de 60 s):

| Caso | Antes da calibração | Depois da calibração |
|---|---|---|
| `case1` (k = 8, n = 100) | equipe em 9.334 candidatos | equipe em 8.910 candidatos (7 ms) |
| `case2` (k = 8, n = 100, sem equipe) | desistiu após 33.518 | desistiu após 406.250 (0,2 s) |
| `case3` (k = 10, n = 300) | equipe em 18.539 candidatos | equipe em 13.013 candidatos (9 ms) |
| `case4` (k = 12, n = 1.000) | desistiu após 40.966 | **equipe em 40.642 candidatos (43 ms)** |
| `case5` (k = 12, n = 3.000) | desistiu após 25.286 | **equipe em 54.890 candidatos (61 ms)** |

A configuração calibrada passou a resolver os dois maiores casos, que a força bruta levaria de 10²⁰ a 10²⁶ anos
para esgotar. No `case2`, que não tem equipe, o algoritmo desiste mais tarde, mas continua sem poder provar nada.
