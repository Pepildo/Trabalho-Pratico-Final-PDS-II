# User Stories – Sistema de Controle de Questões de Provas

## 1. Cadastro de Questões
**Descrição:**  
Como professor, eu quero cadastrar uma questão no sistema para usá-la em futuras provas.  

**Critérios de aceitação:**  
- Deve permitir inserir enunciado, alternativas e resposta correta.  
- Deve permitir informar a disciplina e o nível de dificuldade.  
- O sistema deve confirmar que a questão foi cadastrada com sucesso.  

---

## 2. Edição de Questões
**Descrição:**  
Como professor, eu quero editar uma questão já cadastrada para corrigir erros ou atualizar o conteúdo.  

**Critérios de aceitação:**  
- Deve ser possível localizar a questão pelo seu identificador.  
- Deve permitir alterar enunciado, alternativas, resposta e metadados.  
- O sistema deve registrar a alteração e manter apenas a versão atualizada.  

---

## 3. Exclusão de Questões
**Descrição:**  
Como professor, eu quero excluir uma questão que não é mais relevante para manter o banco organizado.  

**Critérios de aceitação:**  
- Deve ser possível localizar a questão pelo seu identificador.  
- O sistema deve confirmar antes da exclusão.  
- Após excluída, a questão não deve mais aparecer nas buscas nem relatórios.  

---

## 4. Busca de Questões
**Descrição:**  
Como professor, eu quero buscar questões por disciplina, tema ou nível de dificuldade para montar uma prova de forma rápida.  

**Critérios de aceitação:**  
- Deve permitir aplicar pelo menos três filtros (disciplina, tema, dificuldade).  
- Deve exibir todas as questões correspondentes aos filtros aplicados.  
- Deve indicar se nenhuma questão foi encontrada.  

---

## 5. Geração de Prova
**Descrição:**  
Como professor, eu quero gerar uma prova selecionando questões aleatórias para aplicar aos alunos.  

**Critérios de aceitação:**  
- Deve permitir escolher o número de questões da prova.  
- Deve selecionar questões aleatórias respeitando os filtros definidos.  
- Deve exibir a prova pronta em formato visual adequado.  

---

## 6. Visualização de Banco de Questões
**Descrição:**  
Como professor, eu quero visualizar todas as questões cadastradas para ter uma visão geral do conteúdo disponível.  

**Critérios de aceitação:**  
- Deve listar todas as questões cadastradas.  
- Deve exibir informações básicas (ID, disciplina, dificuldade).  
- Deve permitir paginação ou rolagem para grandes volumes de dados.  

---

## 7. Gestão de Usuários
**Descrição:**  
Como administrador, eu quero gerenciar usuários (professores) para controlar quem pode cadastrar e editar questões.  

**Critérios de aceitação:**  
- Deve permitir cadastrar novos usuários.  
- Deve permitir editar ou remover usuários existentes.  
- Apenas administradores podem acessar essa funcionalidade.  

---

## 8. Relatórios de Questões
**Descrição:**  
Como administrador, eu quero gerar relatórios estatísticos sobre o banco de questões para acompanhar o uso do sistema.  

**Critérios de aceitação:**  
- Deve mostrar a quantidade total de questões por disciplina.  
- Deve mostrar a distribuição de questões por nível de dificuldade.  
- Deve exportar o relatório em formato de texto ou tabela.  

---

## 9. Backup e Restauração de Dados
**Descrição:**  
Como administrador, eu quero poder criar backup e restaurar o banco de questões para evitar perda de dados.

**Critérios de aceitação:**  
- Deve permitir criar backup completo do banco de questões.  
- Deve permitir restaurar os dados a partir de um backup existente.  
- O sistema deve avisar caso ocorra algum erro durante backup ou restauração.  

---

## 10. Estatísticas de Uso
**Descrição:**  
Como professor, eu quero visualizar estatísticas de uso do sistema para monitorar o aproveitamento das questões.

**Critérios de aceitação:**  
- Deve mostrar a quantidade total de questões cadastradas por disciplina.  
- Deve mostrar a distribuição de questões por nível de dificuldade.  
- Deve gerar relatório simples em formato de texto exibível no terminal.