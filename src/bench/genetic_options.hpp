// Opções do algoritmo genético na linha de comando (--ga-*) e os nomes de cada opção, usados também no CSV
// da calibração.

#pragma once

#include <string>

#include "solvers/genetic.hpp"

// Nomes usados na linha de comando e no CSV (ex.: SelectionKind::Tournament -> "tournament").
const char* fitnessId(FitnessKind kind);
const char* selectionId(SelectionKind kind);
const char* crossoverId(CrossoverKind kind);
const char* mutationId(MutationKind kind);
const char* perpetuationId(PerpetuationKind kind);

// true se `option` é uma das opções --ga-*.
bool isGeneticOption(const std::string& option);

// Aplica o valor de uma opção --ga-* na configuração. Retorna false e preenche `error` se o valor for inválido.
bool applyGeneticOption(const std::string& option, const std::string& value, GeneticConfig& config,
                        std::string& error);

// Confere combinações de valores (ex.: a elite precisa ser menor que a população).
bool validateGeneticConfig(const GeneticConfig& config, std::string& error);

// A configuração em uma linha, para mostrar na saída do --run.
std::string describeGeneticConfig(const GeneticConfig& config);

// A configuração como opções --ga-* (ex.: "--ga-pop 100 --ga-fitness edges ..."), sem a seed.
std::string geneticConfigFlags(const GeneticConfig& config);

// Texto de ajuda das opções --ga-*, com os valores padrão.
std::string geneticOptionsUsage();
