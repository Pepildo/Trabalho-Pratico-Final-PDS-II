#include "Questao.hpp"
#include <stdexcept>
#include <iostream>

using std::invalid_argument;
using std::out_of_range;
using std::runtime_error;

void Questao::exigirNaoVazio(const std::string& s, const char* campo) {
    if (s.find_first_not_of(" \t\r\n") == std::string::npos)
        throw invalid_argument(std::string("Campo '") + campo + "' não pode ser vazio.");
}

void Questao::exigirAlternativasValidas() const {
    if (m_alternativas.size() < 2)
        throw invalid_argument("É necessário ao menos 2 alternativas.");
    for (const auto& a : m_alternativas)
        exigirNaoVazio(a, "alternativa");
    if (m_indiceCorreta < 0 || m_indiceCorreta >= static_cast<int>(m_alternativas.size()))
        throw invalid_argument("Índice da alternativa correta fora do intervalo.");
}

void Questao::exigirIndiceCorretoValido(int idx) const {
    if (idx < 0 || idx >= static_cast<int>(m_alternativas.size()))
        throw out_of_range("Índice da resposta correta inválido.");
}

Questao::Questao(std::string enunciado,
                 std::vector<std::string> alternativas,
                 int indiceCorreta,
                 std::string disciplina,
                 int dificuldade)
: m_enunciado(std::move(enunciado)),
  m_alternativas(std::move(alternativas)),
  m_indiceCorreta(indiceCorreta),
  m_disciplina(std::move(disciplina)),
  m_dificuldade(dificuldade)
{
    setEnunciado(m_enunciado);
    setDisciplina(m_disciplina);
    setAlternativas(m_alternativas);
    setIndiceCorreta(m_indiceCorreta);
    setDificuldade(m_dificuldade);
}

void Questao::setEnunciado(const std::string& s) {
    exigirNaoVazio(s, "enunciado");
    m_enunciado = s;
}

void Questao::setDisciplina(const std::string& s) {
    exigirNaoVazio(s, "disciplina");
    m_disciplina = s;
}

void Questao::setAlternativas(const std::vector<std::string>& alts) {
    if (alts.size() < 2)
        throw invalid_argument("Forneça pelo menos 2 alternativas.");
    for (const auto& a : alts)
        exigirNaoVazio(a, "alternativa");
    m_alternativas = alts;
    if (m_indiceCorreta != -1)
        exigirIndiceCorretoValido(m_indiceCorreta);
}

void Questao::setIndiceCorreta(int idx) {
    if (m_alternativas.empty())
        throw invalid_argument("Defina as alternativas antes de definir a correta.");
    exigirIndiceCorretoValido(idx);
    m_indiceCorreta = idx;
}

void Questao::setDificuldade(int d) {
    if (d < DIFICULDADE_MIN || d > DIFICULDADE_MAX)
        throw invalid_argument("Dificuldade fora do intervalo permitido.");
    m_dificuldade = d;
}

void Questao::adicionarAlternativa(const std::string& texto) {
    exigirNaoVazio(texto, "alternativa");
    m_alternativas.push_back(texto);
    exigirAlternativasValidas();
}

void Questao::editarAlternativa(size_t idx, const std::string& texto) {
    if (idx >= m_alternativas.size())
        throw out_of_range("Índice de alternativa inválido.");
    exigirNaoVazio(texto, "alternativa");
    m_alternativas[idx] = texto;
    exigirAlternativasValidas();
}

void Questao::removerAlternativa(size_t idx) {
    if (idx >= m_alternativas.size())
        throw out_of_range("Índice de alternativa inválido.");
    if (static_cast<int>(idx) == m_indiceCorreta)
        throw runtime_error("Remoção negada: a alternativa correta seria removida.");
    if (static_cast<int>(idx) < m_indiceCorreta)
        --m_indiceCorreta;
    m_alternativas.erase(m_alternativas.begin() + static_cast<long>(idx));
    exigirAlternativasValidas();
}

void Questao::exibir(std::ostream& out, bool mostrarResposta) const {
    out << "[Disciplina] " << m_disciplina
        << "  |  [Dificuldade] " << m_dificuldade << "\n";
    out << "Enunciado:\n" << m_enunciado << "\n";
    out << "Alternativas:\n";

    // Letras para alternativas (A, B, C, D...)
    const char letras[] = { 'A', 'B', 'C', 'D', 'E', 'F' };

    for (size_t i = 0; i < m_alternativas.size(); ++i) {
        char letra = letras[i];

        out << "  (" << letra << ") " << m_alternativas[i];

        if (mostrarResposta && static_cast<int>(i) == m_indiceCorreta)
            out << "  <- correta";

        out << "\n";
    }
}

Questao Questao::lerDoIstream(std::istream& in, std::ostream& out) {
    Questao q;
    std::string linha;

    out << "== Cadastro de Questão ==\n";
    out << "Disciplina: ";
    std::getline(in, linha);
    q.setDisciplina(linha);

    out << "Dificuldade (" << DIFICULDADE_MIN << "-" << DIFICULDADE_MAX << "): ";
    std::getline(in, linha);
    q.setDificuldade(std::stoi(linha));

    out << "Enunciado (finalize com '---'):\n";
    std::string enun, tmp;
    while (std::getline(in, tmp)) {
        if (tmp == "---") break;
        if (!enun.empty()) enun += "\n";
        enun += tmp;
    }
    q.setEnunciado(enun);

    out << "Digite alternativas (mínimo 2). Linha vazia para encerrar:\n";
    std::vector<std::string> alts;
    while (true) {
        out << "Alternativa #" << alts.size() << ": ";
        std::getline(in, linha);
        if (linha.empty()) {
            if (alts.size() >= 2) break;
            out << "Necessárias ao menos 2 alternativas.\n";
            continue;
        }
        alts.push_back(linha);
    }
    q.setAlternativas(alts);

    out << "Índice da correta [0.." << (alts.size()-1) << "]: ";
    std::getline(in, linha);
    q.setIndiceCorreta(std::stoi(linha));

    return q;
}

std::ostream& operator<<(std::ostream& os, const Questao& q) {
    q.exibir(os, false);
    return os;
}
