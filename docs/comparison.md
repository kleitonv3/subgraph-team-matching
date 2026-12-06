# Comparação: força bruta × LLM × algoritmo genético

Item 3 da Etapa 4: comparar os três métodos nos casos difíceis de [data/hard](../data/hard/README.md), com
honestidade sobre os resultados negativos.

## Como cada método foi medido

- **Força bruta:** `make hard SOLVER=brute_force`, com tempo limite de 60 s por caso.
- **Algoritmo genético:** a configuração calibrada ([calibration.md](calibration.md)), com 10 execuções por caso
  (seeds 1 a 10) e tempo limite de 60 s:

  ```sh
  for s in 1 2 3 4 5 6 7 8 9 10; do make hard HARD_ARGS="--ga-seed $s"; done
  ```

- **LLMs:** ChatGPT (plano gratuito), Gemini e Claude Sonnet 5.5, uma conversa por caso, sem código e com a
  mensagem colada ([llm/hard/results.md](../llm/hard/results.md)). Os acertos do Gemini com a mensagem anexada
  ficam de fora, porque ele provavelmente executou código por conta própria.

## Resultado por caso

| Caso | Resposta certa | Força bruta (60 s) | Algoritmo genético (10 seeds) | ChatGPT | Gemini | Claude |
|---|---|---|---|---|---|---|
| 1 (n = 100, k = 8) | equipe | tempo limite (7,3 bilhões de candidatos) | 10/10; mediana 8.821 candidatos, 5 ms | ✗ "sem solução" | ✗ "sem solução" | ✓ |
| 2 (n = 100, k = 8) | sem equipe (com atalho) | tempo limite (8,1 bilhões) | desistiu 10/10 (~406 mil candidatos, 0,2 s) | ✓ | ✓ | ✓ |
| 3 (n = 300, k = 10) | equipe | tempo limite (9,4 bilhões) | 10/10; mediana 16.367 candidatos, 13 ms | ✗ "sem solução" | ✗ "sem solução" | ✓ |
| 4 (n = 1.000, k = 12) | equipe | tempo limite (8,5 bilhões) | 9/10; mediana 40.642 candidatos, 53 ms | desistiu | mensagem cortada | ✓ |
| 5 (n = 3.000, k = 12) | equipe | tempo limite (8,4 bilhões) | 8/10; mediana 41.658 candidatos, 86 ms | desistiu | mensagem cortada | ✓ (~3 min) |
| 6 (n = 100, k = 8) | sem equipe (sem atalho) | tempo limite (8,7 bilhões) | desistiu 10/10 (~406 mil candidatos, 0,2 s) | ✓ (argumento falso) | ✓ | ✓ |

As medianas do algoritmo genético são das execuções que acharam a equipe. As do caso 4 vão de 29.648 a
261.802 candidatos (38 a 331 ms), e as do caso 5 de 34.344 a 121.722 (48 a 234 ms).

Nos casos 2 e 6, "desistiu" quer dizer que o algoritmo genético parou por estagnação (500 gerações sem melhorar)
sem achar equipe, o que não prova que ela não existe.

## Comparação por critério

**Encontrar a equipe (casos 1, 3, 4 e 5).**
- Força bruta: nenhuma em 60 s. Ela testa os candidatos em ordem e levaria de ~125 dias (caso 1) a ~8 × 10²⁵
  anos (caso 5) para chegar à única equipe.
- Algoritmo genético: 37 de 40 execuções, sempre em menos de 0,4 s (mediana de 5 ms no caso 1 a 86 ms no caso
  5). As 3 falhas (uma no caso 4 e duas no caso 5) desistiram por estagnação em ~0,5 s; rodar de novo com outra
  seed resolve.
- LLMs: o Claude achou as 4 equipes (o caso 5 levou uns 3 minutos). O ChatGPT e o Gemini não acharam nenhuma:
  nos casos 1 e 3, responderam que não havia equipe; nos casos 4 e 5, o ChatGPT desistiu e o Gemini nem recebeu
  a mensagem inteira.

**Provar que não existe equipe (casos 2 e 6).**
- Força bruta: é o único método com garantia, mas precisaria testar todos os 7,5 × 10¹⁵ candidatos, uns 1,4 ano
  em cada caso.
- Algoritmo genético: nunca prova. Nos dois casos ele desiste depois de uns 400 mil candidatos (~0,2 s) e responde
  "nenhuma equipe encontrada", a mesma resposta das falhas dos casos 4 e 5.
- LLMs: as três acertaram o caso 2, que tem uma prova curta. No caso 6, sem prova curta, o Gemini e o Claude
  deram provas corretas, e o ChatGPT acertou a conclusão com um argumento falso.

**Garantia e confiança.**
- Força bruta: a resposta, quando vem, está sempre certa, inclusive "sem solução".
- Algoritmo genético: quando acha, a equipe é válida (o programa confere); quando não acha, não se sabe se é
  porque não existe ou porque ele desistiu cedo.
- LLMs: a resposta precisa ser conferida. O ChatGPT e o Gemini declararam 99% a 100% de confiança tanto nos
  acertos quanto nos erros; o Claude declarou de 93% a 99% e acertou todos, mas nada garante que acertaria de
  novo.

**Custo e limites práticos.**
- Força bruta e algoritmo genético leem a empresa de 3.000 funcionários direto do arquivo, sem limite de tamanho.
- LLMs: a mensagem do caso 5 tem 157 KB (uns 80 mil tokens). O Gemini não a recebeu inteira nem por anexo, e o
  ChatGPT a transformou em anexo. Cada resposta levou de segundos a minutos.

**Reprodutibilidade.**
- Força bruta e algoritmo genético: o mesmo comando e a mesma seed dão sempre o mesmo resultado.
- LLMs: cada caso foi testado uma vez em cada modelo; repetir pode dar outra resposta.

## O que torna esses casos difíceis

Os casos foram construídos para ser difíceis para a força bruta, e são: o número de candidatos cresce como
n!/(n − k)!. Mas essa dificuldade vem do jeito de buscar, não do problema em si. O script de conferência usado
para montar o gabarito ([data/hard/README.md](../data/hard/README.md)) também é uma busca exata, só que com poda:
ele escolhe uma posição por vez e descarta o candidato parcial assim que falta uma colaboração. Mesmo escrito
em Python, ele resolve os 6 casos em menos de 0,01 s cada, incluindo provar que os casos 2 e 6 não têm equipe.
É a mesma ideia que o Claude descreveu nos casos 3 e 5: começar pela parte mais restrita do molde.

## Resultados negativos

- **O item 1 foi atingido só em parte.** Os casos ficaram fora do alcance da força bruta e de duas das três
  LLMs, mas o Claude resolveu todos, inclusive o maior.
- **O algoritmo genético falhou em 3 de 40 execuções** nos casos com equipe, e nunca consegue afirmar que uma
  equipe não existe.
- **A força bruta não resolveu nenhum caso** no tempo limite.
- **A confiança declarada pelas LLMs não indica se a resposta está certa.**
