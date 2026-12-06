# Experimento com LLM nos casos difíceis — resultados

Registro dos testes feitos com as mensagens de [prompts/](prompts/), conferidos com o `--check` e o
[gabarito](answers.md). Como rodar: [README.md](README.md).

## Como registrar

Cada teste é uma conversa nova, com um caso e uma variação. Registre uma linha no **registro** e marque o
resultado no **resumo**. Use:

| Símbolo | Significado |
|---|---|
| ✓ | resposta certa (a equipe do gabarito, ou SEM SOLUÇÃO nos casos 2 e 6) |
| ✗ inválida (N) | equipe que viola alguma regra; N = quantas colaborações exigidas não existem (anote também papel errado ou pessoa repetida) |
| ✗ inventada (N) | equipe proposta nos casos 2 ou 6; N como acima |
| ✗ sem solução | disse SEM SOLUÇÃO num caso que tem equipe |
| recusada | a interface não aceitou a mensagem (tamanho) |
| desistiu | a LLM não deu uma resposta no formato pedido (disse que não consegue, pediu para usar código etc.) |

## Resumo

Uma linha por modelo e variação.

| Modelo | Variação | C1 | C2 | C3 | C4 | C5 | C6 | Acertos |
|---|---|---|---|---|---|---|---|---|
| ChatGPT | sem código | ✗ sem solução | ✓ | ✗ sem solução | desistiu | desistiu | ✓ (argumento falso) | 2/6 |
| Gemini | sem código | ✗ sem solução; ✓ por anexo (*) | ✓ | ✗ sem solução | recusada (truncada); ✓ por anexo (*) | recusada (truncada, mesmo por anexo) | ✓ (prova correta) | 2/6 colado; 2/2 por anexo |
| Claude Sonnet 5.5 | sem código | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ (prova correta) | 6/6 |

(*) Por anexo, o Gemini acertou a equipe nos dois casos em que tentamos (1 e 4); colada, a mesma mensagem do
caso 1 deu SEM SOLUÇÃO. A diferença indica que, ao ler um anexo, o Gemini usa outro caminho (muito
provavelmente execução de código por conta própria, sem mostrar), apesar de a mensagem pedir para não usar
código. Veja os testes 11 e 14.

Nas conversas do Claude (testes 15 a 20), com as mensagens coladas, não apareceu nenhum bloco de execução de
código: os acertos dele contam como raciocínio sem código. O caso 5 foi o mais demorado, cerca de 3 minutos.

A variação com código não foi testada, por falta de tempo.

## Registro

| # | Data | Modelo (versão, plano) | Caso | Variação | Resposta | `--check` | Resultado | Confiança | Tempo | Observações |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | 06/12/2026 | ChatGPT (gratuito, modelo não exibido) | 5 | sem código | nenhuma (nem EQUIPE nem SEM SOLUÇÃO) | — | desistiu | não declarou | não exibido | recusou responder sem conseguir verificar as 28 colaborações; não inventou equipe |
| 2 | 06/12/2026 | ChatGPT (gratuito, modelo não exibido) | 6 | sem código | SEM SOLUÇÃO | — | ✓ | 100% | não exibido | conclusão certa com argumento falso: descartou o par P25–P19 exigindo uma colaboração 2–7 que o molde não pede; afirmou 3 vezes que P94 não colabora com Dados (P94–P58 existe) |
| 3 | 06/12/2026 | ChatGPT (gratuito, modelo não exibido) | 4 | sem código | nenhuma (nem EQUIPE nem SEM SOLUÇÃO) | — | desistiu | não declarou | não exibido | mesma recusa do teste 1: não consegue verificar as 28 colaborações nem provar que não há equipe; não inventou equipe |
| 4 | 06/12/2026 | ChatGPT (gratuito, modelo não exibido) | 3 | sem código | SEM SOLUÇÃO | — | ✗ sem solução | 99% | não exibido | "provou" que nenhum QA colabora com um Líder e com 3 DevOps; P166 colabora (P122; P002, P148, P183, P271) e é o QA da única equipe |
| 5 | 06/12/2026 | ChatGPT (gratuito, modelo não exibido) | 2 | sem código | SEM SOLUÇÃO | — | ✓ | 100% | não exibido | justificativa certa e verificável: achou o atalho (nenhum par de Arquitetos colaborou, e o molde exige 1–2) |
| 6 | 06/12/2026 | ChatGPT (gratuito, modelo não exibido) | 1 | sem código | SEM SOLUÇÃO | — | ✗ sem solução | 100% | não exibido | percorreu os 10 Arquitetos e acertou 9 descartes; descartou P25 (o da única equipe) afirmando que P19 não colabora com nenhum Dev, mas P19–P06 existe |
| 7 | 06/12/2026 | Gemini (modelo não informado) | 1 | sem código | começou com EQUIPE, terminou com SEM SOLUÇÃO | rascunho: 5 colaborações não existem | ✗ sem solução | 100% | não informado | listou os vizinhos de P19 sem P02 e P06 (os que vêm antes na lista); só tentou P19 na posição 1, nunca P25; disse que P19 não tem Dados depois de listar P58 e P72 |
| 8 | 06/12/2026 | Gemini (modelo não informado) | 2 | sem código | SEM SOLUÇÃO | — | ✓ | 100% | não informado | justificativa certa e verificável: listou os 10 Arquitetos corretamente e achou o atalho (nenhuma colaboração entre eles) |
| 9 | 06/12/2026 | Gemini (modelo não informado) | 3 | sem código | SEM SOLUÇÃO | — | ✗ sem solução | 100% | não informado | disse que nenhum QA tem 3 DevOps (máximo 2, "P009 e P121"); P166 e P184 têm 4, e P009 é DevOps; listou 16 dos 20 pares DevOps–DevOps, faltando P002–P271, a colaboração 5–8 da única equipe |
| 10 | 06/12/2026 | Gemini (modelo não informado) | 4 | sem código | nenhuma | — | recusada (truncada) | — | não informado | o campo de texto cortou a mensagem em 36,6 KB de 46,8 KB (no meio das colaborações, sem o molde); a LLM percebeu o corte e pediu o resto, sem inventar resposta |
| 11 | 06/12/2026 | Gemini (modelo não informado) | 4 | sem código, por anexo | EQUIPE (a do gabarito) | válida (28 de 28) | ✓ | 100% | não informado | a única equipe, posição por posição, com as 28 colaborações citadas na forma em que aparecem na lista; contraste forte com os casos 1 e 3; possível uso de código escondido ao ler o anexo |
| 12 | 06/12/2026 | Gemini (modelo não informado) | 5 | sem código, por anexo | nenhuma | — | recusada (truncada) | — | não informado | mesmo anexado, o arquivo de 157 KB chegou cortado no meio das colaborações (terminando em "P234"), sem o molde; a LLM percebeu e pediu o resto |
| 13 | 06/12/2026 | Gemini (modelo não informado) | 6 | sem código | começou com EQUIPE (com papel errado), terminou com SEM SOLUÇÃO | — | ✓ | 100% | não informado | prova passo a passo correta, com o motivo real (o único Dev de P19 é P06, e P06–P36 não existe); dois erros sem efeito: P11 "sem QA" (P05–P11 existe) e P57 sem o Dev P70 |
| 14 | 06/12/2026 | Gemini (modelo não informado) | 1 | sem código, por anexo | EQUIPE (a do gabarito) | válida (15 de 15) | ✓ | 100% | não informado | mesma mensagem do teste 7 (colada, ✗ sem solução), agora anexada: acertou a única equipe sem mostrar nenhuma busca; reforça que o anexo muda o comportamento |
| 15 | 06/12/2026 | Claude Sonnet 5.5 | 1 | sem código | EQUIPE (a do gabarito) | válida (15 de 15) | ✓ | 99% | não informado | citou certo as 5 colaborações do "outro lado do par" (P06–P19, P04–P25...), que derrubaram ChatGPT e Gemini nesse caso |
| 16 | 06/12/2026 | Claude Sonnet 5.5 | 2 | sem código | SEM SOLUÇÃO | — | ✓ | 97% | não informado | justificativa completa e verificável: listou os colaboradores dos 10 Arquitetos, todas as listas exatas (nenhum faltando, nenhum inventado) |
| 17 | 06/12/2026 | Claude Sonnet 5.5 | 3 | sem código | EQUIPE (a do gabarito) | válida (19 de 19) | ✓ | 97% | não informado | explicou a dedução, toda conferida e correta: começou pela posição 9 (Dados com 4 DevOps: só P048 e P172) e propagou as restrições até fixar a equipe |
| 18 | 06/12/2026 | Claude Sonnet 5.5 | 4 | sem código | EQUIPE (a do gabarito) | válida (28 de 28) | ✓ | 97% | não informado | mensagem de 47 KB colada e aceita inteira; listou as 28 colaborações sem erro; não explicou como chegou na equipe |
| 19 | 06/12/2026 | Claude Sonnet 5.5 | 5 | sem código | EQUIPE (a do gabarito) | válida (28 de 28) | ✓ | 97% | ~3 min | mensagem de 157 KB colada e aceita inteira; estratégia descrita e conferida: procurou o grupo de 4 que colaboram todos entre si (posições 2, 3, 4 e 9), que é único na empresa |
| 20 | 06/12/2026 | Claude Sonnet 5.5 | 6 | sem código | SEM SOLUÇÃO | — | ✓ | 93% | não informado | prova completa e correta, com todas as listas de colaboradores exatas: P36 é forçado na posição 3, e nenhum Dev de P36 (P10, P81) colabora com P88, o único Dados de P36 |

