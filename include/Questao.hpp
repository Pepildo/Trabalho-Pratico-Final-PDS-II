#ifndef QUESTAO_HPP
#define QUESTAO_HPP

#include <string>
#include <vector>
#include <iosfwd>

class Questao {
public:
    static constexpr int DIFICULDADE_MIN = 1;
    static constexpr int DIFICULDADE_MAX = 5;

    Questao() = default;

    Questao(std::string enunciado,
            std::vector<std::string> alternativas,
            int indiceCorreta,
            std::string disciplina,
            int dificuldade);

    // === Getters ===
    const std::string& enunciado()  const noexcept { return m_enunciado; }
    const std::string& disciplina() const noexcept { return m_disciplina; }
    const std::vector<std::string>& alternativas() const noexcept { return m_alternativas; }
    int indiceCorreta() const noexcept { return m_indiceCorreta; }
    int dificuldade()   const noexcept { return m_dificuldade; }

    // === Setters (com validação) ===
    void setEnunciado(const std::string& s);
    void setDisciplina(const std::string& s);
    void setAlternativas(const std::vector<std::string>& alts);
    void setIndiceCorreta(int idx);
    void setDificuldade(int d);

    // === Edição de alternativas ===
    void adicionarAlternativa(const std::string& texto);
    void editarAlternativa(size_t idx, const std::string& texto);
    void removerAlternativa(size_t idx);

    // === I/O ===
    void exibir(std::ostream& out, bool mostrarResposta = false) const;
    static Questao lerDoIstream(std::istream& in, std::ostream& out);

private:
    std::string m_enunciado;
    std::vector<std::string> m_alternativas;
    int m_indiceCorreta{-1};
    std::string m_disciplina;
    int m_dificuldade{DIFICULDADE_MIN};

    // validações internas
    static void exigirNaoVazio(const std::string& s, const char* campo);
    void exigirAlternativasValidas() const;
    void exigirIndiceCorretoValido(int idx) const;
};

std::ostream& operator<<(std::ostream& os, const Questao& q);

#endif 
