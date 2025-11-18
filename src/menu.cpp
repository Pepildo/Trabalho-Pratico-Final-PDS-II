#include <iostream>
#include "menu.hpp"
#include "BancoDeQuestoes.hpp"
#include "prova.hpp"

void menuPrincipal() {
    BancoDeQuestoes banco;
    banco.carregar("questoes.txt");

    int opcao = -1;

    while (opcao != 0) {
        std::cout << "\n=== MENU DO PROFESSOR ===\n";
        std::cout << "1. Listar questoes\n";
        std::cout << "2. Gerar prova por disciplina\n";
        std::cout << "0. Sair\n";
        std::cout << "Escolha: ";
        std::cin >> opcao;

        if (opcao == 1) {

            std::cout << "\n=== QUESTÕES CADASTRADAS ===\n";

            for (int i = 0; i < banco.quantidade(); i++) {
                auto q = banco.obter(i);

                std::cout << i << " - "
                          << q->enunciado()
                          << " (" << q->disciplina() << ")\n";
            }
        }

        else if (opcao == 2) {

            std::string disc;
            int qtd;

            std::cout << "Disciplina: ";
            std::cin >> disc;
            std::cout << "Quantidade: ";
            std::cin >> qtd;

            Prova prova;
            prova.setTitulo("Prova Gerada Automaticamente");

            if (prova.gerarProvaAleatoria(banco, qtd, disc, -1)) {
                prova.exportarParaTXT("prova.txt");
                std::cout << "Prova salva em prova.txt\n";
            }
        }
    }
}
