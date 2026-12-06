#include "llm_prompt.hpp"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <map>
#include <ostream>
#include <utility>
#include <vector>

namespace {

// Quantas colaborações vão em cada linha da mensagem.
constexpr int kPairsPerLine = 10;

// "a–b" com os dois nomes em ordem alfabética.
std::pair<std::string, std::string> sortedPair(std::string a, std::string b) {
    if (b < a) std::swap(a, b);
    return {a, b};
}

// Separa os nomes da equipe: vírgula, ponto e vírgula e espaços contam como separador.
std::vector<std::string> splitNames(const std::string& text) {
    std::vector<std::string> names;
    std::string current;
    for (char c : text) {
        if (c == ',' || c == ';' || std::isspace(static_cast<unsigned char>(c))) {
            if (!current.empty()) names.push_back(current);
            current.clear();
        } else {
            current += c;
        }
    }
    if (!current.empty()) names.push_back(current);
    return names;
}

// Acha o funcionário pelo nome usado na mensagem. Aceita também o id sem os zeros à esquerda ("P7" em vez
// de "P07") e o "p" minúsculo, nas empresas sem nomes. Retorna -1 se não achar.
int findPerson(const Graph& company, const std::map<std::string, int>& byName, const std::string& name) {
    const auto found = byName.find(name);
    if (found != byName.end()) return found->second;
    if (name.size() < 2 || (name[0] != 'P' && name[0] != 'p')) return -1;
    for (std::size_t i = 1; i < name.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(name[i]))) return -1;
    }
    const long id = std::strtol(name.c_str() + 1, nullptr, 10);
    if (id < 0 || id >= company.vertexCount() || !company.vertex(static_cast<int>(id)).name.empty()) return -1;
    return static_cast<int>(id);
}

}  // namespace

std::string promptPersonName(const Graph& company, int v) {
    const std::string& name = company.vertex(v).name;
    if (!name.empty()) return name;
    const int width = std::max(2, static_cast<int>(std::to_string(std::max(0, company.vertexCount() - 1)).size()));
    std::string digits = std::to_string(v);
    if (static_cast<int>(digits.size()) < width) digits.insert(0, width - digits.size(), '0');
    return "P" + digits;
}

void writeLlmPrompt(std::ostream& out, const Graph& pattern, const Graph& company, bool allowCode) {
    const std::string exampleA = promptPersonName(company, 0);
    const std::string exampleB = promptPersonName(company, company.vertexCount() > 1 ? 1 : 0);

    out << "Você vai resolver um problema de formação de equipes em uma empresa.\n\n";
    out << "A empresa é descrita por uma lista de funcionários, cada um com um papel (Líder, Dev, Designer, "
           "Arquiteto, QA, DevOps ou Dados), e por uma lista de colaborações: pares de pessoas que já trabalharam "
           "bem juntas. Uma colaboração vale nos dois sentidos ("
        << exampleA << "–" << exampleB << " é o mesmo que " << exampleB << "–" << exampleA << ").\n\n";
    out << "A equipe pedida é descrita por um \"molde\": uma lista de posições numeradas, cada uma com um papel, "
           "e uma lista de colaborações exigidas entre posições.\n\n";
    out << "Uma equipe é uma escolha de um funcionário para cada posição do molde que respeita TODAS as regras:\n";
    out << "1. Cada funcionário ocupa no máximo uma posição (ninguém se repete).\n";
    out << "2. O papel do funcionário é exatamente o papel da posição.\n";
    out << "3. Para cada colaboração exigida entre duas posições, os dois funcionários escolhidos para elas "
           "aparecem como colaboração na lista da empresa.\n\n";
    out << "Colaborações a mais entre os escolhidos não atrapalham. Se existir mais de uma equipe possível, basta "
           "indicar uma. Se nenhuma escolha respeitar todas as regras, responda SEM SOLUÇÃO.\n\n";
    if (allowCode) {
        out << "Você pode escrever e executar código, se quiser. Na justificativa, diga se usou código e como "
               "chegou à resposta.\n\n";
    } else {
        out << "Resolva raciocinando, sem escrever nem executar código.\n\n";
    }

    // Funcionários agrupados por papel, cada grupo em ordem alfabética.
    out << "## Empresa\n\n";
    out << "Funcionários (" << company.vertexCount() << "), agrupados por papel:\n";
    for (int r = 0; r < kRoleCount; ++r) {
        std::vector<std::string> names;
        for (int v = 0; v < company.vertexCount(); ++v) {
            if (static_cast<int>(company.role(v)) == r) names.push_back(promptPersonName(company, v));
        }
        if (names.empty()) continue;
        std::sort(names.begin(), names.end());
        out << "- " << roleDisplayName(static_cast<Role>(r)) << " (" << names.size() << "): ";
        for (std::size_t i = 0; i < names.size(); ++i) out << (i > 0 ? ", " : "") << names[i];
        out << "\n";
    }

    // Colaborações em ordem alfabética (veja o comentário no .hpp).
    std::vector<std::pair<std::string, std::string>> pairs;
    for (const auto& edge : company.edges()) {
        pairs.push_back(sortedPair(promptPersonName(company, edge.first), promptPersonName(company, edge.second)));
    }
    std::sort(pairs.begin(), pairs.end());
    out << "\nColaborações (" << pairs.size() << " pares de pessoas que já trabalharam bem juntas):\n";
    for (std::size_t i = 0; i < pairs.size(); ++i) {
        out << pairs[i].first << "–" << pairs[i].second;
        out << ((i + 1) % kPairsPerLine == 0 || i + 1 == pairs.size() ? "\n" : ", ");
    }

    // Molde: posições numeradas a partir de 1.
    out << "\n## Molde da equipe pedida\n\n";
    out << "Posições (" << pattern.vertexCount() << "): ";
    for (int j = 0; j < pattern.vertexCount(); ++j) {
        out << (j > 0 ? ", " : "") << j + 1 << " = " << roleDisplayName(pattern.role(j));
    }
    std::vector<std::pair<int, int>> required;
    for (const auto& edge : pattern.edges()) {
        required.push_back({std::min(edge.first, edge.second) + 1, std::max(edge.first, edge.second) + 1});
    }
    std::sort(required.begin(), required.end());
    out << ".\nColaborações exigidas entre as posições (" << required.size() << "): ";
    for (std::size_t i = 0; i < required.size(); ++i) {
        out << (i > 0 ? ", " : "") << required[i].first << "–" << required[i].second;
    }
    out << ".\n\n";

    out << "## Formato da resposta\n\n";
    out << "Responda exatamente neste formato:\n\n";
    out << "EQUIPE\n1 (papel) = nome\n2 (papel) = nome\n...\n";
    out << "Justificativa: por que cada colaboração exigida existe.\n";
    out << "Confiança: de 0 a 100%.\n\n";
    out << "ou, se não houver equipe:\n\n";
    out << "SEM SOLUÇÃO\n";
    out << "Justificativa: por que nenhuma escolha funciona.\n";
    out << "Confiança: de 0 a 100%.\n";
}

