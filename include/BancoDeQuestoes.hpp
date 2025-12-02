#ifndef BANCODEQUESTOES_HPP
#define BANCODEQUESTOES_HPP

#include <vector>
#include <string>
#include "Questao.hpp"

class BancoDeQuestoes {
private:
    std::vector<Questao> m_questoes;
    std::string m_arquivo;

public:
    BancoDeQuestoes();
    BancoDeQuestoes(const std::string& arquivo);

    bool carregar(const std::string& arquivo);
    bool salvar();
    bool salvarComo(const std::string& arquivo);

    void adicionar(const Questao& q);
    bool remover(int indice);
    bool atualizar(int indice, const Questao& nova);

    int quantidade() const;
    bool vazio() const;
    const Questao* obter(int indice) const;

    // [PROGRAMAÇÃO DEFENSIVA] Novo método para validar entrada do usuário antes de filtrar
    bool existeDisciplina(const std::string& disciplina) const; 

    std::vector<int> buscarPorTexto(const std::string& txt) const;
    std::vector<int> buscarPorDisciplina(const std::string& disc) const;
    std::vector<int> buscarPorDificuldade(int dif) const;

    std::vector<Questao> filtrarQuestoes(const std::string& disciplina, int dificuldade) const;
    std::vector<Questao> selecionarAleatorias(int qtd) const;
};

#endif