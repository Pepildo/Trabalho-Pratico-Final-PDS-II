#include <iostream>
#include <memory> 
#include "Usuario.hpp"
#include "Aluno.hpp"
#include "Professor.hpp"


int menuInicial() {
    int opcao;
    std::cout << "\n==================================\n";
    std::cout << "       SISTEMA DE ENSINO          \n";
    std::cout << "==================================\n";
    std::cout << "1 - Aluno (Realizar Prova)\n";
    std::cout << "2 - Professor (Gerenciar Provas)\n";
    std::cout << "0 - Sair\n";
    std::cout << "Opcao: ";
    std::cin >> opcao;
    return opcao;
}

int main() {
    int opcao = -1;

    while (true) {
        opcao = menuInicial();

        if (opcao == 0) break;

      
        Usuario* usuario = nullptr;

        if (opcao == 1) {
            usuario = new Aluno();
        } 
        else if (opcao == 2) {
            usuario = new Professor();
        } 
        else {
            std::cout << "Opcao invalida!\n";
            continue;
        }

        if (usuario) {
            usuario->exibirMenu();
            
            delete usuario; 
            usuario = nullptr;
        }
    }

    std::cout << "Encerrando sistema...\n";
    return 0;
}