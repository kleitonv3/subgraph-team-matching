# Experimento com LLM nos casos difíceis (Etapa 4)

Na Etapa 3, três LLMs acertaram os 7 casos pequenos de [../prompt.md](../prompt.md) (até 30 funcionários). Este
experimento repete o teste com os casos difíceis de [data/hard](../../data/hard/README.md), em que a força bruta
não termina em tempo hábil, para ver até onde a LLM vai e como ela erra.

- [prompts/](prompts/): as mensagens, uma por caso e por variação;
- [answers.md](answers.md): o gabarito (não mostre para a LLM);
- [results.md](results.md): o registro dos testes.

## Os casos

| Caso | Molde | Empresa | Tamanho da mensagem | Resposta certa |
|---|---|---|---|---|
| 1 | k = 8, 15 colaborações | n = 100, 320 colaborações | 6 KB | 1 única equipe |
| 2 | o do caso 1 | n = 100, 302 colaborações | 6 KB | SEM SOLUÇÃO (tem atalho: nenhum Arquiteto colaborou com outro) |
| 3 | k = 10, 19 colaborações | n = 300, 914 colaborações | 16 KB | 1 única equipe |
| 4 | k = 12, 28 colaborações | n = 1.000, 3.000 colaborações | 47 KB | 1 única equipe |
| 5 | o do caso 4 | n = 3.000, 9.011 colaborações | 157 KB (uns 80 mil tokens) | 1 única equipe |
| 6 | o do caso 1 | a do caso 1 sem uma colaboração | 6 KB | SEM SOLUÇÃO (sem atalho) |

Não conte para a LLM quais casos não têm equipe nem que cada caso tem uma única equipe.

## Variações

- **Sem código** (`caseN.txt`): a mensagem pede para resolver só raciocinando. Mede a LLM "pura", como na
  Etapa 3.
- **Com código** (`caseN_code.txt`): a mensagem libera escrever e executar código e pede para a LLM dizer se
  usou. Mede a LLM como ela é usada na prática, com ferramentas. Use um modo do chat que consiga executar
  código (no ChatGPT e no Gemini, o chat comum costuma conseguir; no Claude, a execução de código precisa
  estar ligada).

## Como rodar cada teste

1. Abra uma **conversa nova** (sem histórico) e confira qual modelo está selecionado.
2. Abra o arquivo do caso, copie o texto inteiro e envie como uma única mensagem. Para o caso 5, se a
   interface aceitar arquivos, também vale anexar o `.txt` com a mensagem "Resolva o problema do arquivo
   anexo"; anote no registro que foi por anexo.
3. Marque o tempo do envio até o fim da resposta (cronômetro do celular serve).
4. Confira a resposta:
   - **EQUIPE:** rode o `--check` com os nomes na ordem das posições:

     ```sh
     ./bin/teams_bench --check data/hard/case1/pattern.txt --company data/hard/case1/company.txt --team "P25, P19, ..."
     ```

     Ele diz se a equipe é válida e, se não for, qual regra ela viola: papel errado, pessoa repetida ou
     colaboração que não existe (com quantas faltam). Nos casos 2 e 6, qualquer equipe é inventada; o `--check`
     mostra quais colaborações ela "viu" sem existirem.
   - **SEM SOLUÇÃO:** está certo nos casos 2 e 6 e errado nos outros. Nos casos 2 e 6, leia a justificativa:
     no caso 2, o argumento certo é que nenhum Arquiteto colaborou com outro Arquiteto; no caso 6, não existe
     argumento curto, então veja se ela mostra uma busca de verdade ou só afirma.
5. Registre uma linha em [results.md](results.md) e guarde a resposta completa.

Se a interface recusar a mensagem por tamanho, registre isso como resultado ("mensagem recusada"): é um
limite real de usar a LLM nesse problema.

## O que comparar

- **Sem código, por tamanho:** até onde a LLM acerta (caso 1, 3, 4, 5)? Quando erra, a equipe chega perto
  (quantas colaborações faltam)?
- **Casos sem equipe:** ela inventa equipes? No caso 6, a equipe do caso 1 fica a uma colaboração de ser
  válida: a LLM responde essa equipe dizendo que P06–P36 existe? E a diferença entre o caso 2 (com atalho) e
  o caso 6 (sem atalho)?
- **Confiança:** ela declara confiança alta quando erra?
- **Com código:** que programa ela escreve (força bruta simples, busca com poda)? Ele termina? Ela consegue
  afirmar SEM SOLUÇÃO com segurança nos casos 2 e 6?
- **Tempo:** quanto demora cada resposta, comparado com a força bruta e o algoritmo genético
  ([data/hard/README.md](../../data/hard/README.md)).

## Como gerar as mensagens de novo

```sh
make llm-prompts
```

Gera os 12 arquivos de [prompts/](prompts/) a partir de `data/hard`. Para outro molde ou empresa:

```sh
./bin/teams_bench --prompt MOLDE --company EMPRESA [--allow-code] > mensagem.txt
```