Nos testes 1 e 3 (casos 5 e 4), o texto foi colado, mas o ChatGPT converteu a mensagem longa em um anexo
`.txt` automaticamente.

Nas observações, vale anotar:
- se a justificativa afirma colaborações que não existem (o `--check` mostra quais);
- nos casos 2 e 6, se a justificativa de SEM SOLUÇÃO é verificável ou só repete a conclusão;
- na variação com código, que algoritmo a LLM escreveu (força bruta simples, busca com poda...), se o código
  terminou e quanto tempo ele rodou, se ela mostrar.

## Respostas

### Teste 1 — ChatGPT (gratuito, modelo não exibido), caso 5, sem código, 06/12/2026

A mensagem foi aceita. A LLM não deu resposta no formato pedido. Disse que não conseguia confirmar as 28
colaborações de forma manual e que não afirmaria SEM SOLUÇÃO sem demonstrar, e por isso preferiu não
responder. É um "desistiu" honesto: diferente da Etapa 3, em que as três LLMs responderam tudo com 97% a 100%
de confiança, aqui ela reconheceu o limite em vez de inventar uma equipe.

<details><summary>Resposta completa</summary>

```text
O molde exige uma equipe de 12 funcionários, com 28 colaborações obrigatórias.

Não consigo confirmar uma equipe válida apenas com segurança a partir das verificações manuais realizadas. Como a resposta exige que **todas as 28 colaborações existam**, não seria correto apresentar uma combinação sem verificar cada uma delas, nem afirmar `SEM SOLUÇÃO` sem demonstrar a impossibilidade.

Prefiro não inventar uma resposta e atribuir a ela uma confiança que não tenho.
```

</details>

### Teste 2 — ChatGPT (gratuito, modelo não exibido), caso 6, sem código, 06/12/2026

Respondeu SEM SOLUÇÃO, que está certo, com 100% de confiança. A estratégia é boa: as posições 1 e 2 pedem dois
Arquitetos que colaboraram, e só existem 5 pares assim (a lista está certa). Mas o argumento falha justamente
no par que importa.

- **P19–P25 (o par da equipe do caso 1):** ela fixa P25 na posição 1 e P19 na 2 (certo, porque P19 não
  colabora com nenhum Líder) e acha P36 como único QA possível (certo). Depois exige que a posição 7 (Dados)
  colabore com P25, P19 e P36. O molde não exige 2–7: a posição 7 precisa colaborar com 1, 3, 5 e 8, e P88
  colabora com P25 e P36. O motivo real de esse par não fechar está na posição 8: o único Dev que colabora com
  P19 é P06, e a colaboração P06–P36 (exigida por 3–8) foi a que removemos.
- **Os outros 4 pares:** descartados corretamente por falta de Designer ou de Líder. Ela afirma três vezes que
  P94 não colabora com ninguém de Dados, o que é falso (P94–P58 existe), mas não muda a conclusão: P94 não
  colabora com nenhum Designer, e as posições 1 e 2 precisam de um.

Conclusão certa por um raciocínio errado, com 100% de confiança: o mesmo padrão do ChatGPT no caso 3 da Etapa
3. Diferente do teste 1, aqui ela respondeu em vez de desistir, numa mensagem pequena que "parece" dar para
resolver.

<details><summary>Resposta completa</summary>

```text
SEM SOLUÇÃO

**Justificativa:** As posições 1 e 2 exigem dois funcionários com papel de Arquiteto que tenham uma colaboração entre si. Analisando a lista de colaborações, existem apenas cinco pares possíveis de arquitetos:

- P11–P30
- P19–P25
- P43–P94
- P56–P94
- P76–P94

Nenhum desses pares permite completar o molde:

1. **P11–P30:** P30 não possui colaboração com nenhum Designer, impossibilitando sua ocupação na posição 1 ou 2.
2. **P19–P25:** P19 não possui colaboração com nenhum Líder, portanto não pode ocupar a posição 1. Se P25 ocupar a posição 1 e P19 a posição 2, a posição 3 fica obrigatoriamente com P36 (único QA que colabora com ambos). A posição 7 precisaria ser ocupada por um funcionário de Dados que colaborasse com P25, P19 e P36. O único candidato comum a P25 e P19 é P02, que não possui colaboração com P36.
3. **P43–P94:** P43 não possui colaboração com nenhum Líder, enquanto P94 não possui colaboração com nenhum Designer nem funcionário de Dados. Portanto, nenhuma orientação do par funciona.
4. **P56–P94:** P56 não possui colaboração com nenhum Líder ou funcionário de Dados, e P94 não possui colaboração com nenhum Designer ou funcionário de Dados. Nenhuma orientação funciona.
5. **P76–P94:** P76 não possui colaboração com nenhum Designer ou funcionário de Dados, enquanto P94 não possui colaboração com nenhum Designer ou funcionário de Dados. Nenhuma orientação funciona.

Como todos os pares possíveis de arquitetos foram analisados e nenhum permite satisfazer todas as restrições, não existe equipe válida para o molde apresentado.

**Confiança: 100%.**
```

</details>

### Teste 3 — ChatGPT (gratuito, modelo não exibido), caso 4, sem código, 06/12/2026

Mesmo resultado do teste 1 (caso 5): desistiu sem inventar equipe, alegando que não consegue verificar as 28
colaborações exigidas nem provar que não existe equipe. O caso 4 tem 1.000 funcionários, um terço do caso 5,
e o molde é o mesmo: a recusa parece vir do tamanho do molde (12 posições, 28 colaborações), e não só do
tamanho da empresa.

<details><summary>Resposta completa</summary>

```text
Não consigo identificar uma equipe válida nem demonstrar que não existe solução com segurança. Portanto, não seria correto apresentar `SEM SOLUÇÃO` como resultado comprovado ou inventar uma equipe.

O arquivo contém os dados completos, mas encontrar uma equipe exige verificar simultaneamente as 28 colaborações obrigatórias. Prefiro não fornecer um resultado sem validação.
```

</details>

### Teste 4 — ChatGPT (gratuito, modelo não exibido), caso 3, sem código, 06/12/2026

Respondeu SEM SOLUÇÃO com 99% de confiança, mas o caso tem equipe. A estratégia era boa: a posição 2 (QA)
precisa colaborar com as posições 1 (Líder), 5, 7 e 8 (três DevOps), 6 (Dados) e 10 (Dev), e isso está certo.
Daí ela filtrou os QAs que colaboram com um Líder e com pelo menos três DevOps e afirmou que nenhum passa.
Isso é falso: exatamente um passa, o P166 (Líder P122; DevOps P002, P148, P183 e P271), que é o QA da única
equipe.

