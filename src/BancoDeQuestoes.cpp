#include "BancoDeQuestoes.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

BancoDeQuestoes::BancoDeQuestoes() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

BancoDeQuestoes::BancoDeQuestoes(const std::string& arquivo) {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    carregar(arquivo);
}

// --- Arquivo ---
bool BancoDeQuestoes::carregar(const std::string& arquivo) {
    std::ifstream arq(arquivo);
    if (!arq.is_open()) {
        std::cerr << "Erro ao abrir arquivo: " << arquivo << "\n";
        return false;
    }

    m_arquivo = arquivo;
    m_questoes.clear();

    std::string linha;
    while (std::getline(arq, linha)) {
        if (linha.empty()) continue;

        std::stringstream ss(linha);
        std::string enun, disciplina, dificuldadeStr;
        std::vector<std::string> alternativas(4);
        int indiceCorreta = -1;

        std::getline(ss, enun, '|');
        std::getline(ss, disciplina, '|');
        std::getline(ss, dificuldadeStr, '|');
        for (int i = 0; i < 4; ++i)
            std::getline(ss, alternativas[i], '|');
        ss >> indiceCorreta;

        if (!enun.empty()) {
            int dificuldade = std::stoi(dificuldadeStr);
            Questao q(enun, alternativas, indiceCorreta, disciplina, dificuldade);
            m_questoes.push_back(q);
        }
    }

    return true;
}

bool BancoDeQuestoes::salvar() {
    if (m_arquivo.empty()) {
        std::cerr << "Arquivo original nao definido.\n";
        return false;
    }
    return salvarComo(m_arquivo);
}

bool BancoDeQuestoes::salvarComo(const std::string& arquivo) {
    std::ofstream arq(arquivo);
    if (!arq.is_open()) {
        std::cerr << "Erro ao salvar arquivo: " << arquivo << "\n";
        return false;
    }

    for (const auto& q : m_questoes) {
        const auto& alts = q.alternativas();
        arq << q.enunciado() << "|"
            << q.disciplina() << "|"
            << q.dificuldade() << "|"
            << (alts.size() > 0 ? alts[0] : "") << "|"
            << (alts.size() > 1 ? alts[1] : "") << "|"
            << (alts.size() > 2 ? alts[2] : "") << "|"
            << (alts.size() > 3 ? alts[3] : "") << "|"
            << q.indiceCorreta() << "\n";
    }

    return true;
}

// --- CRUD ---
void BancoDeQuestoes::adicionar(const Questao& q) {
    m_questoes.push_back(q);
}

bool BancoDeQuestoes::remover(int indice) {
    if (indice < 0 || indice >= static_cast<int>(m_questoes.size()))
        return false;
    m_questoes.erase(m_questoes.begin() + indice);
    return true;
}

bool BancoDeQuestoes::atualizar(int indice, const Questao& nova) {
    if (indice < 0 || indice >= static_cast<int>(m_questoes.size()))
        return false;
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
    if (indice < 0 || indice >= static_cast<int>(m_questoes.size()))
        return nullptr;
    return &m_questoes[indice];
}

// --- Buscas ---
std::vector<int> BancoDeQuestoes::buscarPorTexto(const std::string& txt) const {
    std::vector<int> achados;
    for (int i = 0; i < static_cast<int>(m_questoes.size()); ++i)
        if (m_questoes[i].enunciado().find(txt) != std::string::npos)
            achados.push_back(i);
    return achados;
}

std::vector<int> BancoDeQuestoes::buscarPorDisciplina(const std::string& disc) const {
    std::vector<int> achados;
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
    if (m_questoes.empty()) return escolhidas;

    if (qtd > static_cast<int>(m_questoes.size()))
        qtd = static_cast<int>(m_questoes.size());

    std::vector<int> usados;
    for (int i = 0; i < qtd; i++) {
        int idx = std::rand() % static_cast<int>(m_questoes.size());
        while (std::find(usados.begin(), usados.end(), idx) != usados.end())
            idx = std::rand() % static_cast<int>(m_questoes.size());

        usados.push_back(idx);
        escolhidas.push_back(m_questoes[idx]);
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


