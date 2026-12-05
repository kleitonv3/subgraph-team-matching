// Algoritmo genético
//
// ---------------------------------------------------------------------------------------------
// Ideia
// ---------------------------------------------------------------------------------------------
// Em vez de testar todos os candidatos como a força bruta, o algoritmo mantém uma população de
// candidatos (indivíduos), dá uma nota a cada um (fitness) e, a cada geração, cria indivíduos novos a
// partir dos melhores, até encontrar uma equipe válida ou desistir.
//
// Um indivíduo tem k genes: genes[j] é o funcionário escolhido para a posição j do molde (o mesmo
// formato do mapping da força bruta). O gene j só recebe funcionários com o papel da posição j, então o
// papel nunca está errado, e ninguém se repete dentro de um indivíduo. Só falta acertar as colaborações.
// ---------------------------------------------------------------------------------------------

#include "genetic.hpp"

#include <algorithm> // std::sort
#include <vector>

#include "generator.hpp" // Random: sorteios reprodutíveis a partir de uma seed
#include "solver.hpp"

GeneticConfig &geneticConfig()
{
    static GeneticConfig config;
    return config;
}

namespace
{
    /**
     * Um candidato/cromossomo da população.
     */
    struct Individual
    {
        std::vector<int> genes; // genes[j] = funcionário escolhido para a posição j do molde
        int satisfiedEdges = 0; // quantas colaborações exigidas pelo molde existem entre os escolhidos
        double fitness = 0.0;   // nota usada para comparar indivíduos
    };

    /**
     * Verifica se a empresa tem funcionários suficientes de cada papel para preencher o molde.
     * Se não tiver, não existe equipe possível.
     * O único caso em que podemos ter certeza que não existe solução.
     *
     * @param pattern O molde da equipe.
     * @param company O grafo social da empresa.
     * @return true se cada papel tem pelo menos tantos funcionários quanto posições no molde.
     */
    bool hasEnoughPeople(const Graph &pattern, const Graph &company)
    {
        int needed[kRoleCount] = {};
        int available[kRoleCount] = {};

        for (int j = 0; j < pattern.vertexCount(); ++j)
        {
            ++needed[static_cast<int>(pattern.role(j))];
        }

        for (int v = 0; v < company.vertexCount(); ++v)
        {
            ++available[static_cast<int>(company.role(v))];
        }

        for (int r = 0; r < kRoleCount; ++r)
        {
            if (available[r] < needed[r])
            {
                return false; // não há funcionários suficientes do papel r
            }
        }

        return true;
    }

    /**
     * Monta, para cada posição do molde, a lista de funcionários que podem ocupá-la (os que têm o papel da
     * posição). Os genes só são sorteados dessas listas, então o papel de um indivíduo nunca está errado.
     *
     * @param pattern O molde da equipe.
     * @param company O grafo social da empresa.
     * @return candidates[j] = funcionários com o papel da posição j.
     */
    std::vector<std::vector<int>> buildCandidates(const Graph &pattern, const Graph &company)
    {
        int k = pattern.vertexCount();
        std::vector<std::vector<int>> candidates(k);

        for (int j = 0; j < k; ++j)
        {
            for (int v = 0; v < company.vertexCount(); ++v)
            {
                if (company.role(v) == pattern.role(j))
                {
                    candidates[j].push_back(v);
                }
            }
        }

        return candidates;
    }

    /**
     * Verifica se um funcionário já foi usado nas posições anteriores a `index`.
     *
     * @param genes Os genes do indivíduo.
     * @param index Até qual posição verificar (exclusivo).
     * @param person O funcionário a ser verificado.
     * @return true se o funcionário já ocupa alguma posição antes de `index`.
     */
    bool alreadyInUse(const std::vector<int> &genes, int index, int person)
    {
        for (int i = 0; i < index; ++i)
        {
            if (genes[i] == person)
            {
                return true; // em uso
            }
        }

        return false;
    }

    /**
     * Cria um indivíduo aleatório: para cada posição, sorteia um funcionário entre os candidatos da posição
     * que ainda não foi usado.
     *
     * @param candidates Os candidatos de cada posição.
     * @param random O gerador de números aleatórios.
     * @return Um indivíduo novo, ainda sem nota.
     */
    Individual randomIndividual(const std::vector<std::vector<int>> &candidates, Random &random)
    {
        int k = static_cast<int>(candidates.size());
        Individual individual;
        individual.genes.assign(k, -1);

        for (int j = 0; j < k; ++j)
        {
            // Só os candidatos da posição que ainda estão livres (hasEnoughPeople garante que sempre há algum)
            std::vector<int> free;

            for (int person : candidates[j])
            {
                if (!alreadyInUse(individual.genes, j, person))
                {
                    free.push_back(person);
                }
            }

            individual.genes[j] = free[random.below(static_cast<int>(free.size()))];
        }

        return individual;
    }