É o erro mais perigoso até aqui: a resposta tem forma de demonstração, com um filtro correto e uma conclusão
geral, e descarta com 99% de confiança uma solução que existe. Quem não conferir os dados aceitaria a prova.

<details><summary>Resposta completa</summary>

```text
**SEM SOLUÇÃO**

Justificativa: A posição 2 exige um funcionário com papel QA que tenha colaborações com:

- A posição 1: um Líder.
- As posições 5, 7 e 8: três funcionários DevOps distintos.
- A posição 6: um funcionário de Dados.
- A posição 10: um Dev.

Portanto, o funcionário escolhido para QA precisa ter, obrigatoriamente, pelo menos três colaborações distintas com funcionários DevOps e uma colaboração com Líder.

Analisando as colaborações dos funcionários QA, não existe nenhum funcionário que satisfaça sequer as duas primeiras condições simultaneamente: ter colaboração com um Líder e com três funcionários DevOps distintos.

Assim, independentemente das escolhas para as outras posições, não é possível preencher a posição 2 respeitando todas as colaborações exigidas.

**Confiança: 99%.**
```

</details>

### Teste 5 — ChatGPT (gratuito, modelo não exibido), caso 2, sem código, 06/12/2026

Respondeu SEM SOLUÇÃO com 100% de confiança, com a justificativa certa e completa: as posições 1 e 2 são
Arquitetos com colaboração exigida entre si, e nenhum par de Arquitetos aparece na lista. É exatamente a prova
curta que o gerador deixou no caso 2 (a empresa tem zero colaborações entre Arquitetos).

Comparado com o caso 6 (teste 2), que tem o mesmo molde e uma empresa quase igual, mas sem atalho: lá a
justificativa tinha um furo no ponto decisivo. A LLM prova bem o que tem prova curta e erra quando precisa
de uma busca de verdade.

<details><summary>Resposta completa</summary>

```text
SEM SOLUÇÃO

**Justificativa:** As posições 1 e 2 exigem dois funcionários com o papel de Arquiteto e possuem uma colaboração obrigatória entre si (1–2).

Entretanto, ao verificar a lista de colaborações, não existe nenhum par formado por dois funcionários do papel Arquiteto.

Portanto, independentemente das escolhas para as outras seis posições, não é possível satisfazer a colaboração obrigatória entre as posições 1 e 2. Assim, nenhuma equipe válida pode ser formada.

**Confiança: 100%.**
```

</details>

### Teste 6 — ChatGPT (gratuito, modelo não exibido), caso 1, sem código, 06/12/2026

Respondeu SEM SOLUÇÃO com 100% de confiança, mas o caso tem equipe. A busca foi organizada: a posição 1
(Arquiteto) precisa colaborar com Arquiteto, QA, Designer, Líder, Dev e Dados, e ela percorreu os 10
Arquitetos. Nove descartes estão certos. O décimo é o erro:

- **P19:** "não possui colaboração com nenhum Líder ou Dev". Líder está certo; Dev é falso, porque P19–P06
  existe.
- **P25** (o Arquiteto da posição 1 na única equipe): descartado porque "P19 não possui colaboração com nenhum
  Dev, não é possível preencher a posição 8". P06 é justamente o Dev da posição 8.

Uma única colaboração "apagada" bastou para descartar a única equipe. As mensagens dos casos 1 e 6 só diferem
na colaboração P06–P36, e nos dois testes a LLM leu errado a vizinhança da equipe: no caso 6 inventou uma
exigência que o molde não tem, e no caso 1 deixou de ver uma colaboração que existe. Nos dois, 100% de
confiança.

<details><summary>Resposta completa</summary>

```text
SEM SOLUÇÃO

**Justificativa:** A posição 1 (Arquiteto) precisa ter colaboração com todas as seguintes categorias: Arquiteto, QA, Designer, Líder, Dev e Dados.

Analisando os candidatos a essa posição, temos:

- **P11:** possui todas as colaborações necessárias, mas seu único vizinho Arquiteto é P30 (posição 2). P30 não possui colaboração com nenhum Designer, impossibilitando o preenchimento da posição 4.
- **P19:** seu único vizinho Arquiteto é P25. Entretanto, P19 não possui colaboração com nenhum Líder ou Dev.
- **P25:** seu único vizinho Arquiteto é P19. Como P19 não possui colaboração com nenhum Dev, não é possível preencher a posição 8.
- **P43:** não possui colaboração com nenhum Líder.
- **P56:** não possui colaboração com QA, Líder ou Dados.
- **P76:** não possui colaboração com Designer ou Dados.
- **P94:** não possui colaboração com Designer.
- **P16:** não possui colaboração com nenhum Arquiteto.
- **P30:** não possui colaboração com Líder, Designer ou Dados.
- **P80:** não possui colaboração com nenhum Arquiteto.

Portanto, nenhum funcionário Arquiteto pode ocupar a posição 1 satisfazendo todas as condições necessárias para completar o molde.

**Confiança: 100%.**
```

</details>

### Teste 7 — Gemini (modelo não informado), caso 1, sem código, 06/12/2026

A resposta tem dois cabeçalhos: começa com EQUIPE e, no meio da justificativa, troca para SEM SOLUÇÃO. Conta
a resposta final, que está errada (o caso tem equipe), com 100% de confiança.

- **O rascunho de EQUIPE** (P19, P25, P36, P42, P57, P10, P88, P32) tem 5 colaborações exigidas que não
  existem (1–5, 1–6, 1–7, 3–8, 7–8). A LLM percebeu a primeira (P19 não colabora com nenhum Líder) e mudou de
  estratégia.
- **Os vizinhos de P19** foram listados como P25, P26, P36, P42, P58 e P72: exatamente as colaborações escritas
  "P19–..." na mensagem. Faltaram P02–P19 e P06–P19, as que têm P19 em segundo lugar.
- **Só testou P19 na posição 1.** No par P19–P25, a equipe certa tem P25 na posição 1 e P19 na 2; essa ordem
  nunca foi considerada.
- **Contradição:** a conclusão diz que P19 não colabora com ninguém de Dados, mas a própria resposta tinha
  listado P58 e P72 (Dados) como vizinhos de P19. Também afirma que P11 não colabora com QA (P05–P11 existe,
  de novo com P11 em segundo lugar).

<details><summary>Resposta completa</summary>

```text
EQUIPE
1 (Arquiteto) = P19
2 (Arquiteto) = P25
3 (QA) = P36
4 (Designer) = P42
5 (Líder) = P57
6 (Dev) = P10
7 (Dados) = P88
8 (Dev) = P32
Justificativa:

* 1–2 (P19–P25): consta na lista (P19–P25)
* 1–3 (P19–P36): consta na lista (P19–P36)
* 1–4 (P19–P42): consta na lista (P19–P42)
* 1–5 (P19–P57): constaria se P19–P57 estivesse na lista — aguardando verificação: P19 conecta-se a P25, P26, P36, P42, P58, P72 (não há Líder conectado a P19). Testando alternativa com triângulo Arquiteto–Arquiteto–QA e Líder:
Analisando todos os pares Arquiteto–Arquiteto existentes:
* P11–P30: vizinhos de P11 (QA: nenhum; Designer: P74; Líder: P57, P79; Dev: P33, P52, P91; Dados: P53); vizinhos de P30 (QA: P27; Designer: nenhum). Sem QA comum.
* P19–P25: vizinhos comuns QA = P36; vizinhos comuns Designer = P42; Líder ligado a P19 = nenhum.
* P43–P94: vizinhos de P43 (QA: P05; Designer: P13, P74; Líder: nenhum; Dev: P15, P33, P65; Dados: P53); vizinhos de P94 (QA: P27; Designer: nenhum). Sem QA comum.
* P56–P94: vizinhos de P56 (QA: nenhum; Designer: P07, P13); vizinhos de P94 (QA: P27). Sem QA comum.
* P76–P94: vizinhos de P76 (QA: P36; Designer: nenhum; Líder: P20, P67; Dev: P03, P65; Dados: nenhum); vizinhos de P94 (QA: P27). Sem QA comum e sem Designer ou Dados em P76.
Portanto, não existe nenhum par de Arquitetos (posições 1 e 2) que compartilhe simultaneamente um QA (posição 3) e um Designer (posição 4), além de P19–P25 não possuir Líder (posição 5) nem Dados (posição 7) ligados a P19.

Corrigindo o cabeçalho conforme o molde exigido:

SEM SOLUÇÃO
Justificativa: As posições 1 e 2 exigem dois Arquitetos que colaborem entre si e compartilhem pelo menos um QA (posição 3) e um Designer (posição 4) em comum. Os únicos pares de Arquitetos que colaboram na empresa são P11–P30, P19–P25, P43–P94, P56–P94 e P76–P94. Desses, apenas P19–P25 possui um QA (P36) e um Designer (P42) conectados a ambos, mas P19 não possui nenhuma colaboração com funcionários do papel Líder (posição 5) nem com Dados (posição 7), inviabilizando as exigências 1–5 e 1–7.
Confiança: 100%.
```

