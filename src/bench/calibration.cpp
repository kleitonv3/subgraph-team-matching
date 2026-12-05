#include "calibration.hpp"

#include <cstdio>
#include <functional>
#include <map>
#include <ostream>
#include <string>
#include <vector>

#include "format.hpp"
#include "generator.hpp"
#include "genetic_options.hpp"
#include "graph.hpp"
#include "solver.hpp"

namespace {

// Uma instância de treino: um molde gerado e uma empresa gerada com uma equipe plantada.
struct Instance {
    Graph pattern;
    Graph company;
    std::uint64_t patternSeed = 0;
    std::uint64_t companySeed = 0;
};

// Uma opção de um item (ex.: "tournament (t=3)" no item seleção) e como aplicá-la na configuração.
struct Option {
    std::string label;
    std::function<void(GeneticConfig&)> apply;
};

// Um item calibrável e as opções testadas.
struct Item {
    std::string id;    // usado no CSV (ex.: "c_selection")
    std::string name;  // mostrado no progresso (ex.: "c) seleção")
    std::vector<Option> options;
};

// Resultado de uma configuração em todas as instâncias e seeds.
struct Summary {
    int solved = 0;
    int runs = 0;
    double meanCandidates = 0.0;  // as falhas contam o orçamento inteiro
    double meanTimeMs = 0.0;
    bool invalid = false;         // alguma equipe inválida (não deveria acontecer)
};

// A é melhor que B: acha mais vezes; no empate, gasta menos candidatos em média.
bool betterThan(const Summary& a, const Summary& b) {
    if (a.solved != b.solved) return a.solved > b.solved;
    return a.meanCandidates < b.meanCandidates;
}

const int kPatternSizes[] = {8, 10, 12};
const int kCompanySizes[] = {300, 1000, 3000};
const int kInstancesPerCombination = 3;
// As seeds de treino começam em 101, longe das usadas nos casos difíceis (1 a 12).
const std::uint64_t kFirstTrainingSeed = 101;

std::vector<Instance> buildInstances(double averageDegree, std::string& error) {
    std::vector<Instance> instances;
    std::uint64_t seed = kFirstTrainingSeed;
    for (int k : kPatternSizes) {
        for (int n : kCompanySizes) {
            for (int i = 0; i < kInstancesPerCombination; ++i, ++seed) {
                Instance instance;
                instance.patternSeed = seed;
                instance.companySeed = seed;

                PatternParams patternParams;
                patternParams.k = k;
                patternParams.seed = seed;
                if (!generatePattern(patternParams, instance.pattern, error)) return {};

                CompanyParams companyParams;
                companyParams.n = n;
                companyParams.averageDegree = averageDegree;
                companyParams.seed = seed;
                companyParams.mode = CompanyMode::Planted;
                if (!generateCompany(companyParams, &instance.pattern, instance.company, error)) return {};

                instances.push_back(std::move(instance));
            }
        }
    }
    return instances;
}

std::string rateLabel(double rate) {
    char text[32];
    std::snprintf(text, sizeof text, "%g", rate);
    return text;
}

// As opções de cada item. A configuração padrão precisa estar entre as opções de cada item (ela é o
// ponto de partida da busca coordenada).
std::vector<Item> buildItems() {
    std::vector<Item> items;

    Item population{"a_population", "a) tamanho da população", {}};
    for (int size : {20, 50, 100, 200, 400, 800, 1600}) {
        population.options.push_back({std::to_string(size), [size](GeneticConfig& c) { c.populationSize = size; }});
    }
    items.push_back(population);

    items.push_back({"b_fitness",
                     "b) fitness",
                     {{"edges", [](GeneticConfig& c) { c.fitness = FitnessKind::Edges; }},
                      {"edges-complete", [](GeneticConfig& c) { c.fitness = FitnessKind::EdgesComplete; }}}});

    Item selection{"c_selection", "c) seleção", {}};
    selection.options.push_back({"roulette", [](GeneticConfig& c) { c.selection = SelectionKind::Roulette; }});
    for (int t : {2, 3, 5}) {
        selection.options.push_back({"tournament (t=" + std::to_string(t) + ")", [t](GeneticConfig& c) {
                                         c.selection = SelectionKind::Tournament;
                                         c.tournamentSize = t;
                                     }});
    }
    selection.options.push_back({"ranking", [](GeneticConfig& c) { c.selection = SelectionKind::Ranking; }});
    items.push_back(selection);

    items.push_back({"d_crossover",
                     "d) cruzamento",
                     {{"one-point", [](GeneticConfig& c) { c.crossover = CrossoverKind::OnePoint; }},
                      {"two-point", [](GeneticConfig& c) { c.crossover = CrossoverKind::TwoPoint; }},
                      {"uniform", [](GeneticConfig& c) { c.crossover = CrossoverKind::Uniform; }}}});

    Item crossoverRate{"d_crossover_rate", "d) taxa de cruzamento", {}};
    for (double rate : {0.6, 0.8, 0.9, 1.0}) {
        crossoverRate.options.push_back({rateLabel(rate), [rate](GeneticConfig& c) { c.crossoverRate = rate; }});
    }
    items.push_back(crossoverRate);

    // Tipo e taxa de mutação juntos: a melhor taxa depende do tipo.
    Item mutation{"e_mutation", "e) mutação (tipo e taxa)", {}};
    for (MutationKind kind : {MutationKind::Random, MutationKind::Neighborhood}) {
        for (double rate : {0.02, 0.05, 0.1, 0.2, 0.3}) {
            mutation.options.push_back({std::string(mutationId(kind)) + " " + rateLabel(rate),
                                        [kind, rate](GeneticConfig& c) {
                                            c.mutation = kind;
                                            c.mutationRate = rate;
                                        }});
        }
    }
    items.push_back(mutation);

    Item perpetuation{"f_perpetuation", "f) perpetuação", {}};
    perpetuation.options.push_back(
        {"generational", [](GeneticConfig& c) { c.perpetuation = PerpetuationKind::Generational; }});
    for (int elite : {1, 2, 5}) {
        perpetuation.options.push_back({"elitism (" + std::to_string(elite) + ")", [elite](GeneticConfig& c) {
                                            c.perpetuation = PerpetuationKind::Elitism;
                                            c.eliteCount = elite;
                                        }});
    }
    perpetuation.options.push_back(
        {"steady-state", [](GeneticConfig& c) { c.perpetuation = PerpetuationKind::SteadyState; }});
    items.push_back(perpetuation);

    return items;
}

// A estagnação fica fora da busca coordenada: ela não muda a qualidade da busca, só decide quando desistir.
// Se entrasse junto, um limite em gerações puniria as populações pequenas (50 gerações de 20 indivíduos são só
// 1.000 candidatos) e contaminaria a escolha dos outros itens. Por isso é avaliada no fim, com os itens a–f já
// escolhidos. (O limite de gerações é substituído pelo orçamento de candidatos.)
Item buildStagnationItem() {
    Item stagnation{"g_stagnation", "g) parada por estagnação", {}};
    for (int limit : {0, 50, 100, 200, 500}) {
        stagnation.options.push_back({limit == 0 ? std::string("desligada") : std::to_string(limit) + " gerações",
                                      [limit](GeneticConfig& c) { c.stagnationLimit = limit; }});
    }
    return stagnation;
}

void writeRunsHeader(std::ostream& csv) {
    csv << "pass,item,option,population,fitness,selection,tournament,crossover,crossover_rate,mutation,"
           "mutation_rate,perpetuation,elite,stagnation,k,n,pattern_seed,company_seed,ga_seed,found,candidates,"
           "time_ms\n";
}

// O texto da opção vai entre aspas no CSV (pode ter vírgula ou parênteses).
std::string quoted(const std::string& text) { return "\"" + text + "\""; }

// Roda uma configuração em todas as instâncias e seeds, gravando uma linha por execução.
Summary evaluateConfig(const GeneticConfig& base, const std::vector<Instance>& instances, const CalibrationConfig& config,
                       std::uint64_t budget, const std::string& pass, const Item& item, const Option& option,
                       std::ostream& runsCsv) {
    Summary summary;
    double totalCandidates = 0.0;
    double totalMs = 0.0;
    const SolverInfo* genetic = findSolver("genetic");

    for (const Instance& instance : instances) {
        for (int seed = 1; seed <= config.seedsPerInstance; ++seed) {
            GeneticConfig run = base;
            run.seed = static_cast<std::uint64_t>(seed);
            geneticConfig() = run;

            SearchOptions options;
            options.stepLimit = budget;
            options.timeLimitSeconds = 120.0;  // só uma proteção; o orçamento de candidatos para antes
            SearchContext ctx(options);
            const RunResult result = runSolver(*genetic, instance.pattern, instance.company, ctx);

            ++summary.runs;
            if (result.found) ++summary.solved;
            if (!result.invalidReason.empty()) summary.invalid = true;
            totalCandidates += static_cast<double>(result.steps);
            totalMs += result.seconds * 1000.0;

            char timeText[32];
            std::snprintf(timeText, sizeof timeText, "%.3f", result.seconds * 1000.0);
            runsCsv << pass << ',' << item.id << ',' << quoted(option.label) << ',' << run.populationSize << ','
                    << fitnessId(run.fitness) << ',' << selectionId(run.selection) << ',' << run.tournamentSize << ','
                    << crossoverId(run.crossover) << ',' << run.crossoverRate << ',' << mutationId(run.mutation) << ','
                    << run.mutationRate << ',' << perpetuationId(run.perpetuation) << ',' << run.eliteCount << ','
                    << run.stagnationLimit << ',' << instance.pattern.vertexCount() << ','
                    << instance.company.vertexCount() << ',' << instance.patternSeed << ',' << instance.companySeed
                    << ',' << seed << ',' << (result.found ? 1 : 0) << ',' << result.steps << ',' << timeText << '\n';
        }
    }
    runsCsv.flush();

    summary.meanCandidates = totalCandidates / summary.runs;
    summary.meanTimeMs = totalMs / summary.runs;
    return summary;
}

// Visível no terminal: conta caracteres UTF-8, não bytes (para alinhar rótulos com acento).
std::string padRight(const std::string& text, int width) {
    int visible = 0;
    for (unsigned char c : text) {
        if ((c & 0xC0) != 0x80) ++visible;
    }
    return visible < width ? text + std::string(width - visible, ' ') : text;
}

// O estado compartilhado pela calibração de todos os itens.
struct Calibrator {
    const CalibrationConfig& config;
    const std::vector<Instance>& instances;
    std::ostream& runsCsv;
    std::ostream& summaryCsv;
    std::ostream& log;
    std::uint64_t budget;  // candidatos por execução (o item g usa um orçamento maior)
    // A mesma configuração sempre dá o mesmo resultado (seeds fixas), então cada uma roda uma vez só.
    std::map<std::string, Summary> cache;
    int status = 0;

