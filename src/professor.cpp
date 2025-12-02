#include "Professor.hpp"
#include "Prova.hpp"
#include <iostream>
#include <limits>
#include <stdexcept> 

Professor::Professor() {
   
    if (!banco.carregar("questoes.txt")) {
        std::cerr << "[Aviso] Iniciando com banco de questoes vazio.\n";
    }
}

void Professor::limparBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void Professor::exibirMenu() {
    int opcao = -1;

    while (opcao != 0) {
        std::cout << "\n=== MENU DO PROFESSOR ===\n";
        std::cout << "1. Listar questoes\n";
        std::cout << "2. Gerar prova por disciplina\n";
        std::cout << "0. Voltar/Sair\n";
        std::cout << "Escolha: ";

        if (!(std::cin >> opcao)) {
            std::cout << "Entrada invalida.\n";
            limparBuffer();
            continue;
        }
        limparBuffer();

        if (opcao == 1) {
         
            if (banco.vazio()) {
                std::cout << "Banco vazio.\n";
            } else {
                for (int i = 0; i < banco.quantidade(); i++) {
                    const Questao* q = banco.obter(i);
                    std::cout << i << " - " << q->enunciado() << " (" << q->disciplina() << ")\n";
                }
            }
        } 
        else if (opcao == 2) {
            if (banco.vazio()) {
                std::cout << "O banco esta vazio. Adicione questoes no arquivo 'questoes.txt' primeiro.\n";
                continue;
            }

            std::string disc;
            int qtd = 0;

            std::cout << "Disciplina (exatamente como no cadastro): ";
            std::getline(std::cin, disc);

       
            try {
                if (!disc.empty() && !banco.existeDisciplina(disc)) {
          
                    throw std::invalid_argument("ERRO IMEDIATO: A disciplina '" + disc + "' nao existe no banco de questoes. Verifique a grafia.");
                }

                std::cout << "Quantidade de questoes: ";
                if (!(std::cin >> qtd)) throw std::invalid_argument("Quantidade invalida (nao numerica).");
                limparBuffer();

                Prova prova;
                prova.setTitulo("Prova de " + (disc.empty() ? "Geral" : disc));

                if (prova.gerarProvaAleatoria(banco, qtd, disc, -1)) {
                    prova.exportarParaTXT("prova.txt");
                    std::cout << "SUCESSO! Prova gerada em 'prova.txt'. O aluno ja pode acessar.\n";
                } else {
                    std::cout << "Nao foi possivel completar a prova com os critérios dados.\n";
                }

            } 
            catch (const std::exception& e) {
            
                std::cerr << ">>> " << e.what() << " <<<\n";
              
            }
        }
    }
}