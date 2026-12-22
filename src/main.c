
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

#define TAMANHO_ACERVO 20

struct Livro {
    int codigo;
    char titulo[50];
    char autor[30];
    char area[30];
    int ano;
    char editora[30];
};

// Prototipos
int lerInteiro(const char *mensagem, int *valor);
int lerTexto(const char *mensagem, char texto[], int tamanho);

void cadastrarLivro(struct Livro acervo[], int *qtdLivros);
void imprimirLivros(struct Livro acervo[], int qtdLivros);
void pesquisarLivro(struct Livro acervo[], int qtdLivros, int codigoBusca);
void ordenarLivros(struct Livro acervo[], int qtdLivros);

int main() {
    struct Livro acervo[TAMANHO_ACERVO];

    int opcao;
    int quantidadeAtual = 0;
    int codigoBusca;
    int resultado;

    do {
        printf("\n--- MENU DA BIBLIOTECA ---\n");
        printf("1 - Cadastrar Livro\n");
        printf("2 - Imprimir Livros\n");
        printf("3 - Pesquisar livro por codigo\n");
        printf("4 - Ordenar livros por ano\n");
        printf("5 - Sair\n");

        resultado = lerInteiro("Digite a opcao desejada: ", &opcao);

        if (resultado == 0) {
            printf("\nEntrada encerrada. Finalizando sistema...\n");
            break;
        }

        if (resultado == -1) {
            continue;
        }

        switch (opcao) {
            case 1:
                cadastrarLivro(acervo, &quantidadeAtual);
                break;

            case 2:
                imprimirLivros(acervo, quantidadeAtual);
                break;

            case 3:
                resultado = lerInteiro("Digite o codigo para pesquisa: ", &codigoBusca);

                if (resultado == 0) {
                    printf("\nEntrada encerrada. Finalizando sistema...\n");
                    return 0;
                }

                if (resultado == 1) {
                    pesquisarLivro(acervo, quantidadeAtual, codigoBusca);
                }
                break;

            case 4:
                ordenarLivros(acervo, quantidadeAtual);
                break;

            case 5:
                printf("Encerrando sistema...\n");
                break;

            default:
                printf("Opcao invalida! Escolha uma opcao de 1 a 5.\n");
        }

    } while (opcao != 5);

    return 0;
}

// Le e valida um numero inteiro
int lerInteiro(const char *mensagem, int *valor) {
    char entrada[100];
    char *fim;
    long numero;

    printf("%s", mensagem);

    if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
        return 0;
    }

    // Verifica se a linha inteira foi lida
    if (strchr(entrada, '\n') == NULL && !feof(stdin)) {
        int caractere;

        while ((caractere = getchar()) != '\n' && caractere != EOF) {
            // Descarta o restante da entrada
        }

        printf("Entrada muito longa! Tente novamente.\n");
        return -1;
    }

    errno = 0;
    numero = strtol(entrada, &fim, 10);

    // Ignora espacos e tabulacoes depois do numero
    while (*fim == ' ' || *fim == '\t') {
        fim++;
    }

    if (fim == entrada || (*fim != '\n' && *fim != '\0')) {
        printf("Entrada invalida! Digite um numero inteiro.\n");
        return -1;
    }

    if (errno == ERANGE || numero < INT_MIN || numero > INT_MAX) {
        printf("Numero fora do intervalo permitido.\n");
        return -1;
    }

    *valor = (int) numero;
    return 1;
}

// Le texto respeitando o tamanho do campo
int lerTexto(const char *mensagem, char texto[], int tamanho) {
    char entrada[256];
    size_t comprimento;

    while (1) {
        printf("%s", mensagem);

        if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
            return 0;
        }

        comprimento = strlen(entrada);

        // Verifica se a linha terminou
        if (comprimento > 0 && entrada[comprimento - 1] == '\n') {
            entrada[comprimento - 1] = '\0';
        } else if (!feof(stdin)) {
            int caractere;

            while ((caractere = getchar()) != '\n' && caractere != EOF) {
                // Descarta caracteres excedentes
            }

            printf("Texto muito longo! Limite de %d caracteres.\n", tamanho - 1);
            continue;
        }

        if (strlen(entrada) == 0) {
            printf("O campo nao pode ficar vazio.\n");
            continue;
        }

        if (strlen(entrada) >= (size_t)tamanho) {
            printf("Texto muito longo! Limite de %d caracteres.\n", tamanho - 1);
            continue;
        }

        strcpy(texto, entrada);
        return 1;
    }
}