    /**
     * Calcula a nota (fitness) de um indivíduo e informa o contexto da busca, como a força bruta faz com
     * cada candidato: Match se for uma equipe válida, ou Fail com a primeira colaboração que falta.
     *
     * @param pattern O molde da equipe.
     * @param company O grafo social da empresa.
     * @param ctx O contexto da busca, usado para registrar os passos.
     * @param individual O indivíduo a ser avaliado.
     * @param kind Qual função de fitness usar (F1 ou F2).
     * @return true se a busca deve continuar, false se deve parar (resposta do ctx.step).
     */
    bool evaluate(const Graph &pattern, const Graph &company, SearchContext &ctx, Individual &individual,
                  FitnessKind kind)
    {
        int k = pattern.vertexCount();
        int firstMissingU = -1;
        int firstMissingV = -1;
        std::vector<bool> complete(k, true); // posição j com todas as suas colaborações certas?
        individual.satisfiedEdges = 0;

        for (const auto &edge : pattern.edges())
        {
            int u = edge.first;
            int v = edge.second;

            if (company.hasEdge(individual.genes[u], individual.genes[v]))
            {
                ++individual.satisfiedEdges;
            }

            else
            {
                if (firstMissingU < 0)
                {
                    firstMissingU = u;
                    firstMissingV = v;
                }

                complete[u] = false;
                complete[v] = false;
            }
        }

        // F1: colaborações satisfeitas. F2: F1 + 0,5 por posição completa.
        individual.fitness = individual.satisfiedEdges;

        if (kind == FitnessKind::EdgesComplete)
        {
            for (int j = 0; j < k; ++j)
            {
                if (complete[j])
                {
                    individual.fitness += 0.5;
                }
            }
        }

        if (individual.satisfiedEdges == pattern.edgeCount()) // Encontramos uma equipe válida!
        {
            return ctx.step(individual.genes.data(), k, StepResult::Match);
        }

        return ctx.step(individual.genes.data(), k, StepResult::Fail, firstMissingU, firstMissingV);
    }

    /**
     * Compara dois indivíduos pela nota. Usada para ordenar a população do melhor para o pior.
     *
     * @param a O primeiro indivíduo.
     * @param b O segundo indivíduo.
     * @return true se `a` tem nota maior que `b` (ou seja, `a` vem antes na ordenação).
     */
    bool betterThan(const Individual &a, const Individual &b)
    {
        return a.fitness > b.fitness;
    }

    /**
     * Seleção por roleta: cada indivíduo ocupa uma fatia da roleta proporcional à sua nota, e a roleta é
     * girada uma vez. Quem tem nota maior tem mais chance, mas qualquer um com nota acima de zero pode sair.
     *
     * @param population A população atual.
     * @param random O gerador de números aleatórios.
     * @return O índice do indivíduo escolhido.
     */
    int rouletteSelection(const std::vector<Individual> &population, Random &random)
    {
        int size = static_cast<int>(population.size());
        double total = 0.0;

        for (const Individual &individual : population)
        {
            total += individual.fitness;
        }

        if (total <= 0.0)
        {
            // Todos com nota zero: a roleta não tem fatias, então todos têm a mesma chance.
            return random.below(size);
        }

        // Sorteia um ponto da roleta e anda pelas fatias até chegar nele.
        double point = random.uniform() * total;
        double sum = 0.0;

        for (int i = 0; i < size; ++i)
        {
            sum += population[i].fitness;

            if (point < sum)
            {
                return i;
            }
        }

        return size - 1; // só por segurança (arredondamento de ponto flutuante)
    }

    /**
     * Seleção por torneio: sorteia `tournamentSize` indivíduos (podendo repetir) e escolhe o melhor deles.
     * Quanto maior o torneio, mais difícil um indivíduo fraco ser escolhido.
     *
     * @param population A população atual.
     * @param tournamentSize Quantos indivíduos disputam o torneio.
     * @param random O gerador de números aleatórios.
     * @return O índice do indivíduo escolhido.
     */
    int tournamentSelection(const std::vector<Individual> &population, int tournamentSize, Random &random)
    {
        int size = static_cast<int>(population.size());
        int best = random.below(size);

        for (int i = 1; i < tournamentSize; ++i)
        {
            int challenger = random.below(size);

            if (population[challenger].fitness > population[best].fitness)
            {
                best = challenger;
            }
        }

        return best;
    }

