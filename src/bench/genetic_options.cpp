#include "genetic_options.hpp"

#include <cstddef>
#include <cstdlib>
#include <sstream>

namespace {

// Um valor de enum e o nome dele na linha de comando.
template <typename Kind>
struct Named {
    Kind kind;
    const char* id;
};

const Named<FitnessKind> kFitnessNames[] = {
    {FitnessKind::Edges, "edges"},
    {FitnessKind::EdgesComplete, "edges-complete"},
};
const Named<SelectionKind> kSelectionNames[] = {
    {SelectionKind::Roulette, "roulette"},
    {SelectionKind::Tournament, "tournament"},
    {SelectionKind::Ranking, "ranking"},
};
const Named<CrossoverKind> kCrossoverNames[] = {
    {CrossoverKind::OnePoint, "one-point"},
    {CrossoverKind::TwoPoint, "two-point"},
    {CrossoverKind::Uniform, "uniform"},
};
const Named<MutationKind> kMutationNames[] = {
    {MutationKind::Random, "random"},
    {MutationKind::Neighborhood, "neighborhood"},
};
const Named<PerpetuationKind> kPerpetuationNames[] = {
    {PerpetuationKind::Generational, "generational"},
    {PerpetuationKind::Elitism, "elitism"},
    {PerpetuationKind::SteadyState, "steady-state"},
};

template <typename Kind, std::size_t N>
const char* idOf(const Named<Kind> (&names)[N], Kind kind) {
    for (const Named<Kind>& named : names) {
        if (named.kind == kind) return named.id;
    }
    return "?";
}

// Converte o nome no valor do enum. Se não existir, preenche `error` com os nomes válidos.
template <typename Kind, std::size_t N>
bool parseNamed(const Named<Kind> (&names)[N], const std::string& option, const std::string& text, Kind& kind,
                std::string& error) {
    std::string valid;
    for (const Named<Kind>& named : names) {
        if (text == named.id) {
            kind = named.kind;
            return true;
        }
        valid += valid.empty() ? named.id : std::string(", ") + named.id;
    }
    error = "valor inválido para " + option + ": \"" + text + "\" (válidos: " + valid + ")";
    return false;
}

bool parseInt(const std::string& option, const std::string& text, int minimum, int& value, std::string& error) {
    char* end = nullptr;
    const long parsed = std::strtol(text.c_str(), &end, 10);
    if (text.empty() || *end != '\0' || parsed < minimum || parsed > 100000000L) {
        error = "valor inválido para " + option + ": \"" + text + "\" (precisa ser um inteiro >= " +
                std::to_string(minimum) + ")";
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

// Taxa entre 0 e 1.
bool parseRate(const std::string& option, const std::string& text, double& value, std::string& error) {
    char* end = nullptr;
    const double parsed = std::strtod(text.c_str(), &end);
    if (text.empty() || *end != '\0' || parsed < 0.0 || parsed > 1.0) {
        error = "valor inválido para " + option + ": \"" + text + "\" (precisa estar entre 0 e 1)";
        return false;
    }
    value = parsed;
    return true;
}

}  // namespace

const char* fitnessId(FitnessKind kind) { return idOf(kFitnessNames, kind); }
const char* selectionId(SelectionKind kind) { return idOf(kSelectionNames, kind); }
const char* crossoverId(CrossoverKind kind) { return idOf(kCrossoverNames, kind); }
const char* mutationId(MutationKind kind) { return idOf(kMutationNames, kind); }
const char* perpetuationId(PerpetuationKind kind) { return idOf(kPerpetuationNames, kind); }

bool isGeneticOption(const std::string& option) { return option.rfind("--ga-", 0) == 0; }

bool applyGeneticOption(const std::string& option, const std::string& value, GeneticConfig& config,
                        std::string& error) {
    if (option == "--ga-pop") return parseInt(option, value, 2, config.populationSize, error);
    if (option == "--ga-fitness") return parseNamed(kFitnessNames, option, value, config.fitness, error);
    if (option == "--ga-selection") return parseNamed(kSelectionNames, option, value, config.selection, error);
    if (option == "--ga-tournament") return parseInt(option, value, 1, config.tournamentSize, error);
    if (option == "--ga-crossover") return parseNamed(kCrossoverNames, option, value, config.crossover, error);
    if (option == "--ga-crossover-rate") return parseRate(option, value, config.crossoverRate, error);
    if (option == "--ga-mutation") return parseNamed(kMutationNames, option, value, config.mutation, error);
    if (option == "--ga-mutation-rate") return parseRate(option, value, config.mutationRate, error);
    if (option == "--ga-perpetuation") return parseNamed(kPerpetuationNames, option, value, config.perpetuation, error);
    if (option == "--ga-elite") return parseInt(option, value, 0, config.eliteCount, error);
    if (option == "--ga-generations") return parseInt(option, value, 1, config.maxGenerations, error);
    if (option == "--ga-stagnation") return parseInt(option, value, 0, config.stagnationLimit, error);
    if (option == "--ga-seed") {
        int seed = 0;
        if (!parseInt(option, value, 0, seed, error)) return false;
        config.seed = static_cast<std::uint64_t>(seed);
        return true;
    }
    error = "opção desconhecida: \"" + option + "\"";
    return false;
}

bool validateGeneticConfig(const GeneticConfig& config, std::string& error) {
    if (config.perpetuation == PerpetuationKind::Elitism && config.eliteCount >= config.populationSize) {
        error = "a elite (--ga-elite " + std::to_string(config.eliteCount) + ") precisa ser menor que a população (" +
                std::to_string(config.populationSize) + ")";
        return false;
    }
    return true;
}

std::string describeGeneticConfig(const GeneticConfig& config) {
    std::ostringstream out;
    out << "população " << config.populationSize << " · fitness " << fitnessId(config.fitness) << " · seleção "
        << selectionId(config.selection);
    if (config.selection == SelectionKind::Tournament) out << " (t=" << config.tournamentSize << ")";
    out << " · cruzamento " << crossoverId(config.crossover) << " (" << config.crossoverRate << ")"
        << " · mutação " << mutationId(config.mutation) << " (" << config.mutationRate << ")"
        << " · perpetuação " << perpetuationId(config.perpetuation);
    if (config.perpetuation == PerpetuationKind::Elitism) out << " (" << config.eliteCount << ")";
    out << " · até " << config.maxGenerations << " gerações · estagnação "
        << (config.stagnationLimit > 0 ? std::to_string(config.stagnationLimit) : std::string("desligada"))
        << " · seed " << config.seed;
    return out.str();
}

std::string geneticConfigFlags(const GeneticConfig& config) {
    std::ostringstream out;
    out << "--ga-pop " << config.populationSize << " --ga-fitness " << fitnessId(config.fitness) << " --ga-selection "
        << selectionId(config.selection) << " --ga-tournament " << config.tournamentSize << " --ga-crossover "
        << crossoverId(config.crossover) << " --ga-crossover-rate " << config.crossoverRate << " --ga-mutation "
        << mutationId(config.mutation) << " --ga-mutation-rate " << config.mutationRate << " --ga-perpetuation "
        << perpetuationId(config.perpetuation) << " --ga-elite " << config.eliteCount << " --ga-generations "
        << config.maxGenerations << " --ga-stagnation " << config.stagnationLimit;
    return out.str();
}

std::string geneticOptionsUsage() {
    const GeneticConfig defaults;  // os padrões vêm do próprio GeneticConfig, para a ajuda nunca ficar desatualizada
    std::ostringstream out;
    out << "Opções do algoritmo genético (no --run e no --bench, com o solver genetic):\n"
        << "  --ga-pop N                 tamanho da população (padrão: " << defaults.populationSize << ")\n"
        << "  --ga-fitness F             edges ou edges-complete (padrão: " << fitnessId(defaults.fitness) << ")\n"
        << "  --ga-selection S           roulette, tournament ou ranking (padrão: " << selectionId(defaults.selection)
        << ")\n"
        << "  --ga-tournament T          indivíduos por torneio (padrão: " << defaults.tournamentSize << ")\n"
        << "  --ga-crossover C           one-point, two-point ou uniform (padrão: " << crossoverId(defaults.crossover)
        << ")\n"
        << "  --ga-crossover-rate R      chance de cruzar um par de pais, de 0 a 1 (padrão: " << defaults.crossoverRate
        << ")\n"
        << "  --ga-mutation M            random ou neighborhood (padrão: " << mutationId(defaults.mutation) << ")\n"
        << "  --ga-mutation-rate R       chance de cada gene sofrer mutação, de 0 a 1 (padrão: " << defaults.mutationRate
        << ")\n"
        << "  --ga-perpetuation P        generational, elitism ou steady-state (padrão: "
        << perpetuationId(defaults.perpetuation) << ")\n"
        << "  --ga-elite E               no elitismo, quantos dos melhores passam direto (padrão: " << defaults.eliteCount
        << ")\n"
        << "  --ga-generations G         limite de gerações (padrão: " << defaults.maxGenerations << ")\n"
        << "  --ga-stagnation S          desiste após S gerações sem melhorar; 0 desliga (padrão: "
        << defaults.stagnationLimit << ")\n"
        << "  --ga-seed S                seed dos sorteios do algoritmo (padrão: " << defaults.seed << ")\n";
    return out.str();
}