// Cadastra um novo livro
void cadastrarLivro(struct Livro acervo[], int *qtdLivros) {
    int codigo;
    int ano;
    int resultado;

    if (*qtdLivros >= TAMANHO_ACERVO) {
        printf("Erro: Acervo lotado!\n");
        return;
    }

    printf("\n--- NOVO CADASTRO ---\n");

    // Codigo
    while (1) {
        resultado = lerInteiro("Codigo: ", &codigo);

        if (resultado == 0) {
            printf("Cadastro cancelado.\n");
            return;
        }

        if (resultado == -1) {
            continue;
        }

        int duplicado = 0;

        for (int i = 0; i < *qtdLivros; i++) {
            if (acervo[i].codigo == codigo) {
                duplicado = 1;
                break;
            }
        }

        if (duplicado) {
            printf("Codigo ja cadastrado! Digite outro.\n");
            continue;
        }

        break;
    }

    acervo[*qtdLivros].codigo = codigo;

    // Campos de texto
    if (!lerTexto("Titulo: ", acervo[*qtdLivros].titulo,
                  sizeof(acervo[*qtdLivros].titulo))) {
        printf("Cadastro cancelado.\n");
        return;
    }

    if (!lerTexto("Autor: ", acervo[*qtdLivros].autor,
                  sizeof(acervo[*qtdLivros].autor))) {
        printf("Cadastro cancelado.\n");
        return;
    }

    if (!lerTexto("Area: ", acervo[*qtdLivros].area,
                  sizeof(acervo[*qtdLivros].area))) {
        printf("Cadastro cancelado.\n");
        return;
    }

    // Ano
    while (1) {
        resultado = lerInteiro("Ano: ", &ano);

        if (resultado == 0) {
            printf("Cadastro cancelado.\n");
            return;
        }

        if (resultado == 1) {
            break;
        }
    }

    acervo[*qtdLivros].ano = ano;

    if (!lerTexto("Editora: ", acervo[*qtdLivros].editora,
                  sizeof(acervo[*qtdLivros].editora))) {
        printf("Cadastro cancelado.\n");
        return;
    }

    (*qtdLivros)++;

    printf("\nSucesso: Livro cadastrado.\n");
}

// Imprime todos os livros cadastrados
void imprimirLivros(struct Livro acervo[], int qtdLivros) {
    if (qtdLivros == 0) {
        printf("Aviso: Nenhum livro cadastrado.\n");
        return;
    }

    printf("\n--- RELATORIO DE LIVROS ---\n");

    for (int i = 0; i < qtdLivros; i++) {
        printf("\n[Livro %d]\n", i + 1);
        printf("Codigo: %d\n", acervo[i].codigo);
        printf("Titulo: %s\n", acervo[i].titulo);
        printf("Autor: %s\n", acervo[i].autor);
        printf("Area: %s\n", acervo[i].area);
        printf("Ano: %d\n", acervo[i].ano);
        printf("Editora: %s\n", acervo[i].editora);
        printf("-----------------------------\n");
    }
}

// Pesquisa um livro pelo codigo
void pesquisarLivro(struct Livro acervo[], int qtdLivros, int codigoBusca) {
    if (qtdLivros == 0) {
        printf("Aviso: Acervo vazio.\n");
        return;
    }

    int encontrado = 0;

    for (int i = 0; i < qtdLivros; i++) {
        if (acervo[i].codigo == codigoBusca) {
            printf("\n--- LIVRO LOCALIZADO ---\n");
            printf("Titulo: %s | Autor: %s | Ano: %d\n",
                   acervo[i].titulo,
                   acervo[i].autor,
                   acervo[i].ano);

            encontrado = 1;
            break;
        }
    }

    if (!encontrado) {
        printf("Erro: Codigo %d nao encontrado.\n", codigoBusca);
    }
}

// Ordena os livros por ano usando Bubble Sort
void ordenarLivros(struct Livro acervo[], int qtdLivros) {
    if (qtdLivros == 0) {
        printf("Aviso: Nada para ordenar.\n");
        return;
    }

    struct Livro temp;

    for (int i = 0; i < qtdLivros - 1; i++) {
        for (int j = 0; j < qtdLivros - i - 1; j++) {
            if (acervo[j].ano > acervo[j + 1].ano) {
                temp = acervo[j];
                acervo[j] = acervo[j + 1];
                acervo[j + 1] = temp;
            }
        }
    }

    printf("Sucesso: Livros reordenados por ano.\n");
    imprimirLivros(acervo, qtdLivros);
}