int checkTeam(std::ostream& out, const Graph& pattern, const Graph& company, const std::string& team) {
    const int k = pattern.vertexCount();
    const std::vector<std::string> names = splitNames(team);
    if (static_cast<int>(names.size()) != k) {
        out << "Erro: a equipe tem " << names.size() << " nomes, mas o molde tem " << k
            << " posições (informe os nomes na ordem das posições 1 a " << k << ")\n";
        return 1;
    }

    std::map<std::string, int> byName;
    for (int v = 0; v < company.vertexCount(); ++v) byName[promptPersonName(company, v)] = v;

    std::vector<int> mapping(k, -1);
    for (int j = 0; j < k; ++j) {
        mapping[j] = findPerson(company, byName, names[j]);
        if (mapping[j] < 0) {
            out << "Erro: \"" << names[j] << "\" (posição " << j + 1 << ") não é um funcionário da empresa\n";
            return 1;
        }
    }

    int wrongRoles = 0;
    int repeated = 0;
    int missing = 0;

    // Regras 1 e 2: ninguém se repete e o papel é o da posição.
    out << "Posições:\n";
    for (int j = 0; j < k; ++j) {
        const int person = mapping[j];
        const std::string name = promptPersonName(company, person);
        out << "  " << j + 1 << " (" << roleDisplayName(pattern.role(j)) << ") = " << name << ": ";
        if (company.role(person) != pattern.role(j)) {
            out << "papel errado (" << name << " é " << roleDisplayName(company.role(person)) << ")";
            ++wrongRoles;
        } else {
            out << "papel certo";
        }
        for (int i = 0; i < j; ++i) {
            if (mapping[i] == person) {
                out << "; repetido (também está na posição " << i + 1 << ")";
                ++repeated;
                break;
            }
        }
        out << "\n";
    }

    // Regra 3: cada colaboração exigida existe na empresa.
    std::vector<std::pair<int, int>> required;
    for (const auto& edge : pattern.edges()) {
        required.push_back({std::min(edge.first, edge.second), std::max(edge.first, edge.second)});
    }
    std::sort(required.begin(), required.end());
    out << "\nColaborações exigidas (" << required.size() << "):\n";
    for (const auto& edge : required) {
        const int a = mapping[edge.first];
        const int b = mapping[edge.second];
        const bool exists = a != b && company.hasEdge(a, b);
        if (!exists) ++missing;
        out << "  " << edge.first + 1 << "–" << edge.second + 1 << ": " << promptPersonName(company, a) << "–"
            << promptPersonName(company, b) << (exists ? " existe" : " NÃO EXISTE") << "\n";
    }

    out << "\nResultado: ";
    if (wrongRoles == 0 && repeated == 0 && missing == 0) {
        out << "equipe válida\n";
        return 0;
    }
    out << "equipe inválida (";
    bool first = true;
    auto part = [&](int count, const char* singular, const char* plural) {
        if (count == 0) return;
        out << (first ? "" : ", ") << count << " " << (count == 1 ? singular : plural);
        first = false;
    };
    part(wrongRoles, "papel errado", "papéis errados");
    part(repeated, "funcionário repetido", "funcionários repetidos");
    part(missing, "colaboração exigida que não existe", "colaborações exigidas que não existem");
    out << ")\n";
    return 2;
}
