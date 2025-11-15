#include "biblioteca.h"

/* 
 * Função auxiliar para limpar o buffer de entrada quando necessário.
 * Útil após usar scanf para ler números, para descartar o '\n' que fica no buffer.
 */
void limparBufferEntrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* apenas descarta os caracteres */
    }
}

/*
 * Lê uma string com segurança usando fgets e remove o '\n' no final, se existir.
 */
void lerString(char *destino, int tamanho) {
    if (fgets(destino, tamanho, stdin) != NULL) {
        size_t len = strlen(destino);
        if (len > 0 && destino[len - 1] == '\n') {
            destino[len - 1] = '\0';
        }
    }
}

/*
 * Função hash.
 * Ideia: transformar o título em minúsculas e ir acumulando os caracteres,
 * multiplicando por 31 (número primo) para espalhar melhor.
 */
int calcularIndice(const char *titulo) {
    unsigned long hash = 0;
    int i = 0;

    while (titulo[i] != '\0') {
        /* converte para minúsculo para evitar diferença entre 'A' e 'a' */
        unsigned char c = (unsigned char) tolower((unsigned char) titulo[i]);
        hash = hash * 31 + c;
        i++;
    }

    return (int)(hash % TAM_TABELA);
}

/*
 * Inicializa a tabela hash, colocando todas as listas como NULL.
 */
void inicializarTabela(TabelaHash *tabela) {
    int i;
    for (i = 0; i < TAM_TABELA; i++) {
        tabela->listas[i] = NULL;
    }
}

/*
 * Lê os dados de um livro digitados pelo usuário e retorna um Livro preenchido.
 */
Livro criarLivroPeloUsuario(void) {
    Livro livro;

    printf("\n=== Cadastro de Livro ===\n");

    printf("Titulo: ");
    lerString(livro.titulo, TAM_TITULO);

    printf("Autor: ");
    lerString(livro.autor, TAM_AUTOR);

    printf("Ano de publicacao: ");
    scanf("%d", &livro.ano);
    limparBufferEntrada();

    printf("Area/Assunto: ");
    lerString(livro.area, TAM_AREA);

    return livro;
}

/*
 * Insere um livro na tabela usando encadeamento separado.
 * A insercao sera feita no inicio da lista da posicao correspondente.
 */
void inserirLivro(TabelaHash *tabela, Livro livro) {
    int indice = calcularIndice(livro.titulo);

    /* Cria novo nó */
    No *novo = (No *) malloc(sizeof(No));
    if (novo == NULL) {
        printf("Erro de memoria ao inserir livro.\n");
        return;
    }

    novo->dado = livro;
    /* Insere no inicio da lista daquela posicao (encadeamento separado) */
    novo->prox = tabela->listas[indice];
    tabela->listas[indice] = novo;

    printf("\nLivro \"%s\" inserido na posicao %d (tratando possiveis colisoes com lista ligada).\n",
           livro.titulo, indice);
}

/*
 * Busca um livro pelo titulo.
 * Retorna o ponteiro para o nó encontrado ou NULL se nao achar.
 */
No *buscarLivroPorTitulo(TabelaHash *tabela, const char *titulo) {
    int indice = calcularIndice(titulo);
    No *atual = tabela->listas[indice];

    while (atual != NULL) {
        if (strcmp(atual->dado.titulo, titulo) == 0) {
            return atual; /* encontrou */
        }
        atual = atual->prox;
    }

    return NULL; /* nao encontrado */
}

/*
 * Remove um livro pelo titulo.
 * Retorna 1 se removeu, 0 se nao encontrou.
 */
