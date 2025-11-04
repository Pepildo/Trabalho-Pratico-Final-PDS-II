# Cartões CRC – Sistema de Controle de Questões de Provas

---

## Classe: Questao
- **Responsabilidades:**
  - Armazenar enunciado da questão.
  - Armazenar alternativas e resposta correta.
  - Guardar metadados como disciplina, tema e dificuldade.
  - Retornar informações detalhadas da questão.
  - Permitir atualização de enunciado e alternativas.
  - Validar se a resposta correta está entre as alternativas.
- **Colaborações:**
  - Fornecida ao `BancoDeQuestoes`.
  - Utilizada em `Prova`.

---

## Classe: BancoDeQuestoes
- **Responsabilidades:**
  - Cadastrar novas questões.
  - Editar questões existentes.
  - Excluir questões do banco.
  - Buscar questões por filtros.
  - Listar todas as questões.
  - Gerar provas com questões selecionadas ou aleatórias.
  - Persistir dados em arquivos.
  - Carregar dados do arquivo na inicialização.
- **Colaborações:**
  - Manipula objetos da classe `Questao`.
  - Fornece dados para `Prova`.
  - Utiliza `ArquivoManager` para salvar/carregar dados.

---

## Classe: Prova
- **Responsabilidades:**
  - Receber lista de questões selecionadas.
  - Organizar questões em formato de prova.
  - Exibir prova no terminal.
  - Exportar prova em formato de texto.
  - Permitir configuração de quantidade e filtros de questões.
- **Colaborações:**
  - Recebe questões do `BancoDeQuestoes`.
  - Usa objetos da classe `Questao`.

---

## Classe: Usuario
- **Responsabilidades:**
  - Armazenar informações de login e papel (professor/administrador).
  - Validar credenciais de acesso.
  - Permitir atualização de dados de perfil.
  - Controlar permissões de acesso às funcionalidades.
  - Gerar identificação única de usuário.
- **Colaborações:**
  - Gerenciado por `UsuarioManager`.
  - Relacionado às operações do `BancoDeQuestoes`.

---

## Classe: UsuarioManager
- **Responsabilidades:**
  - Cadastrar novos usuários.
  - Editar informações de usuários existentes.
  - Excluir usuários do sistema.
  - Listar usuários registrados.
  - Validar permissões antes de executar operações críticas.
- **Colaborações:**
  - Manipula objetos da classe `Usuario`.
  - Interage com `BancoDeQuestoes` para validar permissões.

---

## Classe: ArquivoManager
- **Responsabilidades:**
  - Salvar dados das questões em arquivos de texto/binário.
  - Salvar dados dos usuários em arquivos de texto/binário.
  - Ler dados dos arquivos e reconstruir os objetos.
  - Garantir integridade e consistência dos dados.
  - Tratar erros de leitura/escrita de arquivos.
- **Colaborações:**
  - Fornece persistência para `BancoDeQuestoes`.
  - Fornece persistência para `UsuarioManager`.