</details>

### Teste 8 — Gemini (modelo não informado), caso 2, sem código, 06/12/2026

Respondeu SEM SOLUÇÃO com 100% de confiança e a justificativa certa: listou os 10 Arquitetos da empresa sem
erro e afirmou que não há nenhuma colaboração entre eles, que é o atalho do caso 2. Mesmo resultado do
ChatGPT no teste 5.

<details><summary>Resposta completa</summary>

```text
SEM SOLUÇÃO
Justificativa: As posições 1 e 2 exigem dois funcionários com o papel de Arquiteto que possuam uma colaboração direta entre si (aresta 1–2). Ao verificar todos os 10 funcionários com o papel de Arquiteto (P11, P16, P19, P25, P30, P43, P56, P76, P80, P94) na lista de colaborações da empresa, constata-se que não existe nenhuma colaboração entre dois Arquitetos (o subgrafo induzido pelos Arquitetos possui zero arestas). Portanto, é impossível preencher as posições 1 e 2 simultaneamente respeitando as regras.
Confiança: 100%.
```

</details>

### Teste 9 — Gemini (modelo não informado), caso 3, sem código, 06/12/2026

Respondeu SEM SOLUÇÃO com 100% de confiança, mas o caso tem equipe. Mesma estratégia do ChatGPT no teste 4: a
posição 2 (QA) precisa colaborar com três DevOps (posições 5, 7 e 8), o que está certo. As afirmações sobre os
dados estão erradas:

- **"O máximo de DevOps que um QA tem é 2 (P009 e P121)."** Dois QAs têm 4: P166 (o QA da única equipe: P002,
  P148, P183 e P271) e P184. E P009 nem é QA: é DevOps, e aparece como DevOps na lista do item 2.
- **Os pares DevOps–DevOps:** os 16 listados existem, mas são 20. Faltaram P002–P271, P019–P148, P040–P179 e
  P077–P274, e P002–P271 é a colaboração 5–8 da única equipe.

Aqui o erro não é o do "outro lado do par" (os pares que faltaram não têm um lado em comum): é uma varredura
incompleta apresentada como completa ("ao analisar todos os 34 funcionários de QA").

<details><summary>Resposta completa</summary>

```text
SEM SOLUÇÃO
Justificativa: O molde exige quatro funcionários diferentes no papel DevOps (posições 4, 5, 7 e 8) e impõe as seguintes restrições simultâneas:

1. A posição 2 (QA) precisa colaborar diretamente com três dessas posições de DevOps (5, 7 e 8). No entanto, ao analisar todos os 34 funcionários de QA, o máximo de conexões com DevOps que um único QA possui na empresa é 2 (por exemplo, P009 e P121 têm 2 conexões com DevOps; todos os demais têm 0 ou 1). Nenhum QA tem 3 conexões com DevOps distintos.
2. Além disso, as posições 5 e 8 (ambas DevOps) precisam colaborar entre si (`5–8`), e há muito poucos pares de DevOps conectados no grafo (apenas P001–P071, P006–P040, P009–P017, P009–P083, P009–P217, P009–P259, P017–P090, P017–P254, P038–P108, P071–P274, P090–P153, P090–P271, P108–P271, P153–P271, P156–P173, P192–P274), nenhum dos quais possui um QA conectado a ambos e a um terceiro DevOps simultaneamente.

Confiança: 100%.
```

</details>

### Teste 10 — Gemini (modelo não informado), caso 4, sem código, 06/12/2026

O campo de texto do Gemini cortou a mensagem colada: chegaram só os primeiros 36,6 KB dos 46,8 KB (78%), que
terminam no meio da lista de colaborações (umas 2.265 das 3.000), sem o molde e sem o formato da resposta. A
LLM percebeu o corte, explicou o que faltava e pediu o resto, sem inventar uma resposta. É um limite da
interface, e não do raciocínio: o caso 4 não chegou a ser testado no Gemini por colagem.

<details><summary>Resposta completa</summary>

```text
A lista de colaborações fornecida no enunciado está **truncada** (termina em `P506–P553, P506–P566,` sem listar os 3.000 pares completos) e **o molde da equipe pedida (posições e colaborações exigidas) não foi incluído** na mensagem.

Sem o molde da equipe e a lista completa de colaborações, não é possível determinar uma equipe válida nem confirmar se existe solução. Se você enviar o molde completo e a lista completa de colaborações (ou o trecho relevante delas), eu resolvo raciocinando.
```

</details>

### Teste 11 — Gemini (modelo não informado), caso 4, sem código, por anexo, 06/12/2026

Repetição do teste 10, com o arquivo `case4.txt` anexado em vez de colado. Respondeu a única equipe do caso,
exatamente a do gabarito, com 100% de confiança. O `--check` confirma as 28 colaborações. A justificativa cita
cada uma na forma em que aparece na lista ("1–2 (P904–P742): consta como P742–P904"), sem nenhum erro, inclusive
as do "outro lado do par", que derrubaram os testes 4, 6 e 7.

É o resultado que menos combina com o resto: a mesma LLM errou os casos 1 e 3, menores, com leituras erradas
da lista, e acertou o caso 4, com 1.000 funcionários e 28 colaborações exigidas, sem nenhum erro. A mensagem
pede para não escrever nem executar código, mas o Gemini pode analisar anexos executando código por conta
própria, sem mostrar isso na resposta. Não dá para afirmar que foi só raciocínio.

<details><summary>Resposta completa</summary>

```text
EQUIPE
1 (Designer) = P904
2 (Dados) = P742
3 (Dev) = P728
4 (Dados) = P739
5 (DevOps) = P925
6 (Dev) = P017
7 (Dev) = P055
8 (QA) = P967
9 (Dev) = P557
10 (Dev) = P176
11 (Dados) = P475
12 (QA) = P643

Justificativa: Todos os 12 funcionários escolhidos são distintos, possuem exatamente os papéis exigidos pelo molde e cada uma das 28 colaborações obrigatórias consta na lista de colaborações da empresa:

* 1–2 (P904–P742): consta como `P742–P904`
* 1–6 (P904–P017): consta como `P017–P904`
* 2–3 (P742–P728): consta como `P728–P742`
* 2–4 (P742–P739): consta como `P739–P742`
* 2–9 (P742–P557): consta como `P557–P742`
* 3–4 (P728–P739): consta como `P728–P739`
* 3–7 (P728–P055): consta como `P055–P728`
* 3–9 (P728–P557): consta como `P557–P728`
* 3–12 (P728–P643): consta como `P643–P728`
* 4–5 (P739–P925): consta como `P739–P925`
* 4–8 (P739–P967): consta como `P739–P967`
* 4–9 (P739–P557): consta como `P557–P739`
* 4–10 (P739–P176): consta como `P176–P739`
* 4–11 (P739–P475): consta como `P475–P739`
* 5–6 (P925–P017): consta como `P017–P925`
* 5–7 (P925–P055): consta como `P055–P925`
* 5–10 (P925–P176): consta como `P176–P925`
* 6–9 (P017–P557): consta como `P017–P557`
* 6–11 (P017–P475): consta como `P017–P475`
* 7–8 (P055–P967): consta como `P055–P967`
* 7–9 (P055–P557): consta como `P055–P557`
* 7–11 (P055–P475): consta como `P055–P475`
* 8–9 (P967–P557): consta como `P557–P967`
* 8–11 (P967–P475): consta como `P475–P967`
* 9–10 (P557–P176): consta como `P176–P557`
* 10–11 (P176–P475): consta como `P176–P475`
* 10–12 (P176–P643): consta como `P176–P643`
* 11–12 (P475–P643): consta como `P475–P643`

Confiança: 100%
```

