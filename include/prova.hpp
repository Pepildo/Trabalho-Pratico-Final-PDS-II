#ifndef PROVA_HPP
#define PROVA_HPP

#include <string>
#include <vector>

#include "Questao.hpp"

#include "BancoDeQuestoes.hpp" 


class Prova {
private:
    std::vector<Questao> m_listaDeQuestoes; 
    std::string m_titulo;                   

public:
    
    Prova();

    
    void setTitulo(const std::string& titulo);


    bool gerarProvaAleatoria(BancoDeQuestoes& banco, int numQuestoes, 
                             const std::string& disciplinaFiltro = "", 
                             int dificuldadeFiltro = -1);

    
    void adicionarQuestao(const Questao& questao);

    
    bool exportarParaTXT(const std::string& nomeArquivo);

    
    void limparProva();

    
    void exibirProvaNoConsole();
};

#endif // PROVA_HPP
