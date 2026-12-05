// Configuração do algoritmo genético.
//
// Cada item calibravel (população, fitness, seleção, cruzamento, mutação,
// perpetuação e parada) é um campo aqui. O solver lê a configuração atual por geneticConfig(), e a
// linha de comando pode alterá-la antes de rodar os experimentos de calibração.
//
// Os valores padrão são os escolhidos pela calibração empírica (make calibrate; veja docs/calibration.md).

#pragma once

#include <cstdint>

// Como a nota (fitness) de um indivíduo é calculada.
enum class FitnessKind
{
    Edges,         // F1: quantas colaborações exigidas pelo molde existem
    EdgesComplete, // F2: F1 + 0,5 por posição do molde com todas as colaborações certas
};

// Como os pais da próxima geração são escolhidos.
enum class SelectionKind
{
    Roulette,   // chance proporcional à fitness
    Tournament, // sorteia alguns indivíduos e fica com o melhor deles
    Ranking,    // chance proporcional à posição no ranking (o melhor tem a maior chance)
};

// Como dois pais são combinados para gerar dois filhos.
enum class CrossoverKind
{
    OnePoint, // um corte: os genes depois do corte são trocados entre os filhos
    TwoPoint, // dois cortes: os genes entre os cortes são trocados
    Uniform,  // cada gene é trocado com 50% de chance
};

// Como um gene escolhe o funcionário novo quando sofre mutação.
enum class MutationKind
{
    Random,       // sorteia entre os candidatos livres da posição
    Neighborhood, // prefere quem colabora com alguém escolhido para uma posição vizinha no molde
};

// Quem forma a próxima geração.
enum class PerpetuationKind
{
    Generational, // os filhos substituem todos os pais
    Elitism,      // os melhores pais passam direto, e os filhos completam o resto
    SteadyState,  // cada filho entra no lugar do pior indivíduo, se for melhor que ele
};

struct GeneticConfig
{
    int populationSize = 800;                                // quantos indivíduos existem em cada geração
    FitnessKind fitness = FitnessKind::Edges;                // como a nota é calculada (fitness function)
    SelectionKind selection = SelectionKind::Tournament;     // como os pais são escolhidos
    int tournamentSize = 2;                                  // quantos indivíduos disputam cada torneio
    CrossoverKind crossover = CrossoverKind::OnePoint;       // como os pais são combinados
    double crossoverRate = 0.8;                              // chance de um par de pais cruzar (senão, os filhos são cópias)
    MutationKind mutation = MutationKind::Neighborhood;      // como o funcionário novo é escolhido
    double mutationRate = 0.1;                               // chance de cada gene sofrer mutação
    PerpetuationKind perpetuation = PerpetuationKind::Elitism; // quem forma a próxima geração
    int eliteCount = 5;                                      // no elitismo, quantos dos melhores passam direto
    int maxGenerations = 100000;                             // limite de gerações (na prática, a estagnação ou o tempo param antes)
    int stagnationLimit = 500;                               // desiste após tantas gerações sem melhorar (0 = nunca)
    std::uint64_t seed = 1;                                  // seed dos sorteios (mesma seed = mesmo resultado)
};

// Configuração usada pelo solver. Começa com os valores padrão acima.
GeneticConfig &geneticConfig();
