#ifndef ALUNO_HPP
#define ALUNO_HPP

#include "Usuario.hpp"


class Aluno : public Usuario {
public:
    void exibirMenu() override;
};

#endif