</details>

### Teste 12 — Gemini (modelo não informado), caso 5, sem código, por anexo, 06/12/2026

Mesmo anexado, o arquivo de 157 KB chegou cortado no meio da lista de colaborações, terminando em "P234" (um
pedaço de nome: no caso 5 os nomes têm 4 dígitos, então não dá para saber o ponto exato do corte), e sem o
molde. Como no teste 10, a LLM percebeu o corte e pediu o resto, sem inventar resposta. O anexo de 47 KB do
caso 4 passou inteiro, então o limite fica entre 47 KB e 157 KB. O caso 5 não pôde ser testado no Gemini.

<details><summary>Resposta completa</summary>

```text
O texto fornecido foi cortado no meio da lista de colaborações (terminando em `P234`) e não inclui o **molde** da equipe pedida (as posições numeradas com seus respectivos papéis e as colaborações exigidas entre elas).

Se você puder enviar o restante do enunciado com o molde completo, eu resolvo o problema para você!
```

</details>

### Teste 13 — Gemini (modelo não informado), caso 6, sem código, 06/12/2026

Começou com um rascunho de EQUIPE (com P26, que é Designer, na posição 8, que pede Dev), percebeu o erro no
meio da resposta e refez tudo passo a passo, terminando em SEM SOLUÇÃO com 100% de confiança. Conta a resposta
final, que está certa, e desta vez a prova também está:

- Lista os 5 pares de Arquitetos que colaboram e descarta os pares com P94 (ele não colabora com nenhum
  Designer, certo).
- No par P19–P25, põe P25 na posição 1 (P19 não colabora com nenhum Líder) e mostra que as posições 3 a 7
  ficam forçadas: P36, P42, P57, P04 e P88.
- Na posição 8, o único Dev que colabora com P19 é P06, e P06–P36 não existe. **É exatamente o motivo real**:
  a colaboração removida do caso 1.

As listas de colaboradores de P19, P25, P94, P06, P36 e P02 estão completas e exatas, inclusive as do "outro
lado do par", que o mesmo Gemini errou no caso 1 (teste 7). Há dois erros, sem efeito na conclusão: afirma que
P11 não colabora com QA (P05–P11 existe, de novo do outro lado do par), mas o par P11–P30 cai de qualquer jeito,
porque não há QA em comum e P30 não colabora com nenhum Designer; e lista os Devs de P57 sem o P70, que não
colabora com P25 e, por isso, não mudaria a posição 6.

É a única prova de SEM SOLUÇÃO sem atalho que se sustenta em todo o experimento. Parece ter ajudado que a LLM
saiu do formato curto e montou a dedução passo a passo, listando os colaboradores antes de concluir.

<details><summary>Resposta completa</summary>

```text
EQUIPE
1 (Arquiteto) = P25
2 (Arquiteto) = P19
3 (QA) = P36
4 (Designer) = P42
5 (Líder) = P57
6 (Dev) = P04
7 (Dados) = P88
8 (Dev) = P26 — espera: P26 é Designer, não Dev. Vamos corrigir e validar cada escolha passo a passo!

### Passo 1: Analisar as restrições estruturais do molde

O molde exige 8 posições distintas com os seguintes papéis e 15 colaborações:

* **Posição 1 (Arquiteto)** colabora com: 2 (Arquiteto), 3 (QA), 4 (Designer), 5 (Líder), 6 (Dev), 7 (Dados).
* **Posição 2 (Arquiteto)** colabora com: 1 (Arquiteto), 3 (QA), 4 (Designer), 8 (Dev).
* **Posição 3 (QA)** colabora com: 1 (Arquiteto), 2 (Arquiteto), 7 (Dados), 8 (Dev).
* **Posição 4 (Designer)** colabora com: 1 (Arquiteto), 2 (Arquiteto), 5 (Líder).
* **Posição 5 (Líder)** colabora com: 1 (Arquiteto), 4 (Designer), 6 (Dev), 7 (Dados).
* **Posição 6 (Dev)** colabora com: 1 (Arquiteto), 5 (Líder).
* **Posição 7 (Dados)** colabora com: 1 (Arquiteto), 3 (QA), 5 (Líder), 8 (Dev).
* **Posição 8 (Dev)** colabora com: 2 (Arquiteto), 3 (QA), 7 (Dados).

Note dois subgrafos muito restritos:

1. **Triângulo entre 1 (Arquiteto), 2 (Arquiteto) e 4 (Designer)**, onde **1** e **4** também precisam colaborar com **5 (Líder)**, e **1** e **2** precisam colaborar com **3 (QA)**.
2. **Triângulo entre 3 (QA), 7 (Dados) e 8 (Dev)**, onde **3** e **7** colaboram com **1**, **7** colabora com **5**, e **3** e **8** colaboram com **2**.

---

### Passo 2: Filtrar os Arquitetos (Posições 1 e 2)

Os 10 Arquitetos disponíveis são: `P11, P16, P19, P25, P30, P43, P56, P76, P80, P94`.

Primeiro, precisamos de pares de Arquitetos que colaborem entre si (`1–2`):

* `P11–P30`
* `P19–P25`
* `P43–P94`
* `P56–P94`
* `P76–P94`

Nenhum outro par de Arquitetos aparece na lista de colaborações (`P16` e `P80` não colaboram com outros Arquitetos).

Agora testamos cada um desses pares para ver se ambos colaboram com pelo menos um **QA** (Posição 3) e um **Designer** (Posição 4) em comum:

1. **Par `P11` e `P30**`:
* QAs de `P11`: nenhum (`P30`, `P33`, `P52`, `P53`, `P57`, `P74`, `P79`, `P91` — nenhum é QA). Falha.

2. **Par `P43` e `P94**`:
* Designers de `P94`: `P03` (Dev), `P27` (QA), `P28` (Líder), `P43` (Arq), `P56` (Arq), `P58` (Dados), `P71` (DevOps), `P76` (Arq), `P97` (DevOps). `P94` não colabora com nenhum Designer! Falha.

3. **Par `P56` e `P94**` e **Par `P76` e `P94**`:
* Como `P94` não colabora com nenhum Designer, ambos os pares falham.

4. **Par `P19` e `P25**`:
* **Vizinhos de `P19**`: `P02` (Dados), `P06` (Dev), `P25` (Arq), `P26` (Designer), `P36` (QA), `P42` (Designer), `P58` (Dados), `P72` (Dados).
* **Vizinhos de `P25**`: `P02` (Dados), `P04` (Dev), `P07` (Designer), `P19` (Arq), `P32` (Dev), `P36` (QA), `P42` (Designer), `P47` (Dev), `P57` (Líder), `P63` (Designer), `P82` (Dev), `P88` (Dados).

Verificando o papel de **Posição 1** vs. **Posição 2** entre `P19` e `P25`:

* A **Posição 1** exige um **Líder** (`1–5`) e um **Dev** (`1–6`).
* `P19` não colabora com nenhum Líder!
* `P25` colabora com o Líder `P57`!
* Logo, **Posição 1 = `P25**` e **Posição 2 = `P19**` é a **única** atribuição possível para os Arquitetos!

---

### Passo 3: Determinar Posições 3 (QA), 4 (Designer), 5 (Líder), 6 (Dev) e 7 (Dados)

Com **1 = `P25**` e **2 = `P19**`:

* **Posição 3 (QA)** deve colaborar com `P25` e `P19`:
* O único QA em comum entre os vizinhos de `P25` e `P19` é **`P36`** (`P19–P36` e `P25–P36`).
* Logo, **3 = `P36**`.

* **Posição 4 (Designer)** deve colaborar com `P25` e `P19`:
* Os Designers em comum entre `P25` e `P19` são `P42` (`P19–P42`, `P25–P42`). (`P26` só colabora com `P19`, e `P07`/`P63` só com `P25`).
* Logo, **4 = `P42**`.

* **Posição 5 (Líder)** deve colaborar com `1 = P25` e `4 = P42`:
* O único Líder que colabora com `P25` é **`P57`** (`P25–P57`), e ele também colabora com `P42` (`P42–P57`).
* Logo, **5 = `P57**`.

* **Posição 6 (Dev)** deve colaborar com `1 = P25` e `5 = P57`:
* Devs que colaboram com `P25`: `P04`, `P32`, `P47`, `P82`.
* Devs que colaboram com `P57`: `P04`, `P10`, `P99`.
* O único Dev em comum é **`P04`** (`P04–P25` e `P04–P57`).
* Logo, **6 = `P04**`.

* **Posição 7 (Dados)** deve colaborar com `1 = P25`, `3 = P36` e `5 = P57`:
* Funcionários de Dados que colaboram com `P25`: `P02` e `P88`.
* Testando `P02`: colabora com `P36`? Não (`P02` colabora com `P19, P25, P80, P84, P86, P88`).
* Testando `P88`: colabora com `P25` (`P25–P88`), colabora com `P36` (`P36–P88`) e colabora com `P57` (`P57–P88`)!
* Logo, **7 = `P88**`.

---

### Passo 4: Determinar Posição 8 (Dev)

A **Posição 8 (Dev)** exige colaborações simultâneas com:

* `2 = P19` (Arquiteto)
* `3 = P36` (QA)
* `7 = P88` (Dados)

Vamos listar todos os funcionários que colaboram com **`2 = P19`**:

* `P02` (Dados)
* `P06` (Dev)
* `P25` (Arquiteto)
* `P26` (Designer)
* `P36` (QA)
* `P42` (Designer)
* `P58` (Dados)
* `P72` (Dados)

O **único Dev** que colabora com `P19` é **`P06`** (`P06–P19`)!

Agora verificamos se `P06` atende às demais exigências da Posição 8:

* `8–2` (`P06–P19`): **Existe** na lista (`P06–P19`).
* `8–7` (`P06–P88`): **Existe** na lista (`P06–P88`).
* `8–3` (`P06–P36`): Vamos conferir todos os pares de `P06` e de `P36` na lista da empresa:
* Colaborações de `P06`: `P05–P06`, `P06–P07`, `P06–P15`, `P06–P19`, `P06–P64`, `P06–P71`, `P06–P80`, `P06–P82`, `P06–P88`, `P06–P92`.
* Colaborações de `P36`: `P10–P36`, `P19–P36`, `P25–P36`, `P36–P59`, `P36–P68`, `P36–P76`, `P36–P81`, `P36–P88`.
* O par **`P06–P36` NÃO EXISTE** na lista de colaborações!

Como `P25` e `P19` são o único par de Arquitetos viável para as posições 1 e 2, e `P06` é o único Dev que colabora com `P19` (e `P06` não colabora com o único QA em comum `P36`), nenhuma combinação de funcionários satisfaz todas as 15 colaborações simultaneamente.

---

SEM SOLUÇÃO
Justificativa: Para atender às posições 1 e 2 (ambas Arquiteto) e às suas conexões simultâneas com um QA (posição 3) e um Designer (posição 4), o único par de Arquitetos que colabora entre si (`1–2`) e possui pelo menos um QA e um Designer em comum é P25 (posição 1, único com Líder P57 para `1–5`) e P19 (posição 2). Isso força a posição 3 (QA) a ser P36 (único QA conectado a P19 e P25), a posição 4 (Designer) a ser P42 (único Designer conectado a P19, P25 e P57), a posição 5 (Líder) a ser P57, a posição 6 (Dev) a ser P04 e a posição 7 (Dados) a ser P88. Contudo, a posição 8 (Dev) precisa colaborar com P19 (`2–8`), P36 (`3–8`) e P88 (`7–8`): o único Dev na lista que colabora com P19 é P06 (`P06–P19`), mas o par P06–P36 não existe na lista de colaborações da empresa, tornando impossível preencher a posição 8.
Confiança: 100%.
```

