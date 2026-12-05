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
#include <utility>   // std::swap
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
     * Sorteia, entre os candidatos de uma posição, um funcionário que não aparece em nenhum gene do indivíduo.
     *
     * @param genes Os genes do indivíduo (posições ainda vazias valem -1).
     * @param positionCandidates Os candidatos da posição (os funcionários com o papel dela).
     * @param random O gerador de números aleatórios.
     * @return O funcionário sorteado, ou -1 se nenhum candidato estiver livre.
     */
    int randomFreeCandidate(const std::vector<int> &genes, const std::vector<int> &positionCandidates, Random &random)
    {
        int k = static_cast<int>(genes.size());
        int size = static_cast<int>(positionCandidates.size());

        // Tentativa de otimização: sorteia direto da lista e confere se está livre.
        // O indivíduo usa só k funcionários, então numa empresa grande quase todo candidato está livre
        // e a primeira tentativa já dá certo. Cada candidato livre continua com a mesma chance de sair.
        for (int attempt = 0; attempt < 10; ++attempt)
        {
            int person = positionCandidates[random.below(size)];

            if (!alreadyInUse(genes, k, person))
            {
                return person;
            }
        }

        // Muitas tentativas sem sucesso (quase todos os candidatos estão em uso): monta a lista dos livres.
        std::vector<int> free;

        for (int person : positionCandidates)
        {
            if (!alreadyInUse(genes, k, person)) // verifica todas as posições
            {
                free.push_back(person);
            }
        }

        if (free.empty())
        {
            return -1;
        }

        return free[random.below(static_cast<int>(free.size()))];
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
            individual.genes[j] = randomFreeCandidate(individual.genes, candidates[j], random);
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

    /**
     * Troca o gene da posição j entre dois filhos. É a operação básica dos três tipos de cruzamento: os filhos
     * começam como cópias dos pais, e o cruzamento decide quais posições trocar.
     *
     * @param childA O primeiro filho.
     * @param childB O segundo filho.
     * @param j A posição a ser trocada.
     */
    void swapGene(Individual &childA, Individual &childB, int j)
    {
        int temp = childA.genes[j];
        childA.genes[j] = childB.genes[j];
        childB.genes[j] = temp;
    }

    /**
     * Cruzamento de um ponto: sorteia um corte entre 1 e k - 1 e troca todos os genes a partir dele.
     *
     * Exemplo com k = 5 e corte 2: A = [a0 a1 a2 a3 a4] e B = [b0 b1 b2 b3 b4] viram
     * [a0 a1 b2 b3 b4] e [b0 b1 a2 a3 a4].
     *
     * @param childA O primeiro filho (começa como cópia do pai A).
     * @param childB O segundo filho (começa como cópia do pai B).
     * @param random O gerador de números aleatórios.
     */
    void onePointCrossover(Individual &childA, Individual &childB, Random &random)
    {
        int k = static_cast<int>(childA.genes.size());
        int cut = 1 + random.below(k - 1); // entre 1 e k - 1: cada filho fica com pelo menos um gene de cada pai

        for (int j = cut; j < k; ++j)
        {
            swapGene(childA, childB, j); // Troca cada um dos genes depois do corte
        }
    }

    /**
     * Cruzamento de dois pontos: sorteia dois cortes e troca só os genes entre eles.
     * [primeiro_corte, segundo_corte) é o intervalo fechado à esquerda e aberto à direita.
     *
     * Exemplo com k = 5 e cortes 1 e 3: A = [a0 a1 a2 a3 a4] e B = [b0 b1 b2 b3 b4] viram
     * [a0 b1 b2 a3 a4] e [b0 a1 a2 b3 b4].
     *
     * @param childA O primeiro filho (começa como cópia do pai A).
     * @param childB O segundo filho (começa como cópia do pai B).
     * @param random O gerador de números aleatórios.
     */
    void twoPointCrossover(Individual &childA, Individual &childB, Random &random)
    {
        int k = static_cast<int>(childA.genes.size());
        int first = 1 + random.below(k - 1);
        int second = 1 + random.below(k - 1);

        if (first > second)
        {
            int temp = first;
            first = second;
            second = temp;
        }

        // Se os cortes caírem no mesmo lugar, nada é trocado e os filhos ficam iguais aos pais.
        for (int j = first; j < second; ++j)
        {
            swapGene(childA, childB, j);
        }
    }

    /**
     * Cruzamento uniforme: cada posição é trocada com 50% de chance, independente das outras.
     *
     * @param childA O primeiro filho (começa como cópia do pai A).
     * @param childB O segundo filho (começa como cópia do pai B).
     * @param random O gerador de números aleatórios.
     */
    void uniformCrossover(Individual &childA, Individual &childB, Random &random)
    {
        int k = static_cast<int>(childA.genes.size());

        for (int j = 0; j < k; ++j)
        {
            if (random.below(2) == 1)
            {
                swapGene(childA, childB, j);
            }
        }
    }

    /**
     * Cruza dois filhos (que começam como cópias dos pais) com o tipo de cruzamento da configuração. O
     * cruzamento só acontece com chance `crossoverRate`; senão, os filhos continuam cópias dos pais.
     *
     * Como o gene j dos dois pais sempre tem o papel da posição j, o filho também tem.
     *
     * @param childA O primeiro filho (começa como cópia do pai A).
     * @param childB O segundo filho (começa como cópia do pai B).
     * @param config A configuração do algoritmo.
     * @param random O gerador de números aleatórios.
     */
    void crossover(Individual &childA, Individual &childB, const GeneticConfig &config, Random &random)
    {
        if (childA.genes.size() < 2)
        {
            return; // com uma posição só, não há o que combinar
        }

        if (random.uniform() >= config.crossoverRate) // Deve haver cruzamento ou não?
        {
            return; // sem cruzamento: os filhos são cópias dos pais
        }

        switch (config.crossover)
        {
        case CrossoverKind::OnePoint:
            onePointCrossover(childA, childB, random);
            break;
        case CrossoverKind::TwoPoint:
            twoPointCrossover(childA, childB, random);
            break;
        case CrossoverKind::Uniform:
            uniformCrossover(childA, childB, random);
            break;
        }
    }

    /**
     * Reparo: depois do cruzamento, o mesmo funcionário pode ter ficado em duas posições (ele veio de um pai
     * numa posição e do outro pai em outra). A primeira ocorrência fica, e cada repetição é trocada por um
     * funcionário livre sorteado entre os candidatos da posição.
     *
     * Exemplo: A = [Ana, Bia, Caio] e B = [Davi, Ana, Eva] (Ana tem o papel das posições 0 e 1). Com corte 1, o
     * filho [Ana, Ana, Eva] repete a Ana, e a posição 1 recebe outro funcionário livre com o papel dela.
     *
     * @param individual O indivíduo a ser reparado.
     * @param candidates Os candidatos de cada posição.
     * @param random O gerador de números aleatórios.
     */
    void repair(Individual &individual, const std::vector<std::vector<int>> &candidates, Random &random)
    {
        int k = static_cast<int>(individual.genes.size());

        for (int j = 0; j < k; ++j)
        {
            if (alreadyInUse(individual.genes, j, individual.genes[j]))
            {
                // Repetido, já aparece numa posição anterior então trocamos o atual
                individual.genes[j] = randomFreeCandidate(individual.genes, candidates[j], random);
            }
        }
    }

    /**
     * Sorteia um substituto para a posição j dando preferência a quem colabora com alguém já escolhido para
     * uma posição vizinha de j no molde. A ideia é tentar consertar uma colaboração que falta.
     *
     * Exemplo: no molde, a posição j (Dev) precisa colaborar com a posição 0 (Tech Lead), e o indivíduo
     * escolheu a Ana para a posição 0. Os Devs livres que colaboram com a Ana têm a preferência.
     *
     * @param genes Os genes do indivíduo.
     * @param j A posição que vai mudar.
     * @param pattern O molde da equipe.
     * @param company O grafo social da empresa.
     * @param positionCandidates Os candidatos da posição j.
     * @param random O gerador de números aleatórios.
     * @return O funcionário sorteado, ou -1 se nenhum candidato estiver livre.
     */
    int neighborhoodCandidate(const std::vector<int> &genes, int j, const Graph &pattern, const Graph &company,
                              const std::vector<int> &positionCandidates, Random &random)
    {
        int k = static_cast<int>(genes.size());
        std::vector<int> preferred; // livres que colaboram com o escolhido de alguma posição vizinha

        // Percorre os colaboradores, na empresa, de quem ocupa as posições vizinhas de j.
        for (int neighbor : pattern.neighbors(j))
        {
            for (int person : company.neighbors(genes[neighbor]))
            {
                if (company.role(person) != pattern.role(j))
                {
                    continue; // papel errado para a posição j
                }

                if (alreadyInUse(genes, k, person))
                {
                    continue; // já está no indivíduo
                }

                if (alreadyInUse(preferred, static_cast<int>(preferred.size()), person))
                {
                    continue; // já entrou na lista (colabora com mais de um vizinho)
                }

                preferred.push_back(person);
            }
        }

        if (preferred.empty())
        {
            // Ninguém livre colabora com os vizinhos: sorteia como na mutação aleatória.
            return randomFreeCandidate(genes, positionCandidates, random);
        }

        return preferred[random.below(static_cast<int>(preferred.size()))];
    }

    /**
     * Mutação: cada gene muda com chance `mutationRate`, recebendo outro funcionário livre com o papel da
     * posição. É o que traz genes novos para a população, sem ela ficamos reféns de mínimos locais.
     *
     * @param individual O indivíduo a ser mutado.
     * @param pattern O molde da equipe.
     * @param company O grafo social da empresa.
     * @param candidates Os candidatos de cada posição.
     * @param config A configuração do algoritmo.
     * @param random O gerador de números aleatórios.
     */
    void mutate(Individual &individual, const Graph &pattern, const Graph &company,
                const std::vector<std::vector<int>> &candidates, const GeneticConfig &config, Random &random)
    {
        int k = static_cast<int>(individual.genes.size());

        for (int j = 0; j < k; ++j)
        {
            if (random.uniform() >= config.mutationRate)
            {
                continue; // este gene não muda
            }

            int person = -1;

            if (config.mutation == MutationKind::Random)
            {
                person = randomFreeCandidate(individual.genes, candidates[j], random);
            }

            else
            {
                person = neighborhoodCandidate(individual.genes, j, pattern, company, candidates[j], random);
            }

            if (person >= 0) // -1: nenhum candidato livre, o gene fica como está
            {
                individual.genes[j] = person;
            }
        }
    }

    /**
     * Cria dois filhos: escolhe dois pais pela seleção, cruza, repara e aplica a mutação.
     * Nesse passo os filhos ainda não são avaliados.
     *
     * @param population A população atual, ordenada do melhor para o pior.
     * @param pattern O molde da equipe.
     * @param company O grafo social da empresa.
     * @param candidates Os candidatos de cada posição.
     * @param config A configuração do algoritmo.
     * @param random O gerador de números aleatórios.
     * @param childA Saída: o primeiro filho.
     * @param childB Saída: o segundo filho.
     */
    void makeChildren(const std::vector<Individual> &population, const Graph &pattern, const Graph &company,
                      const std::vector<std::vector<int>> &candidates, const GeneticConfig &config, Random &random,
                      Individual &childA, Individual &childB)
    {
        // Os filhos começam como cópias dos pais; o cruzamento troca genes entre eles.
        childA = population[selectParent(population, config, random)];
        childB = population[selectParent(population, config, random)];

        crossover(childA, childB, config, random);
        repair(childA, candidates, random);
        repair(childB, candidates, random);

        mutate(childA, pattern, company, candidates, config, random);
        mutate(childB, pattern, company, candidates, config, random);
    }

    /**
     * Uma geração nos modos geracional e elitismo: monta uma população nova de filhos, que substitui a atual.
     * No elitismo, os `eliteCount` melhores da população atual entram primeiro na nova, sem mudar (e sem ser
     * avaliados de novo, porque já têm nota). Assim a melhor equipe já vista nunca se perde.
     *
     * @param population A população atual, ordenada do melhor para o pior. No fim, vira a nova população.
     * @param pattern O molde da equipe.
     * @param company O grafo social da empresa.
     * @param ctx O contexto da busca, usado para registrar os passos.
     * @param candidates Os candidatos de cada posição.
     * @param config A configuração do algoritmo.
     * @param random O gerador de números aleatórios.
     * @return true se a busca deve continuar, false se deve parar (resposta do ctx.step).
     */
    bool replaceGeneration(std::vector<Individual> &population, const Graph &pattern, const Graph &company,
                           SearchContext &ctx, const std::vector<std::vector<int>> &candidates,
                           const GeneticConfig &config, Random &random)
    {
        int size = config.populationSize;
        std::vector<Individual> children;

        if (config.perpetuation == PerpetuationKind::Elitism)
        {
            for (int i = 0; i < config.eliteCount && i < size; ++i)
            {
                children.push_back(population[i]); // os melhores passam direto
            }
        }

        while (static_cast<int>(children.size()) < size)
        {
            Individual childA;
            Individual childB;
            makeChildren(population, pattern, company, candidates, config, random, childA, childB);

            if (!evaluate(pattern, company, ctx, childA, config.fitness))
            {
                return false;
            }

            children.push_back(childA);

            // Com população de tamanho ímpar, o último par só aproveita o primeiro filho.
            if (static_cast<int>(children.size()) < size)
            {
                if (!evaluate(pattern, company, ctx, childB, config.fitness))
                {
                    return false;
                }

                children.push_back(childB);
            }
        }

        population = children;
        return true;
    }

    /**
     * Steady-state: o filho entra no lugar do pior indivíduo da população, mas só se for melhor que ele (senão,
     * é descartado). Depois, o filho "sobe" até a posição certa, para a população continuar ordenada do melhor
     * para o pior (insertion sort).
     *
     * @param population A população, ordenada do melhor para o pior.
     * @param child O filho, já avaliado.
     */
    void replaceWorst(std::vector<Individual> &population, const Individual &child)
    {
        int last = static_cast<int>(population.size()) - 1;

        if (!betterThan(child, population[last]))
        {
            return; // não é melhor que o pior: descartado
        }

        population[last] = child;

        for (int i = last; i > 0 && betterThan(population[i], population[i - 1]); --i)
        {
            std::swap(population[i], population[i - 1]);
        }
    }

    /**
     * Uma "geração" no modo steady-state: nascem `populationSize` filhos, de dois em dois, e cada um entra na
     * população na hora (no lugar do pior, se for melhor que ele). Os próximos pais já podem ser esses filhos.
     *
     * @param population A população atual, ordenada do melhor para o pior (e que continua ordenada).
     * @param pattern O molde da equipe.
     * @param company O grafo social da empresa.
     * @param ctx O contexto da busca, usado para registrar os passos.
     * @param candidates Os candidatos de cada posição.
     * @param config A configuração do algoritmo.
     * @param random O gerador de números aleatórios.
     * @return true se a busca deve continuar, false se deve parar (resposta do ctx.step).
     */
    bool steadyStateGeneration(std::vector<Individual> &population, const Graph &pattern, const Graph &company,
                               SearchContext &ctx, const std::vector<std::vector<int>> &candidates,
                               const GeneticConfig &config, Random &random)
    {
        for (int born = 0; born < config.populationSize; born += 2)
        {
            Individual childA;
            Individual childB;
            makeChildren(population, pattern, company, candidates, config, random, childA, childB);

            if (!evaluate(pattern, company, ctx, childA, config.fitness))
            {
                return false;
            }

            replaceWorst(population, childA);

            if (born + 1 < config.populationSize)
            {
                if (!evaluate(pattern, company, ctx, childB, config.fitness))
                {
                    return false;
                }

                replaceWorst(population, childB);
            }
        }

        return true;
    }

    /**
     * Encontra a maior nota da população.
     *
     * @param population A população.
     * @return A nota do melhor indivíduo.
     */
    double bestFitness(const std::vector<Individual> &population)
    {
        double best = population[0].fitness;

        for (const Individual &individual : population)
        {
            if (individual.fitness > best)
            {
                best = individual.fitness;
            }
        }

        return best;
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
    bool stop = false; // vira true quando o ctx.step manda parar (achou a equipe ou estourou o tempo)

    // Geração 0: população inicial aleatória.
    std::vector<Individual> population;
    for (int i = 0; i < config.populationSize && !stop; ++i)
    {
        Individual individual = randomIndividual(candidates, random);
        stop = !evaluate(pattern, company, ctx, individual, config.fitness);
        population.push_back(individual);
    }

    // Para o critério de estagnação: a melhor nota já vista e em que geração ela apareceu.
    double best = stop ? 0.0 : bestFitness(population);
    int lastImprovement = 0;

    // Próximas gerações, até achar a equipe, chegar no limite de gerações ou estagnar.
    for (int generation = 1; generation < config.maxGenerations && !stop; ++generation)
    {
        // Ordena do melhor para o pior.
        std::sort(population.begin(), population.end(), betterThan);

        if (config.perpetuation == PerpetuationKind::SteadyState)
        {
            stop = !steadyStateGeneration(population, pattern, company, ctx, candidates, config, random);
        }

        else
        {
            stop = !replaceGeneration(population, pattern, company, ctx, candidates, config, random);
        }

        if (stop)
        {
            break; // achou a equipe ou estourou o tempo
        }

        double generationBest = bestFitness(population);

        if (generationBest > best)
        {
            best = generationBest;
            lastImprovement = generation;
        }

        else if (config.stagnationLimit > 0 && generation - lastImprovement >= config.stagnationLimit)
        {
            break; // estagnou: muitas gerações sem melhorar a melhor nota
        }
    }

    // O contexto conta os Match registrados pelo evaluate e guarda uma cópia da primeira equipe válida.
    bool foundMatch = ctx.matchCount() > 0;

    if (foundMatch)
    {
        mapping = ctx.firstMatch();
    }

    return foundMatch;
}
