#include <iostream>
#include <limits>
#include "menu.hpp"
#include "BancoDeQuestoes.hpp"
#include "prova.hpp"

static void limparBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void menuPrincipal() {
    BancoDeQuestoes banco;

    // Tenta carregar o arquivo
    if (!banco.carregar("questoes.txt")) {
        std::cerr << "[Menu] Erro ao carregar 'questoes.txt'. "
                     "O menu continuará, mas sem questões disponíveis.\n";
    }

    int opcao = -1;

    while (opcao != 0) {
        std::cout << "\n=== MENU DO PROFESSOR ===\n";
        std::cout << "1. Listar questoes\n";
        std::cout << "2. Gerar prova por disciplina\n";
        std::cout << "0. Sair\n";
        std::cout << "Escolha: ";

        if (!(std::cin >> opcao)) {
            std::cout << "Entrada inválida. Digite um número.\n";
            limparBuffer();
            continue;
        }

        limparBuffer();

        // ---- OPÇÃO 1: Listar questões ----
        if (opcao == 1) {
            std::cout << "\n=== QUESTÕES CADASTRADAS ===\n";

            if (banco.vazio()) {
                std::cout << "Nenhuma questão encontrada.\n";
                continue;
            }

            for (int i = 0; i < banco.quantidade(); i++) {
                const Questao* q = banco.obter(i);

                if (!q) {
                    std::cerr << "[Menu] Erro ao acessar questão no índice "
                              << i << "\n";
                    continue;
                }

                std::cout << i << " - "
                          << q->enunciado()
                          << " (" << q->disciplina() << ")\n";
            }
        }

        // ---- OPÇÃO 2: Gerar prova ----
        else if (opcao == 2) {
            std::string disc;
            int qtd = 0;

            if (banco.vazio()) {
                std::cout << "[Menu] Não é possível gerar prova. "
                             "Banco de questões está vazio.\n";
                continue;
            }

            std::cout << "Disciplina (ou deixe vazio para todas): ";
            std::getline(std::cin, disc);

            std::cout << "Quantidade de questões: ";
            if (!(std::cin >> qtd)) {
                std::cout << "Quantidade inválida.\n";
                limparBuffer();
                continue;
            }
            limparBuffer();

            if (qtd <= 0) {
                std::cout << "Quantidade deve ser maior que zero.\n";
                continue;
            }

            Prova prova;
            prova.setTitulo("Prova Gerada Automaticamente");

            if (prova.gerarProvaAleatoria(banco, qtd, disc, -1)) {
                if (prova.exportarParaTXT("prova.txt")) {
                    std::cout << "Prova salva em 'prova.txt'.\n";
                } else {
                    std::cout << "[Menu] Erro ao salvar a prova.\n";
                }
            } else {
                std::cout << "[Menu] Não foi possível gerar a prova.\n";
            }
        }

        else if (opcao == 0) {
            std::cout << "Saindo...\n";
        }

        else {
            std::cout << "Opção inválida. Tente novamente.\n";
        }
    }
}