    /**
     * Seleção por ranking: como a roleta, mas a fatia de cada indivíduo depende da sua posição no ranking, e
     * não do valor da nota. Com N indivíduos, o melhor vale N, o segundo N - 1, ..., e o pior vale 1. Assim,
     * um indivíduo com nota muito maior que os outros não domina a roleta logo no começo.
     *
     * A população precisa estar ordenada do melhor para o pior.
     *
     * @param population A população atual, ordenada do melhor para o pior.
     * @param random O gerador de números aleatórios.
     * @return O índice do indivíduo escolhido.
     */
    int rankingSelection(const std::vector<Individual> &population, Random &random)
    {
        int size = static_cast<int>(population.size());
        int total = size * (size + 1) / 2; // N + (N - 1) + ... + 1
        int point = random.below(total);
        int sum = 0;

        for (int i = 0; i < size; ++i)
        {
            sum += size - i; // fatia do indivíduo na posição i do ranking

            if (point < sum)
            {
                return i;
            }
        }

        return size - 1; // não acontece: a soma das fatias é exatamente `total`
    }

    /**
     * Escolhe um pai para a próxima geração usando o tipo de seleção da configuração.
     *
     * @param population A população atual, ordenada do melhor para o pior.
     * @param config A configuração do algoritmo.
     * @param random O gerador de números aleatórios.
     * @return O índice do pai escolhido.
     */
    int selectParent(const std::vector<Individual> &population, const GeneticConfig &config, Random &random)
    {
        switch (config.selection)
        {
        case SelectionKind::Roulette:
            return rouletteSelection(population, random);
        case SelectionKind::Tournament:
            return tournamentSelection(population, config.tournamentSize, random);
        case SelectionKind::Ranking:
            return rankingSelection(population, random);
        }

        return 0; // não acontece: todos os tipos estão no switch
    }
}

/**
 * O algoritmo genético para encontrar uma equipe na empresa que corresponda ao molde.
 *
 * @param pattern O molde da equipe.
 * @param company O grafo social da empresa.
 * @param ctx O contexto da busca, usado para registrar os passos.
 * @param mapping Saída: a primeira equipe válida encontrada.
 * @return true se encontrou uma equipe válida, false caso contrário.
 */
bool geneticAlgorithm(const Graph &pattern, const Graph &company, SearchContext &ctx, std::vector<int> &mapping)
{
    const GeneticConfig &config = geneticConfig();

    if (!hasEnoughPeople(pattern, company))
    {
        // Falta funcionário de algum papel: com certeza não existe equipe.
        return false;
    }

    std::vector<std::vector<int>> candidates = buildCandidates(pattern, company);
    Random random(config.seed);
    bool foundMatch = false;
    bool stop = false;

    // Geração 0: população inicial aleatória.
    std::vector<Individual> population;

    for (int i = 0; i < config.populationSize && !stop; ++i)
    {
        Individual individual = randomIndividual(candidates, random);

        bool keepGoing = evaluate(pattern, company, ctx, individual, config.fitness);

        // Se o indivíduo satisfaz todas as arestas do padrão, encontramos uma solução.
        if (individual.satisfiedEdges == pattern.edgeCount())
        {
            foundMatch = true;
        }

        stop = !keepGoing;
        population.push_back(individual);
    }

    // Próximas gerações: cada filho nasce de um pai escolhido pela seleção.
    for (int generation = 1; generation < config.maxGenerations && !stop; ++generation)
    {
        // Ordena do melhor para o pior (a seleção por ranking depende dessa ordem).
        std::sort(population.begin(), population.end(), betterThan);

        std::vector<Individual> children;

        for (int i = 0; i < config.populationSize && !stop; ++i)
        {
            int parent = selectParent(population, config, random);

            // Por enquanto o filho é uma cópia do pai. O cruzamento (passo 4) e a mutação (passo 5) é que vão
            // criar filhos diferentes dos pais.
            Individual child = population[parent];

            bool keepGoing = evaluate(pattern, company, ctx, child, config.fitness);

            if (child.satisfiedEdges == pattern.edgeCount())
            {
                foundMatch = true;
            }

            stop = !keepGoing;
            children.push_back(child);
        }

        // Os filhos substituem os pais (o passo 6 traz as outras formas de perpetuação).
        population = children;
    }

    if (foundMatch)
    {
        // Se encontramos uma solução, a primeira equipe encontrada (o contexto guarda uma cópia).
        mapping = ctx.firstMatch();
    }

    return foundMatch;
}
