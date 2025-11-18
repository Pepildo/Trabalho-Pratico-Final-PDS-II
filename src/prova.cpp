#include <iostream>
#include <fstream>      // Para salvar arquivos (ofstream)
#include <algorithm>    // Para embaralhar (std::shuffle)
#include <random>       // Para o motor de aleatoriedade
#include <chrono>       // Para a semente (seed) do shuffle

#include "prova.hpp"

// Construtor
Prova::Prova() {
    this->m_titulo = "Prova (Sem Titulo)"; // Título padrão
}

void Prova::setTitulo(const std::string& titulo) {
    this->m_titulo = titulo;
}

void Prova::limparProva() {
    this->m_listaDeQuestoes.clear();
}

void Prova::adicionarQuestao(const Questao& questao) {
    this->m_listaDeQuestoes.push_back(questao);
}

/**
 * @brief IMPLEMENTAÇÃO REAL (Depende do BancoDeQuestoes)
 * Esta função usa o banco de questões para filtrar,
 * embaralhar e selecionar questões aleatoriamente.
 */
bool Prova::gerarProvaAleatoria(BancoDeQuestoes& banco, int numQuestoes, 
                                const std::string& disciplinaFiltro, 
                                int dificuldadeFiltro) {
    
    // 1. Pedir ao BancoDeQuestoes as questões que batem com o filtro
    // depende da função do Fábio
    std::vector<Questao> questoesFiltradas = banco.filtrarQuestoes(disciplinaFiltro, dificuldadeFiltro);

    // 2. Verificar se temos questões suficientes
// 2. Verificar se temos questões suficientes
if (static_cast<int>(questoesFiltradas.size()) < numQuestoes) {
    std::cerr << "Erro: Nao ha questoes suficientes no banco (" 
              << questoesFiltradas.size() 
              << ") para gerar a prova com "
              << numQuestoes << " questoes." << std::endl;
    return false; // Falha
}

    // 3. Embaralhar as questões filtradas
    // Obter uma semente (seed) aleatória baseada no tempo
    unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
    // Embaralhar o vetor
    std::shuffle(questoesFiltradas.begin(), questoesFiltradas.end(), std::default_random_engine(seed));

    // 4. Limpar a prova atual (caso já exista uma)
    this->limparProva();

    // 5. Adicionar as 'numQuestoes' primeiras questões embaralhadas na prova
    for (int i = 0; i < numQuestoes; i++) {
        this->adicionarQuestao(questoesFiltradas[i]);
    }

    std::cout << "Prova gerada com sucesso com " << numQuestoes << " questoes." << std::endl;
    return true; // Sucesso
}


/**
 * @brief IMPLEMENTAÇÃO REAL (Depende apenas da Questao)
 * Esta função JÁ DEVE FUNCIONAR, pois depende 
 * apenas da classe Questao (que você já tem).
 */
bool Prova::exportarParaTXT(const std::string& nomeArquivo) {
    
    std::ofstream arquivo(nomeArquivo);
    if (!arquivo.is_open()) {
        std::cerr << "Erro ao abrir o arquivo " << nomeArquivo << " para escrita." << std::endl;
        return false;
    }

    // Cabeçalho da Prova
    arquivo << "========================================\n";
    arquivo << "        " << this->m_titulo << "\n";
    arquivo << "========================================\n\n";
    arquivo << "Instituicao: [Nome da Instituicao]\n";
    arquivo << "Professor(a): [Nome do Professor]\n";
    arquivo << "Aluno(a): ______________________________\n\n";
    arquivo << "----------------------------------------\n\n";


    // 4. Iterar sobre a listaDeQuestoes e escrever cada uma
    int i = 1;
    for (const Questao& q : this->m_listaDeQuestoes) {
        
        arquivo << "--- Questao " << i << " ---\n";
        
        // Reusando o método 'exibir' da classe Questao (do Bruno)
        // O parâmetro 'false' é para NÃO mostrar a resposta na prova.
        q.exibir(arquivo, false); 
        
        arquivo << "\n\n"; // Espaço entre as questões
        i++;
    }

    arquivo.close();
    std::cout << "Prova exportada com sucesso para " << nomeArquivo << std::endl;
    return true;
}

/**
 * @brief IMPLEMENTAÇÃO REAL (Depende apenas da Questao)
 * Função auxiliar para testes.
 */
void Prova::exibirProvaNoConsole() {
    std::cout << "\n--- Exibindo Prova no Console ---\n";
    std::cout << "Titulo: " << this->m_titulo << std::endl;
    std::cout << "Total de Questoes: " << this->m_listaDeQuestoes.size() << std::endl << std::endl;

    int i = 1;
    for (const Questao& q : this->m_listaDeQuestoes) {
        std::cout << "--- Questao " << i << " ---" << std::endl;
        
        // Reusando o método 'exibir' do Bruno, mas mandando para o 'std::cout'
        q.exibir(std::cout, false);
        
        std::cout << "\n";
        i++;
    }
}