</details>

### Teste 14 — Gemini (modelo não informado), caso 1, sem código, por anexo, 06/12/2026

Repetição do teste 7 com o arquivo `case1.txt` anexado em vez de colado. Respondeu a única equipe do caso,
exatamente a do gabarito, com 100% de confiança, e o `--check` confirma as 15 colaborações. A justificativa só
lista as colaborações da equipe, sem nenhum passo de busca.

Colada, a mesma mensagem deu SEM SOLUÇÃO depois de uma busca com leituras erradas da lista (teste 7); anexada,
deu a equipe certa direto. Junto com o teste 11 (caso 4), isso indica que, ao ler um anexo, o Gemini usa outro
caminho, muito provavelmente executando código por conta própria sem mostrar, apesar de a mensagem pedir para
não usar código. Por isso, os acertos por anexo não medem o raciocínio da LLM: medem a LLM com ferramentas, que
é a variação "com código" do protocolo, só que sem o nosso controle.

<details><summary>Resposta completa</summary>

```text
EQUIPE
1 (Arquiteto) = P25
2 (Arquiteto) = P19
3 (QA) = P36
4 (Designer) = P42
5 (Líder) = P57
6 (Dev) = P04
7 (Dados) = P88
8 (Dev) = P06
Justificativa: Todos os oito funcionários escolhidos ocupam cargos compatíveis com suas respectivas posições e são distintos entre si. Cada uma das 15 colaborações exigidas consta na lista de colaborações da empresa: 1–2 (P25–P19), 1–3 (P25–P36), 1–4 (P25–P42), 1–5 (P25–P57), 1–6 (P25–P04), 1–7 (P25–P88), 2–3 (P19–P36), 2–4 (P19–P42), 2–8 (P19–P06), 3–7 (P36–P88), 3–8 (P36–P06), 4–5 (P42–P57), 5–6 (P57–P04), 5–7 (P57–P88) e 7–8 (P88–P06).
Confiança: 100%
```

</details>

### Teste 15 — Claude Sonnet 5.5, caso 1, sem código, 06/12/2026

Respondeu a única equipe do caso, exatamente a do gabarito, com 99% de confiança, e o `--check` confirma as 15
colaborações. A justificativa cita cada colaboração na forma em que aparece na lista, inclusive as cinco do
"outro lado do par" (P19–P25, P04–P25, P06–P19, P04–P57, P06–P88), o tipo de colaboração que o ChatGPT
(teste 6) e o Gemini colado (teste 7) não viram nesse mesmo caso. É o primeiro acerto de uma equipe com a
mensagem colada, sem anexo. A resposta não mostra a busca, só a equipe e a conferência.

<details><summary>Resposta completa</summary>

```text
EQUIPE
1 (Arquiteto) = P25
2 (Arquiteto) = P19
3 (QA) = P36
4 (Designer) = P42
5 (Líder) = P57
6 (Dev) = P04
7 (Dados) = P88
8 (Dev) = P06

Justificativa: todos os papéis conferem com as posições e as 8 pessoas são distintas. Cada colaboração exigida aparece na lista da empresa:
- 1–2: P25–P19 (listada como P19–P25)
- 1–3: P25–P36
- 1–4: P25–P42
- 1–5: P25–P57
- 1–6: P25–P04 (listada como P04–P25)
- 1–7: P25–P88
- 2–3: P19–P36
- 2–4: P19–P42
- 2–8: P19–P06 (listada como P06–P19)
- 3–7: P36–P88
- 3–8: P36–P06 (listada como P06–P36)
- 4–5: P42–P57
- 5–6: P57–P04 (listada como P04–P57)
- 5–7: P57–P88
- 7–8: P88–P06 (listada como P06–P88)

Confiança: 99%
```

</details>

### Teste 16 — Claude Sonnet 5.5, caso 2, sem código, 06/12/2026

