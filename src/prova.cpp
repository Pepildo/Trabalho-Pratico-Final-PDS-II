#include <iostream>
#include <fstream>
#include <algorithm>
#include <random>
#include <chrono>

#include "prova.hpp"

// Construtor
Prova::Prova() {
    m_titulo = "Prova (Sem Titulo)";
}

void Prova::setTitulo(const std::string& titulo) {
    if (titulo.find_first_not_of(" \t\r\n") == std::string::npos) {
        std::cerr << "[Prova] Título vazio não permitido.\n";
        return;
    }
    m_titulo = titulo;
}

void Prova::limparProva() {
    m_listaDeQuestoes.clear();
}

void Prova::adicionarQuestao(const Questao& questao) {
    m_listaDeQuestoes.push_back(questao);
}

bool Prova::gerarProvaAleatoria(
    BancoDeQuestoes& banco,
    int numQuestoes,
    const std::string& disciplinaFiltro,
    int dificuldadeFiltro
) {
    if (numQuestoes <= 0) {
        std::cerr << "[Prova] Número de questões deve ser maior que zero.\n";
        return false;
    }

    // 1. Filtrar questões
    std::vector<Questao> questoesFiltradas =
        banco.filtrarQuestoes(disciplinaFiltro, dificuldadeFiltro);

    if (questoesFiltradas.empty()) {
        std::cerr << "[Prova] Nenhuma questão encontrada pelos filtros aplicados.\n";
        return false;
    }

    if ((int)questoesFiltradas.size() < numQuestoes) {
        std::cerr << "[Prova] Questões insuficientes: "
                  << questoesFiltradas.size()
                  << " disponíveis, mas " << numQuestoes
                  << " foram solicitadas.\n";
        return false;
    }

    // 2. Embaralhar com random engine adequado
    unsigned seed = std::chrono::high_resolution_clock::now()
                        .time_since_epoch().count();
    std::mt19937 rng(seed);
    std::shuffle(questoesFiltradas.begin(), questoesFiltradas.end(), rng);

    // 3. Limpar prova atual
    limparProva();

    // 4. Selecionar as primeiras 'numQuestoes'
    m_listaDeQuestoes.reserve(numQuestoes);
    for (int i = 0; i < numQuestoes; ++i) {
        m_listaDeQuestoes.push_back(questoesFiltradas[i]);
    }

    std::cout << "[Prova] Prova gerada com " << numQuestoes
              << " questões.\n";
    return true;
}

bool Prova::exportarParaTXT(const std::string& nomeArquivo) {
    if (m_listaDeQuestoes.empty()) {
        std::cerr << "[Prova] Não é possível exportar prova vazia.\n";
        return false;
    }

    std::ofstream arquivo(nomeArquivo);
    if (!arquivo.is_open()) {
        std::cerr << "[Prova] Falha ao abrir arquivo: " << nomeArquivo << "\n";
        return false;
    }

    arquivo << "========================================\n";
    arquivo << "        " << m_titulo << "\n";
    arquivo << "========================================\n\n";
    arquivo << "Instituicao: ___________________________\n";
    arquivo << "Professor(a): __________________________\n";
    arquivo << "Aluno(a): ______________________________\n\n";
    arquivo << "----------------------------------------\n\n";

    int numero = 1;
    for (const Questao& q : m_listaDeQuestoes) {
        arquivo << "--- Questao " << numero++ << " ---\n";
        q.exibir(arquivo, false);
        arquivo << "\n\n";
    }

    std::cout << "[Prova] Prova exportada para '" << nomeArquivo << "'.\n";
    return true;
}

void Prova::exibirProvaNoConsole() {
    std::cout << "\n--- Exibindo Prova ---\n";
    std::cout << "Titulo: " << m_titulo << "\n";
    std::cout << "Total de Questoes: " << m_listaDeQuestoes.size()
              << "\n\n";

    int numero = 1;
    for (const Questao& q : m_listaDeQuestoes) {
        std::cout << "--- Questao " << numero++ << " ---\n";
        q.exibir(std::cout, false);
        std::cout << "\n";
    }
}