int removerLivro(TabelaHash *tabela, const char *titulo) {
    int indice = calcularIndice(titulo);
    No *atual = tabela->listas[indice];
    No *anterior = NULL;

    while (atual != NULL) {
        if (strcmp(atual->dado.titulo, titulo) == 0) {
            /* achou o livro, remove */
            if (anterior == NULL) {
                /* o nó a remover é o primeiro da lista */
                tabela->listas[indice] = atual->prox;
            } else {
                anterior->prox = atual->prox;
            }

            free(atual);
            printf("\nLivro \"%s\" removido da posicao %d.\n", titulo, indice);
            return 1;
        }

        anterior = atual;
        atual = atual->prox;
    }

    printf("\nLivro \"%s\" nao encontrado na tabela.\n", titulo);
    return 0;
}

/*
 * Lista todos os livros existentes na tabela.
 */
void listarLivros(const TabelaHash *tabela) {
    int i;
    int encontrouAlgum = 0;

    printf("\n=== Listagem de Livros ===\n");

    for (i = 0; i < TAM_TABELA; i++) {
        No *atual = tabela->listas[i];
        if (atual != NULL) {
            printf("\nPosicao %d:\n", i);
            while (atual != NULL) {
                Livro livro = atual->dado;
                printf("  Titulo: %s\n", livro.titulo);
                printf("  Autor: %s\n", livro.autor);
                printf("  Ano: %d\n", livro.ano);
                printf("  Area: %s\n", livro.area);
                printf("  ---------------------------\n");

                atual = atual->prox;
                encontrouAlgum = 1;
            }
        }
    }

    if (!encontrouAlgum) {
        printf("Nenhum livro cadastrado na tabela.\n");
    }
}

/*
 * Libera toda a memoria alocada para as listas ligadas da tabela.
 */
void liberarTabela(TabelaHash *tabela) {
    int i;
    for (i = 0; i < TAM_TABELA; i++) {
        No *atual = tabela->listas[i];
        while (atual != NULL) {
            No *prox = atual->prox;
            free(atual);
            atual = prox;
        }
        tabela->listas[i] = NULL;
    }
}

/*
 * Menu principal de interacao com o usuario.
 * Essa funcao sera chamada pelo main.
 */
void executarPrograma(void) {
    TabelaHash tabela;
    int opcao;
    char tituloBusca[TAM_TITULO];

    inicializarTabela(&tabela);

    do {
        printf("\n========== SISTEMA DE CATALOGO DA BIBLIOTECA ==========\n");
        printf("1 - Adicionar livro\n");
        printf("2 - Buscar livro por titulo\n");
        printf("3 - Remover livro por titulo\n");
        printf("4 - Listar todos os livros\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida. Tente novamente.\n");
            limparBufferEntrada();
            continue;
        }
        limparBufferEntrada(); /* limpa o '\n' depois do numero */

        switch (opcao) {
            case 1: {
                Livro livro = criarLivroPeloUsuario();
                inserirLivro(&tabela, livro);
                break;
            }

            case 2:
                printf("\nDigite o titulo do livro para busca: ");
                lerString(tituloBusca, TAM_TITULO);
                {
                    No *resultado = buscarLivroPorTitulo(&tabela, tituloBusca);
                    if (resultado != NULL) {
                        Livro l = resultado->dado;
                        printf("\nLivro encontrado:\n");
                        printf("Titulo: %s\n", l.titulo);
                        printf("Autor: %s\n", l.autor);
                        printf("Ano: %d\n", l.ano);
                        printf("Area: %s\n", l.area);
                    } else {
                        printf("\nLivro nao encontrado.\n");
                    }
                }
                break;

            case 3:
                printf("\nDigite o titulo do livro a ser removido: ");
                lerString(tituloBusca, TAM_TITULO);
                removerLivro(&tabela, tituloBusca);
                break;

            case 4:
                listarLivros(&tabela);
                break;

            case 0:
                printf("\nEncerrando o sistema...\n");
                break;

            default:
                printf("\nOpcao invalida. Tente novamente.\n");
                break;
        }

    } while (opcao != 0);

    /* Antes de sair, libera a memoria usada pela tabela */
    liberarTabela(&tabela);
}