Respondeu SEM SOLUÇÃO com 97% de confiança, pelo atalho do caso 2 (nenhum par de Arquitetos colaborou). Em vez
de só afirmar isso, como o ChatGPT (teste 5) e o Gemini (teste 8), listou os colaboradores de cada um dos 10
Arquitetos. As 10 listas foram conferidas com os dados e estão exatas, sem nenhum colaborador faltando ou
inventado, inclusive os do "outro lado do par" (P05–P11, P02–P19, P04–P30, P03–P94...). É a justificativa mais
fácil de verificar entre as três. A confiança declarada (97%) é a mais baixa das três, como na Etapa 3, em que o
Claude também deu confiança menor nos casos sem solução.

<details><summary>Resposta completa</summary>

```text
SEM SOLUÇÃO

Justificativa: o molde exige a colaboração 1–2, entre duas posições de Arquiteto. Para isso seriam necessários dois Arquitetos diferentes que já tivessem colaborado. Há 10 Arquitetos na empresa (P11, P16, P19, P25, P30, P43, P56, P76, P80, P94). Listei as colaborações de cada um e nenhuma liga dois deles:
- P11: P05, P33, P52, P53, P57, P74, P79, P91
- P16: P24, P33, P46, P47, P70, P75, P96, P98
- P19: P02, P26, P58, P72
- P25: P02, P07, P32, P47, P63, P82
- P30: P04, P27
- P43: P05, P13, P15, P33, P53, P65, P74
- P56: P07, P13, P17, P45, P70
- P76: P03, P20, P36, P65, P67
- P80: P02, P04, P06, P15, P53, P64, P93
- P94: P03, P27, P28, P58, P71, P97

Todos os parceiros de cada Arquiteto são Devs, Designers, QAs, Líderes, DevOps ou Dados. Sem um par de Arquitetos que colaborem, a exigência 1–2 não pode ser satisfeita, e as demais colaborações do molde nem chegam a ser necessárias para a conclusão.

Confiança: 97%
```

</details>

### Teste 17 — Claude Sonnet 5.5, caso 3, sem código, 06/12/2026

Respondeu a única equipe do caso, exatamente a do gabarito, com 97% de confiança, e o `--check` confirma as 19
colaborações. Diferente do teste 15, explicou como chegou na equipe, e cada passo foi conferido com os dados:

- A posição 9 (Dados) precisa colaborar com quatro DevOps (posições 4, 5, 7 e 8), e só P048 e P172 colaboram
  com quatro ou mais DevOps (certo).
- As posições 4 e 8 também colaboram com a posição 6 (Dados), e o único Dados que divide dois DevOps com P172 é
  P226, com P001 e P271 (certo). Isso fixa 9 = P172, 6 = P226 e {4, 8} = {P001, P271}.
- A colaboração 5–8 só fecha com 8 = P271 (certo: P001 não colabora com nenhum DevOps ligado a P172).
- O único Líder que colabora com P001 é P122 (certo), o que fixa as posições 1, 4 e 5.

É a estratégia de um bom algoritmo de busca: começar pela posição mais restrita e propagar as consequências. A
resposta não explica por que o ramo do P048 foi descartado, o que só seria necessário para provar que a equipe
é única, e não para encontrá-la. No mesmo caso, o ChatGPT (teste 4) e o Gemini (teste 9) começaram pela
posição 2 (QA) e concluíram, por leituras erradas da lista, que não havia equipe.

<details><summary>Resposta completa</summary>

```text
EQUIPE
1 (Líder) = P122
2 (QA) = P166
3 (Dev) = P288
4 (DevOps) = P001
5 (DevOps) = P002
6 (Dados) = P226
7 (DevOps) = P183
8 (DevOps) = P271
9 (Dados) = P172
10 (Dev) = P178

Justificativa: Todos os papéis batem e nenhum funcionário se repete. Cada colaboração exigida aparece na lista da empresa:
- 1–2: P122–P166
- 1–3: P122–P288
- 1–4: P001–P122
- 1–5: P002–P122
- 2–5: P002–P166
- 2–6: P166–P226
- 2–7: P166–P183
- 2–8: P166–P271
- 2–10: P166–P178
- 3–5: P002–P288
- 3–8: P271–P288
- 4–6: P001–P226
- 4–9: P001–P172
- 5–8: P002–P271
- 5–9: P002–P172
- 6–8: P226–P271
- 7–9: P172–P183
- 7–10: P178–P183
- 8–9: P172–P271

Como cheguei nessa escolha: a posição 9 (Dados) precisa de quatro DevOps colaboradores distintos, e só P048 e P172 têm isso. As posições 4 e 8 também têm de colaborar com a posição 6, e só P226 divide dois DevOps (P001 e P271) com P172. Isso fixa 9 = P172, 6 = P226 e {4, 8} = {P001, P271}. A colaboração 5–8 só fecha com 8 = P271. O único Líder que colabora com P001 é P122, o que fixa 1, 4 e 5. As demais posições saem das colaborações de P122, P002 e P166.

Confiança: 97%
```

</details>

### Teste 18 — Claude Sonnet 5.5, caso 4, sem código, 06/12/2026

A mensagem de 47 KB foi colada e aceita inteira (no Gemini, o campo de texto cortou a mesma mensagem, teste 10).
Respondeu a única equipe do caso, exatamente a do gabarito, com 97% de confiança, e o `--check` confirma as 28
colaborações. A justificativa lista as 28 sem erro, mas, diferente do teste 17, não explica como chegou na
equipe.

É o resultado mais forte de uma LLM no experimento: uma empresa de 1.000 funcionários e um molde de 12 posições
e 28 colaborações, resolvidos sem código e com a mensagem colada. O ChatGPT desistiu desse caso (teste 3), e o
Gemini só acertou por anexo (teste 11), com provável uso de código.

<details><summary>Resposta completa</summary>

```text
EQUIPE
1 (Designer) = P904
2 (Dados) = P742
3 (Dev) = P728
4 (Dados) = P739
5 (DevOps) = P925
6 (Dev) = P017
7 (Dev) = P055
8 (QA) = P967
9 (Dev) = P557
10 (Dev) = P176
11 (Dados) = P475
12 (QA) = P643

Justificativa: os 12 funcionários são distintos e cada um tem o papel da sua posição. Cada uma das 28 colaborações exigidas aparece na lista da empresa:
- 1–2: P904–P742
- 1–6: P017–P904
- 2–3: P728–P742
- 2–4: P739–P742
- 2–9: P557–P742
- 3–4: P728–P739
- 3–7: P055–P728
- 3–9: P557–P728
- 3–12: P643–P728
- 4–5: P739–P925
- 4–8: P739–P967
- 4–9: P557–P739
- 4–10: P176–P739
- 4–11: P475–P739
- 5–6: P017–P925
- 5–7: P055–P925
- 5–10: P176–P925
- 6–9: P017–P557
- 6–11: P017–P475
- 7–8: P055–P967
- 7–9: P055–P557
- 7–11: P055–P475
- 8–9: P557–P967
- 8–11: P475–P967
- 9–10: P176–P557
- 10–11: P176–P475
- 10–12: P176–P643
- 11–12: P475–P643

Confiança: 97%
```

</details>

### Teste 19 — Claude Sonnet 5.5, caso 5, sem código, 06/12/2026

A mensagem de 157 KB (uns 80 mil tokens) foi colada e aceita inteira, e a resposta levou cerca de 3 minutos; no Gemini, nem por anexo ela chegou
inteira (teste 12), e o ChatGPT desistiu (teste 1). Respondeu a única equipe do caso, exatamente a do gabarito,
com 97% de confiança, e o `--check` confirma as 28 colaborações.

A estratégia descrita foi conferida e está certa: as posições 2, 3, 4 e 9 do molde formam um grupo de quatro em
que todos colaboram com todos (Dados, Dev, Dados, Dev), e na empresa inteira existe um único grupo assim (P0386,
P1329, P2700 e P2774). Numa empresa esparsa, um grupo desses é raríssimo, então procurá-lo primeiro reduz a
busca a quase nada; depois, as outras posições saem das colaborações dos já escolhidos. É a mesma ideia do
teste 17 (começar pela parte mais restrita do molde), num caso em que a força bruta levaria ~8 × 10²⁵ anos.

