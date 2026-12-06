// Experimento com LLM da Etapa 4: a mensagem pronta para colar numa LLM (--prompt) e a conferência da
// equipe que ela respondeu (--check).
//
// A mensagem traz um único caso: as regras do problema, a empresa, o molde pedido e o formato da resposta.
// As colaborações aparecem em ordem alfabética, e não na ordem do arquivo: nas empresas plantadas, as
// colaborações da equipe embutida ficam no fim do arquivo, o que daria a resposta de graça.

#pragma once

#include <iosfwd>
#include <string>

#include "graph.hpp"

// Nome de um funcionário na mensagem: o nome do arquivo ou, se ele não tiver nome, "P" seguido do id com
// zeros à esquerda (P07 numa empresa de 100 pessoas, P0007 numa de 3.000), para a ordem alfabética ser a
// mesma ordem dos ids.
std::string promptPersonName(const Graph& company, int v);

// Escreve a mensagem. Sem `allowCode`, ela pede para resolver só raciocinando, sem escrever nem executar
// código; com `allowCode`, ela libera o uso de código e pede para a LLM contar se usou.
void writeLlmPrompt(std::ostream& out, const Graph& pattern, const Graph& company, bool allowCode);

// Confere uma equipe respondida pela LLM. `team` traz os nomes das posições 1, 2, ..., k, nessa ordem,
// separados por vírgula ou espaço. Escreve em `out` cada regra conferida. Retorna 0 se a equipe é válida,
// 2 se ela viola alguma regra e 1 se os nomes não puderam ser lidos.
int checkTeam(std::ostream& out, const Graph& pattern, const Graph& company, const std::string& team);
