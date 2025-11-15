## Sistema de Catalogação de Livros — Tabela Hash com Encadeamento Separado

Este projeto implementa um sistema de catalogação de livros utilizando tabela de espalhamento (hash table) com encadeamento separado para tratamento de colisões.  
Desenvolvido em linguagem C, seguindo boas práticas de programação, modularização e uso de Tipos Abstratos de Dados (TAD).

## O sistema permite:

- Inserir livros
- Buscar livros pelo título
- Remover livros
- Listar todos os livros cadastrados
- Testar colisões naturalmente através de títulos iguais

## Tecnologias Utilizadas

- C (Linguagem C)
- TAD – Tipos Abstratos de Dados
- Listas Ligadas
- Tabela Hash (Hash Table)
- Função Hash com espalhamento
- Encadeamento Separado (Separate Chaining)

## Estrutura do Projeto
```bash
projeto
 ┣ 📜 biblioteca.h     → Arquivo de cabeçalho (protótipos e TAD)
 ┣ 📜 biblioteca.c     → Implementação das funções
 ┣ 📜 main.c           → Contém apenas a chamada executarPrograma()
 ┗ 📜 README.md
```

## Como funciona a Tabela Hash neste projeto?

Cada posição da tabela é o início de uma lista ligada.
Quando dois ou mais livros possuem o mesmo título (ou títulos que gerem o mesmo hash), eles são armazenados na mesma lista, evitando substituições.
Isso é chamado de Encadeamento Separado (Separate Chaining)
Benefícios:
- Trata colisões de forma eficiente
- Simples de implementar
- Fácil de percorrer e remover nós

## Compilação e Execução
```bash
gcc main.c biblioteca.c -o biblioteca
```

Executar
```bash
./biblioteca
```

## Funcionalidades do Sistema

<img width="673" height="163" alt="image" src="https://github.com/user-attachments/assets/3f8b725b-c973-4c90-8449-850703820ee4" />

## Autora

Projeto desenvolvido por Juliana Apgaua Sant'Ana Vidigal, como parte dos estudos da disciplina Algoritmos, Estruturas de Dados e Tipos Abstratos de Dados.
Este projeto é livre para uso acadêmico e estudos. Sinta-se à vontade para modificar, melhorar e reutilizar.
