// Calibração empírica do algoritmo genético (--calibrate).
//
// Método: busca coordenada ("um item de cada vez"). Partindo da configuração padrão, cada item do professor
// de a) a f) (população, fitness, seleção, cruzamento, mutação e perpetuação) é testado com todas as suas
// opções, mantendo os outros itens fixos, e a melhor opção é adotada antes de passar ao próximo item. Depois
// de passar por todos os itens, uma nova rodada confere se alguma escolha mudou com os outros itens já
// ajustados; para quando uma rodada inteira não muda nada (ou no limite de rodadas). O item g) (parada por
// estagnação) é avaliado por último, à parte, porque não muda a qualidade da busca, só quando desistir.
//
// Cada configuração roda num conjunto fixo de instâncias de treino (moldes e empresas gerados, diferentes
// dos casos difíceis de data/hard, que ficam para o teste final), com várias seeds do algoritmo e um
// orçamento fixo de candidatos por execução. A melhor opção é a que encontra a equipe mais vezes; no
// empate, a que gasta menos candidatos em média (as falhas contam o orçamento inteiro).

#pragma once

#include <cstdint>
#include <iosfwd>

#include "solvers/genetic.hpp"

struct CalibrationConfig {
    std::uint64_t budget = 50000;   // candidatos por execução
    int seedsPerInstance = 5;       // execuções (seeds do algoritmo) por instância
    int maxPasses = 3;              // limite de rodadas da busca coordenada
    double averageDegree = 6.0;     // grau médio das empresas de treino
};

// Roda a calibração. Grava uma linha por execução em `runsCsv` e uma linha por opção testada em
// `summaryCsv`, e escreve o progresso em `log`. No fim, `best` tem a melhor configuração encontrada.
// Retorna 0, ou 1 se alguma execução devolveu uma equipe inválida.
int runCalibration(const CalibrationConfig& config, std::ostream& runsCsv, std::ostream& summaryCsv, std::ostream& log,
                   GeneticConfig& best);
