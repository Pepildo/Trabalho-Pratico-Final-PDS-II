#include "BancoDeQuestoes.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <random>

// Construtores
BancoDeQuestoes::BancoDeQuestoes() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

BancoDeQuestoes::BancoDeQuestoes(const std::string& arquivo) {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    bool ok = carregar(arquivo);
    if (!ok) {
        std::cerr << "[BancoDeQuestoes] Falha ao carregar arquivo no construtor: "
                  << arquivo << "\n";
    }
}

// --- Funções auxiliares internas (arquivo local) ---
namespace {
    // Remove '\r' no final de linhas (problemas de CRLF)
    inline void limparCR(std::string &linha) {
        linha.erase(std::remove(linha.begin(), linha.end(), '\r'), linha.end());
    }
}

// --- Arquivo ---
bool BancoDeQuestoes::carregar(const std::string& arquivo) {
    std::ifstream arq(arquivo);
    if (!arq.is_open()) {
        std::cerr << "[BancoDeQuestoes] Erro ao abrir arquivo para leitura: "
                  << arquivo << "\n";
        return false;
    }

    m_arquivo = arquivo;
    m_questoes.clear();

    std::string linha;
    int numLinha = 0;
    while (std::getline(arq, linha)) {
        ++numLinha;
        limparCR(linha);

        if (linha.empty())
            continue;

        std::stringstream ss(linha);
        std::string enun, disciplina, dificuldadeStr;
        std::vector<std::string> alternativas(4);
        int indiceCorreta = -1;

        // Campos básicos
        if (!std::getline(ss, enun, '|') ||
            !std::getline(ss, disciplina, '|') ||
            !std::getline(ss, dificuldadeStr, '|')) {
            std::cerr << "[BancoDeQuestoes] Linha " << numLinha
                      << ": campos básicos faltando.\n";
            continue;
        }

        // Alternativas
        bool alternativasOk = true;
        for (int i = 0; i < 4; ++i) {
            if (!std::getline(ss, alternativas[i], '|')) {
                std::cerr << "[BancoDeQuestoes] Linha " << numLinha
                          << ": alternativas insuficientes (esperado 4).\n";
                alternativasOk = false;
                break;
            }
        }
        if (!alternativasOk)
            continue;

        // Índice da correta
        if (!(ss >> indiceCorreta)) {
            std::cerr << "[BancoDeQuestoes] Linha " << numLinha
                      << ": índice da alternativa correta inválido.\n";
            continue;
        }

        // Dificuldade
        int dificuldade = 0;
        try {
            dificuldade = std::stoi(dificuldadeStr);
        } catch (...) {
            std::cerr << "[BancoDeQuestoes] Linha " << numLinha
                      << ": dificuldade inválida: '" << dificuldadeStr << "'.\n";
            continue;
        }

        // Validações semânticas
        if (enun.empty()) {
            std::cerr << "[BancoDeQuestoes] Linha " << numLinha
                      << ": enunciado vazio, ignorando.\n";
            continue;
        }

        if (indiceCorreta < 0 || indiceCorreta >= 4) {
            std::cerr << "[BancoDeQuestoes] Linha " << numLinha
                      << ": índice da correta fora do intervalo [0,3].\n";
            continue;
        }

        // Cria questão válida
        try {
            Questao q(enun, alternativas, indiceCorreta, disciplina, dificuldade);
            m_questoes.push_back(q);
        } catch (const std::exception& e) {
            std::cerr << "[BancoDeQuestoes] Linha " << numLinha
                      << ": exceção ao criar Questao: " << e.what() << "\n";
            continue;
        } catch (...) {
            std::cerr << "[BancoDeQuestoes] Linha " << numLinha
                      << ": erro desconhecido ao criar Questao.\n";
            continue;
        }
    }

    return true;
}

bool BancoDeQuestoes::salvar() {
    if (m_arquivo.empty()) {
        std::cerr << "[BancoDeQuestoes] Arquivo original nao definido em salvar().\n";
        return false;
    }
    return salvarComo(m_arquivo);
}

