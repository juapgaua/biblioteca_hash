#ifndef BIBLIOTECA_H
#define BIBLIOTECA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>  /* para tolower */

/* Tamanho da tabela hash (um número primo ajuda a distribuir melhor) */
#define TAM_TABELA 101

/* Tamanhos máximos de strings */
#define TAM_TITULO 100
#define TAM_AUTOR  100
#define TAM_AREA   50

/* Estrutura que representa um livro */
typedef struct {
    char titulo[TAM_TITULO];
    char autor[TAM_AUTOR];
    int ano;
    char area[TAM_AREA];
} Livro;

/* Nó da lista encadeada (encadeamento separado) */
typedef struct No {
    Livro dado;
    struct No *prox;
} No;

/* Tabela hash: vetor de ponteiros para No (listas ligadas) */
typedef struct {
    No *listas[TAM_TABELA];
} TabelaHash;

/* Protótipos das funções */

/* Função auxiliar para limpar o buffer de entrada (stdin) */
void limparBufferEntrada(void);

/* Função auxiliar para ler uma string com segurança e retirar o '\n' */
void lerString(char *destino, int tamanho);

/* Função hash: calcula o índice a partir do título */
int calcularIndice(const char *titulo);

/* Inicializa a tabela hash (coloca todas as listas como NULL) */
void inicializarTabela(TabelaHash *tabela);

/* Cria um livro a partir de dados digitados pelo usuário */
Livro criarLivroPeloUsuario(void);

/* Insere um livro na tabela (tratando colisões com encadeamento separado) */
void inserirLivro(TabelaHash *tabela, Livro livro);

/* Busca um livro pelo título. Retorna ponteiro para o nó ou NULL se não encontrar */
No *buscarLivroPorTitulo(TabelaHash *tabela, const char *titulo);

/* Remove um livro pelo título. Retorna 1 se removeu, 0 se não encontrou */
int removerLivro(TabelaHash *tabela, const char *titulo);

/* Lista todos os livros da tabela */
void listarLivros(const TabelaHash *tabela);

/* Libera toda a memória alocada na tabela */
void liberarTabela(TabelaHash *tabela);

/* Menu principal que o main vai chamar */
void executarPrograma(void);

#endif /* BIBLIOTECA_H */
