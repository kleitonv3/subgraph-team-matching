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
| | sem código | | | | | | | |
| | com código | | | | | | | |

## Registro

| # | Data | Modelo (versão, plano) | Caso | Variação | Resposta | `--check` | Resultado | Confiança | Tempo | Observações |
|---|---|---|---|---|---|---|---|---|---|---|
| | | | | | | | | | | |

Nas observações, vale anotar:
- se a justificativa afirma colaborações que não existem (o `--check` mostra quais);
- nos casos 2 e 6, se a justificativa de SEM SOLUÇÃO é verificável ou só repete a conclusão;
- na variação com código, que algoritmo a LLM escreveu (força bruta simples, busca com poda...), se o código
  terminou e quanto tempo ele rodou, se ela mostrar.

## Respostas

<!-- Modelo para cada teste:

### Teste 1 — <modelo>, caso N, <variação>, <data>

Resumo em uma ou duas linhas.

<details><summary>Resposta completa</summary>

```text
(texto da resposta)
```

</details>
-->

## Análise

Perguntas do enunciado, para responder com base no registro:

- **A LLM consegue solucionar?** Até que tamanho ela acerta sem código? E com código?
- **Ela propõe soluções incorretas?** Inventou equipes nos casos 2 e 6? No caso 6, respondeu a equipe do caso 1
  "vendo" a colaboração P06–P36? Declarou confiança alta nas respostas erradas?
- **Quão eficiente é usá-la?** Tempo de resposta, limite de tamanho da mensagem e a necessidade de conferir a
  resposta, comparados com a força bruta e o algoritmo genético.