bool BancoDeQuestoes::salvarComo(const std::string& arquivo) {
    std::ofstream arq(arquivo);
    if (!arq.is_open()) {
        std::cerr << "[BancoDeQuestoes] Erro ao abrir arquivo para escrita: "
                  << arquivo << "\n";
        return false;
    }

    int linha = 0;
    for (const auto& q : m_questoes) {
        ++linha;
        const auto& alts = q.alternativas();

        // Garantir pelo menos 4 strings (preenche com vazio se faltar)
        std::string a0 = (alts.size() > 0 ? alts[0] : "");
        std::string a1 = (alts.size() > 1 ? alts[1] : "");
        std::string a2 = (alts.size() > 2 ? alts[2] : "");
        std::string a3 = (alts.size() > 3 ? alts[3] : "");

        int idxCorreta = q.indiceCorreta();
        if (idxCorreta < 0 || idxCorreta > 3) {
            std::cerr << "[BancoDeQuestoes] Questao na posição " << linha
                      << " possui índice de correta inválido (" << idxCorreta
                      << "), ignorando ao salvar.\n";
            continue;
        }

        arq << q.enunciado() << "|"
            << q.disciplina() << "|"
            << q.dificuldade() << "|"
            << a0 << "|"
            << a1 << "|"
            << a2 << "|"
            << a3 << "|"
            << idxCorreta << "\n";
    }

    return true;
}

// --- CRUD ---
void BancoDeQuestoes::adicionar(const Questao& q) {
    m_questoes.push_back(q);
}

bool BancoDeQuestoes::remover(int indice) {
    if (indice < 0 || indice >= static_cast<int>(m_questoes.size())) {
        std::cerr << "[BancoDeQuestoes] remover(): índice inválido: "
                  << indice << "\n";
        return false;
    }
    m_questoes.erase(m_questoes.begin() + indice);
    return true;
}

bool BancoDeQuestoes::atualizar(int indice, const Questao& nova) {
    if (indice < 0 || indice >= static_cast<int>(m_questoes.size())) {
        std::cerr << "[BancoDeQuestoes] atualizar(): índice inválido: "
                  << indice << "\n";
        return false;
    }
    m_questoes[indice] = nova;
    return true;
}

// --- Informações ---
int BancoDeQuestoes::quantidade() const {
    return static_cast<int>(m_questoes.size());
}

bool BancoDeQuestoes::vazio() const {
    return m_questoes.empty();
}

const Questao* BancoDeQuestoes::obter(int indice) const {
    if (indice < 0 || indice >= static_cast<int>(m_questoes.size())) {
        std::cerr << "[BancoDeQuestoes] obter(): índice inválido: "
                  << indice << "\n";
        return nullptr;
    }
    return &m_questoes[indice];
}

// --- Buscas ---
std::vector<int> BancoDeQuestoes::buscarPorTexto(const std::string& txt) const {
    std::vector<int> achados;
    if (txt.empty())
        return achados;

    for (int i = 0; i < static_cast<int>(m_questoes.size()); ++i) {
        if (m_questoes[i].enunciado().find(txt) != std::string::npos)
            achados.push_back(i);
    }
    return achados;
}

std::vector<int> BancoDeQuestoes::buscarPorDisciplina(const std::string& disc) const {
    std::vector<int> achados;
    if (disc.empty())
        return achados;

    for (int i = 0; i < static_cast<int>(m_questoes.size()); ++i)
        if (m_questoes[i].disciplina() == disc)
            achados.push_back(i);
    return achados;
}

std::vector<int> BancoDeQuestoes::buscarPorDificuldade(int dif) const {
    std::vector<int> achados;
    for (int i = 0; i < static_cast<int>(m_questoes.size()); ++i)
        if (m_questoes[i].dificuldade() == dif)
            achados.push_back(i);
    return achados;
}

// --- Seleção aleatória ---
std::vector<Questao> BancoDeQuestoes::selecionarAleatorias(int qtd) const {
    std::vector<Questao> escolhidas;
    if (m_questoes.empty() || qtd <= 0)
        return escolhidas;

    int total = static_cast<int>(m_questoes.size());
    if (qtd > total)
        qtd = total;

    // Cria vetor de índices [0..total-1]
    std::vector<int> indices(total);
    for (int i = 0; i < total; ++i) {
        indices[i] = i;
    }

    // Embaralha os índices
    static std::mt19937 gerador(static_cast<unsigned int>(std::time(nullptr)));
    std::shuffle(indices.begin(), indices.end(), gerador);

    // Pega as primeiras 'qtd' questões
    for (int i = 0; i < qtd; ++i) {
        escolhidas.push_back(m_questoes[indices[i]]);
    }

    return escolhidas;
}

std::vector<Questao> BancoDeQuestoes::filtrarQuestoes(const std::string& disciplina, int dificuldade) const {
    std::vector<Questao> filtradas;

    for (const auto& q : m_questoes) {
        if ((disciplina.empty() || q.disciplina() == disciplina) &&
            (dificuldade == -1 || q.dificuldade() == dificuldade)) 
        {
            filtradas.push_back(q);
        }
    }

    return filtradas;
}

bool BancoDeQuestoes::existeDisciplina(const std::string& disciplina) const {
    
    if (disciplina.empty()) return true; 

    for (const auto& q : m_questoes) {
        if (q.disciplina() == disciplina) {
            return true;
        }
    }
    return false;
}