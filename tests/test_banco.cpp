#include "BancoDeQuestoes.hpp"
#include "Questao.hpp"
#include <iostream>
#include <vector>

int main() {
    BancoDeQuestoes banco;

    if (banco.vazio()) {
        std::cout << "Banco iniciado vazio.\n";
    }

    std::vector<std::string> alternativas = {"A", "B", "C", "D"};
    Questao q1("Qual é a capital da França?", alternativas, 0, "Geografia", 1);
    Questao q2("Qual é a fórmula da água?", alternativas, 2, "Química", 2);

    banco.adicionar(q1);
    banco.adicionar(q2);
    std::cout << "Adicionadas 2 questões.\n";
    std::cout << "Total de questões no banco: " << banco.quantidade() << "\n";

    const Questao* obtida1 = banco.obter(0);
    const Questao* obtida2 = banco.obter(1);
    if (obtida1) std::cout << "Primeira questão: " << obtida1->enunciado() << "\n";
    if (obtida2) std::cout << "Segunda questão: " << obtida2->enunciado() << "\n";

    Questao q1_mod("Qual é a capital da Alemanha?", alternativas, 1, "Geografia", 3);
    if (banco.atualizar(0, q1_mod)) {
        std::cout << "Questão 1 atualizada.\n";
    }

    if (banco.remover(1)) {
        std::cout << "Questão 2 removida.\n";
    }
    std::cout << "Total de questões agora: " << banco.quantidade() << "\n";

    auto indicesGeo = banco.buscarPorDisciplina("Geografia");
    std::cout << "Questões de Geografia encontradas: " << indicesGeo.size() << "\n";

    auto indicesDif3 = banco.buscarPorDificuldade(3);
    std::cout << "Questões com dificuldade 3: " << indicesDif3.size() << "\n";

    auto aleatorias = banco.selecionarAleatorias(1);
    for (const auto& q : aleatorias) {
        std::cout << "Questão aleatória selecionada: " << q.enunciado() << "\n";
    }

    std::cout << "Teste concluído com sucesso.\n";
    return 0;
}