    // Testa todas as opções do item a partir de `current` e adota a melhor. Retorna true se a escolha mudou.
    bool calibrateItem(const Item& item, const std::string& pass, GeneticConfig& current) {
        log << "\n  " << item.name << "\n";
        const std::string currentKey = geneticConfigFlags(current);
        std::vector<GeneticConfig> configs;
        std::vector<Summary> summaries;
        int chosen = -1;

        for (const Option& option : item.options) {
            GeneticConfig candidate = current;
            option.apply(candidate);
            const std::string key = geneticConfigFlags(candidate);
            const std::string cacheKey = key + " @" + std::to_string(budget);

            auto cached = cache.find(cacheKey);
            if (cached == cache.end()) {
                const Summary summary = evaluateConfig(candidate, instances, config, budget, pass, item, option, runsCsv);
                cached = cache.emplace(cacheKey, summary).first;
            }
            if (cached->second.invalid) status = 1;

            configs.push_back(candidate);
            summaries.push_back(cached->second);
            // A opção atual começa como a escolhida; outra só toma o lugar se for estritamente melhor.
            if (key == currentKey && chosen < 0) chosen = static_cast<int>(summaries.size()) - 1;
        }
        for (int i = 0; i < static_cast<int>(summaries.size()); ++i) {
            if (chosen < 0 || betterThan(summaries[i], summaries[chosen])) chosen = i;
        }

        for (int i = 0; i < static_cast<int>(summaries.size()); ++i) {
            const Summary& s = summaries[i];
            char numbers[160];
            std::snprintf(numbers, sizeof numbers, "%3d/%-3d achou · média de %s candidatos · %.1f ms", s.solved, s.runs,
                          formatThousands(static_cast<std::uint64_t>(s.meanCandidates + 0.5)).c_str(), s.meanTimeMs);
            log << "    " << padRight(item.options[i].label, 20) << " " << numbers << (i == chosen ? "  <- escolhida" : "")
                << (s.invalid ? "  ATENÇÃO: equipe inválida" : "") << "\n";

            char csvNumbers[96];
            std::snprintf(csvNumbers, sizeof csvNumbers, "%.4f,%.1f,%.3f", static_cast<double>(s.solved) / s.runs,
                          s.meanCandidates, s.meanTimeMs);
            summaryCsv << pass << ',' << item.id << ',' << quoted(item.options[i].label) << ',' << s.solved << ','
                       << s.runs << ',' << csvNumbers << ',' << (i == chosen ? 1 : 0) << '\n';
        }
        summaryCsv.flush();
        log.flush();

        const bool changed = geneticConfigFlags(configs[chosen]) != currentKey;
        current = configs[chosen];
        return changed;
    }
};

}  // namespace

