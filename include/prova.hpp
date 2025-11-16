#ifndef PROVA_HPP
#define PROVA_HPP

#include <string>
#include <vector>

//Dependências
#include "Questao.hpp"

//Dependência Faltante
#include "BancoDeQuestoes.hpp" 

/**
 * @class Prova
 * @brief Representa uma prova gerada a partir de um banco de questões.
 * * Responsável por gerar a prova (aleatória ou selecionada),
 * aplicar filtros e exportar para .txt.
 */
class Prova {
private:
    std::vector<Questao> m_listaDeQuestoes; // A prova é uma lista de Questões
    std::string m_titulo;                   // Ex: "Prova de PDS2 - 2025/2"

public:
    /**
     * @brief Construtor padrão.
     */
    Prova();

    /**
     * @brief Define um título para a prova (ex: "Prova de PDS2").
     */
    void setTitulo(const std::string& titulo);

    /**
     * @brief Gera uma prova com questões aleatórias do banco.
     * * @param banco O BancoDeQuestoes de onde as questões serão puxadas.
     * @param numQuestoes O número total de questões que a prova deve ter.
     * @param disciplinaFiltro (Opcional) A disciplina para filtrar. Deixe em branco ("") para ignorar.
     * @param dificuldadeFiltro (Opcional) A dificuldade para filtrar. Use -1 para ignorar.
     * @return true se a prova foi gerada com sucesso, false se não houver questões suficientes.
     */
    bool gerarProvaAleatoria(BancoDeQuestoes& banco, int numQuestoes, 
                             const std::string& disciplinaFiltro = "", 
                             int dificuldadeFiltro = -1);

    /**
     * @brief Adiciona uma questão específica (selecionada) à prova.
     * Útil para testes ou para geração manual.
     */
    void adicionarQuestao(const Questao& questao);

    /**
     * @brief Exporta a prova formatada para um arquivo .txt.
     * * @param nomeArquivo O nome do arquivo a ser criado (ex: "minha_prova.txt").
     * @return true se o arquivo foi salvo com sucesso, false caso contrário.
     */
    bool exportarParaTXT(const std::string& nomeArquivo);

    /**
     * @brief Limpa a lista de questões, esvaziando a prova.
     */
    void limparProva();

    /**
     * @brief Apenas para testes: exibe a prova formatada no console.
     */
    void exibirProvaNoConsole();
};

#endif // PROVA_HPP
