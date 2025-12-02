#include "Aluno.hpp"
#include <iostream>
#include <fstream>
#include <string>

void Aluno::exibirMenu() {
    std::cout << "\n=== AREA DO ALUNO ===\n";
    std::cout << "Tentando acessar sua prova...\n";

  
    std::ifstream arquivo("prova.txt");
    try {
        if (!arquivo.is_open()) {
            throw std::runtime_error("Voce ainda nao possui uma prova gerada ou o arquivo 'prova.txt' nao foi encontrado.");
        }

        std::cout << "\n---------------- INICIO DA PROVA ----------------\n";
        std::string linha;
        while (std::getline(arquivo, linha)) {
            std::cout << linha << std::endl;
        }
        std::cout << "------------------ FIM DA PROVA -----------------\n";
        
        arquivo.close();
    }
    catch (const std::exception& e) {
      
        std::cerr << "ERRO: " << e.what() << std::endl;
    }
    
    std::cout << "\nPressione ENTER para voltar ao inicio...";
    std::cin.ignore();
    std::cin.get();
}