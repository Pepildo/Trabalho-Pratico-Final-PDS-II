# Sistema de Controle de Questões e Provas (PDS2)

Este projeto implementa um sistema de gerenciamento de banco de questões e geração de provas automáticas, utilizando conceitos avançados de Orientação a Objetos e C++.

## 👥 Funcionalidades

O sistema possui dois módulos principais acessíveis via menu:

1.  **Módulo Aluno**:
    * Permite ao aluno visualizar e realizar a prova gerada pelo professor.
    * Lê automaticamente o arquivo `prova.txt`.
    * **Tratamento de Exceção**: Informa amigavelmente se a prova ainda não foi gerada.

2.  **Módulo Professor**:
    * Carrega o banco de dados de questões (`questoes.txt`).
    * Lista as questões cadastradas.
    * Gera provas aleatórias filtradas por disciplina.
    * **Programação Defensiva**: Valida imediatamente se a disciplina digitada existe no banco, impedindo erros lógicos silenciosos.

## 🛠️ Tecnologias e Boas Práticas Aplicadas

Para garantir a qualidade e robustez do código (Nota Máxima), foram implementados:

* **Orientação a Objetos**:
    * **Abstração**: Classe base `Usuario` define o contrato de interação.
    * **Herança**: Classes `Aluno` e `Professor` herdam funcionalidades de `Usuario`.
    * **Polimorfismo**: O `main.cpp` trata `Aluno` e `Professor` genericamente através de ponteiros da classe base.
    * **Encapsulamento**: Atributos protegidos e acesso via métodos públicos (Getters/Setters e lógica de validação).
* **Programação Defensiva**:
    * Uso de `try-catch` para capturar erros de arquivo e entradas inválidas.
    * Validação antecipada (Fail-fast) na geração de provas.

## 🚀 Como Compilar e Rodar (MinGW 32-bit)

Este projeto foi desenvolvido para ser compatível com compiladores **MinGW 32-bit**.
Use :
mingw32-make

### Pré-requisitos
* MinGW (gcc/g++) instalado e configurado no PATH.

### Passo a Passo

1.  Abra o terminal (CMD ou PowerShell) na pasta do projeto.
2.  Compile todos os arquivos `.cpp` juntos:

```bash
g++ main.cpp BancoDeQuestoes.cpp Prova.cpp Questao.cpp Aluno.cpp Professor.cpp -o SistemaEnsino.exe -std=c++11