int runCalibration(const CalibrationConfig& config, std::ostream& runsCsv, std::ostream& summaryCsv, std::ostream& log,
                   GeneticConfig& best) {
    std::string error;
    const std::vector<Instance> instances = buildInstances(config.averageDegree, error);
    if (instances.empty()) {
        log << "Erro ao gerar as instâncias de treino: " << error << "\n";
        return 1;
    }

    log << "Instâncias de treino: " << instances.size() << " (k = 8, 10, 12 × n = 300, 1.000, 3.000 × "
        << kInstancesPerCombination << " seeds), " << config.seedsPerInstance << " execuções por instância, orçamento de "
        << formatThousands(config.budget) << " candidatos por execução\n";

    writeRunsHeader(runsCsv);
    summaryCsv << "pass,item,option,solved,runs,success_rate,mean_candidates,mean_time_ms,chosen\n";

    Calibrator calibrator{config, instances, runsCsv, summaryCsv, log, config.budget, {}, 0};

    // Ponto de partida fixo (os padrões do algoritmo antes da calibração), para a calibração dar sempre o mesmo
    // resultado mesmo depois que os padrões do GeneticConfig mudaram. Sem estagnação e sem limite de gerações: o
    // orçamento de candidatos manda.
    GeneticConfig current;
    current.populationSize = 100;
    current.fitness = FitnessKind::Edges;
    current.selection = SelectionKind::Tournament;
    current.tournamentSize = 2;
    current.crossover = CrossoverKind::OnePoint;
    current.crossoverRate = 0.9;
    current.mutation = MutationKind::Random;
    current.mutationRate = 0.1;
    current.perpetuation = PerpetuationKind::Elitism;
    current.eliteCount = 2;
    current.stagnationLimit = 0;
    current.maxGenerations = 100000000;

    // Itens a–f: busca coordenada, em rodadas, até nenhuma escolha mudar.
    const std::vector<Item> items = buildItems();
    for (int pass = 1; pass <= config.maxPasses; ++pass) {
        log << "\n=== Rodada " << pass << " (itens a–f) ===\n";
        bool changed = false;
        for (const Item& item : items) {
            if (calibrator.calibrateItem(item, std::to_string(pass), current)) changed = true;
        }
        if (!changed) {
            log << "\nNenhuma escolha mudou nesta rodada: a busca coordenada terminou.\n";
            break;
        }
    }

    // Item g, com os itens a–f já escolhidos e um orçamento 10 vezes maior: com o orçamento normal, ele acaba antes
    // de a estagnação ter chance de disparar, e a pergunta é justamente se vale desistir quando ainda sobra orçamento.
    calibrator.budget = config.budget * 10;
    log << "\n=== Critério de parada (item g), com orçamento de " << formatThousands(calibrator.budget)
        << " candidatos ===\n";
    calibrator.calibrateItem(buildStagnationItem(), "g", current);

    best = current;
    return calibrator.status;
}