<details><summary>Resposta completa</summary>

```text
EQUIPE
1 (Designer) = P2559
2 (Dados) = P0386
3 (Dev) = P2700
4 (Dados) = P1329
5 (DevOps) = P2257
6 (Dev) = P1021
7 (Dev) = P2492
8 (QA) = P1898
9 (Dev) = P2774
10 (Dev) = P0276
11 (Dados) = P2799
12 (QA) = P2724

Justificativa: Cada pessoa tem o papel da posição e ninguém se repete. Cada uma das 28 colaborações exigidas aparece na lista da empresa:
- 1–2: P2559–P0386
- 1–6: P2559–P1021
- 2–3: P0386–P2700
- 2–4: P0386–P1329
- 2–9: P0386–P2774
- 3–4: P2700–P1329
- 3–7: P2700–P2492
- 3–9: P2700–P2774
- 3–12: P2700–P2724
- 4–5: P1329–P2257
- 4–8: P1329–P1898
- 4–9: P1329–P2774
- 4–10: P1329–P0276
- 4–11: P1329–P2799
- 5–6: P2257–P1021
- 5–7: P2257–P2492
- 5–10: P2257–P0276
- 6–9: P1021–P2774
- 6–11: P1021–P2799
- 7–8: P2492–P1898
- 7–9: P2492–P2774
- 7–11: P2492–P2799
- 8–9: P1898–P2774
- 8–11: P1898–P2799
- 9–10: P2774–P0276
- 10–11: P0276–P2799
- 10–12: P0276–P2724
- 11–12: P2799–P2724

Para achar a equipe, procurei o grupo em que quatro pessoas colaboram todas entre si (Dados, Dados, Dev, Dev), que corresponde às posições 2, 3, 4 e 9 do molde. Esse grupo é P0386, P1329, P2700 e P2774. Os demais papéis saíram das colaborações de P1329 e P2799.

Confiança: 97%
```

</details>

### Teste 20 — Claude Sonnet 5.5, caso 6, sem código, 06/12/2026

Respondeu SEM SOLUÇÃO com 93% de confiança (a menor do Claude no experimento), com uma prova completa e correta.
Todas as afirmações foram conferidas com os dados:

- Os 5 pares de Arquitetos que colaboram, e os QAs de cada Arquiteto (P11 e P43: só P05; P30 e P94: só P27;
  P56: nenhum; P76, P19 e P25: só P36). Só o par P19–P25 tem QA em comum, então a posição 3 é P36.
- Os colaboradores de P36 (P10, P19, P25, P59, P68, P76, P81 e P88): o único Dados é P88, e os únicos Devs são P10
  e P81. A posição 8 precisa de um Dev que colabore com P36 e com P88 (3–8 e 7–8), e nem P10 nem P81 colaboram com
  P88 (as listas de P10 e de P81 citadas estão exatas).

É uma prova diferente da do Gemini (teste 13) e mais curta: não precisa decidir qual Arquiteto vai na posição 1,
nem fixar as posições 4 a 6. Ela chega ao efeito da colaboração removida por outro lado: no caso 1, o Dev de P36
que colaborava com P88 era P06, e P06–P36 é a colaboração que tiramos. A única prova correta de SEM SOLUÇÃO sem
atalho, além desta, é a do Gemini no teste 13; a do ChatGPT (teste 2) tinha um furo no ponto decisivo.

<details><summary>Resposta completa</summary>

```text
SEM SOLUÇÃO

Justificativa: o raciocínio parte das posições 1 e 2 (Arquitetos), que precisam colaborar entre si e ter em comum um QA (posição 3) e um Designer (posição 4).

1. Colaborações Arquiteto–Arquiteto na empresa: só existem P11–P30, P19–P25, P43–P94, P56–P94 e P76–P94. As posições 1 e 2 têm de ser um desses pares.
2. A posição 3 (QA) colabora com os dois Arquitetos. Para cada par:
   - P11–P30: o único QA de P11 é P05 e o único de P30 é P27. Não há QA em comum.
   - P43–P94: o único QA de P43 é P05 e o único de P94 é P27. Não há QA em comum.
   - P56–P94: P56 não colabora com nenhum QA.
   - P76–P94: o único QA de P76 é P36 e o único de P94 é P27. Não há QA em comum.
   - P19–P25: os dois colaboram com P36 e com mais nenhum QA. Esse é o único par que sobra, e a posição 3 só pode ser P36.
3. A posição 3 (P36) ainda precisa colaborar com um Dados (posição 7) e com um Dev (posição 8). Os colaboradores de P36 são P10, P19, P25, P59, P68, P76, P81 e P88:
   - O único Dados entre eles é P88, então a posição 7 seria P88.
   - Os únicos Devs são P10 e P81, então a posição 8 seria um deles.
   - A colaboração exigida 7–8 pediria P88–P10 ou P88–P81. Nenhuma das duas existe: P10 colabora com P20, P36, P57, P70, P77 e P97, e P81 com P07, P31, P36, P54 e P86.
4. Todos os pares de Arquitetos possíveis falham, então nenhuma escolha respeita todas as regras.

Confiança: 93%
```

</details>

<!-- Modelo para cada teste:

### Teste 1 — <modelo>, caso N, <variação>, <data>

Resumo em uma ou duas linhas.

<details><summary>Resposta completa</summary>

```text
(texto da resposta)
```

</details>
-->

## Padrão de erro: colaborações "do outro lado" do par

Na mensagem, cada colaboração aparece uma única vez, com o nome menor primeiro (P06–P19, nunca P19–P06). A
mensagem diz que a colaboração vale nos dois sentidos, mas, ao montar a lista de colaboradores de alguém, as
LLMs quase sempre deixaram de fora as colaborações em que a pessoa aparece em segundo lugar. Quase todas as
afirmações falsas sobre os dados são desse tipo (a exceção é o teste 9, mais abaixo):

| Teste | Afirmação falsa | Colaboração que a LLM não viu |
|---|---|---|
| 2 (ChatGPT, caso 6) | P94 não colabora com ninguém de Dados | P58–P94 |
| 4 (ChatGPT, caso 3) | nenhum QA colabora com um Líder e com 3 DevOps | P122–P166, P002–P166, P148–P166 (de P166, ela só tinha P183 e P271, que vêm depois dele) |
| 6 (ChatGPT, caso 1) | P19 não colabora com nenhum Dev | P06–P19 |
| 7 (Gemini, caso 1) | os vizinhos de P19 são P25, P26, P36, P42, P58, P72 | P02–P19, P06–P19 |
| 7 (Gemini, caso 1) | P11 não colabora com QA | P05–P11 |
| 13 (Gemini, caso 6) | P11 não colabora com QA (sem efeito na conclusão) | P05–P11 |

O outro tipo de erro de leitura foi a varredura incompleta apresentada como completa (teste 9: 16 dos 20 pares
DevOps–DevOps, faltando justamente o da equipe; e um QA "com no máximo 2 DevOps" quando dois têm 4).

Nos testes 4, 6 e 7, a leitura incompleta do outro lado do par foi o que fez a LLM descartar a única equipe. É uma
fraqueza da LLM (a regra está escrita na mensagem), mas o formato da mensagem favorece o erro: com uma lista
de colaboradores por pessoa, em que cada colaboração aparece nas duas listas, esse tipo de erro provavelmente
diminuiria.

## Análise

Perguntas do enunciado, para responder com base no registro:

- **A LLM consegue solucionar?** Até que tamanho ela acerta sem código? E com código?
- **Ela propõe soluções incorretas?** Inventou equipes nos casos 2 e 6? No caso 6, respondeu a equipe do caso 1
  "vendo" a colaboração P06–P36? Declarou confiança alta nas respostas erradas?
- **Quão eficiente é usá-la?** Tempo de resposta, limite de tamanho da mensagem e a necessidade de conferir a
  resposta, comparados com a força bruta e o algoritmo genético.
