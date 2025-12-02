#ifndef PROFESSOR_HPP
#define PROFESSOR_HPP

#include "Usuario.hpp"
#include "BancoDeQuestoes.hpp"


class Professor : public Usuario {
private:
    BancoDeQuestoes banco;
    void limparBuffer();

public:
    Professor(); 
    void exibirMenu() override;
};

#endif