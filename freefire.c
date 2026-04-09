#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITENS 10

// ================= STRUCT =================

struct Item {
    char nome[30];
    char tipo[20];
    int quantidade;
};

// ================= FUNÇÕES =================

// limpar buffer
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// listar itens
void listarItens(struct Item *inventario, int total) {
    printf("\n--- INVENTARIO (%d/%d itens) ---\n", total, MAX_ITENS);

    if (total == 0) {
        printf("Inventario vazio.\n");
        return;
    }

    for (int i = 0; i < total; i++) {
        printf("Item %d:\n", i + 1);
        printf("Nome: %s\n", inventario[i].nome);
        printf("Tipo: %s\n", inventario[i].tipo);
        printf("Quantidade: %d\n", inventario[i].quantidade);
        printf("-------------------\n");
    }
}

// busca sequencial
int buscarItem(struct Item *inventario, int total, char nome[]) {
    for (int i = 0; i < total; i++) {
        if (strcmp(inventario[i].nome, nome) == 0) {
            return i;
        }
    }
    return -1;
}

// cadastrar item
void cadastrarItem(struct Item *inventario, int *total) {
    if (*total >= MAX_ITENS) {
        printf("Inventario cheio!\n");
        return;
    }

    printf("\n--- Cadastro de Item ---\n");

    printf("Nome: ");
    fgets(inventario[*total].nome, 30, stdin);

    printf("Tipo: ");
    fgets(inventario[*total].tipo, 20, stdin);

    inventario[*total].nome[strcspn(inventario[*total].nome, "\n")] = '\0';
    inventario[*total].tipo[strcspn(inventario[*total].tipo, "\n")] = '\0';

    printf("Quantidade: ");
    scanf("%d", &inventario[*total].quantidade);
    limparBuffer();

    (*total)++;

    printf("Item cadastrado com sucesso!\n");
}

// remover item
void removerItem(struct Item *inventario, int *total) {
    char nome[30];

    printf("\nNome do item para remover: ");
    fgets(nome, 30, stdin);
    nome[strcspn(nome, "\n")] = '\0';

    int indice = buscarItem(inventario, *total, nome);

    if (indice == -1) {
        printf("Item nao encontrado!\n");
        return;
    }

    for (int i = indice; i < *total - 1; i++) {
        inventario[i] = inventario[i + 1];
    }

    (*total)--;

    printf("Item removido com sucesso!\n");
}

// buscar e exibir item
void exibirItem(struct Item *inventario, int total) {
    char nome[30];

    printf("\nNome do item para buscar: ");
    fgets(nome, 30, stdin);
    nome[strcspn(nome, "\n")] = '\0';

    int indice = buscarItem(inventario, total, nome);

    if (indice == -1) {
        printf("Item nao encontrado!\n");
        return;
    }

    printf("\n--- Item Encontrado ---\n");
    printf("Nome: %s\n", inventario[indice].nome);
    printf("Tipo: %s\n", inventario[indice].tipo);
    printf("Quantidade: %d\n", inventario[indice].quantidade);
}

// ================= MAIN =================

int main() {

    struct Item *inventario;
    int total = 0;
    int opcao;

    // alocação dinâmica
    inventario = (struct Item *)calloc(MAX_ITENS, sizeof(struct Item));

    if (inventario == NULL) {
        printf("Erro de memoria.\n");
        return 1;
    }

    do {
        printf("\n===== MENU =====\n");
        printf("1 - Cadastrar item\n");
        printf("2 - Remover item\n");
        printf("3 - Buscar item\n");
        printf("4 - Listar itens\n");
        printf("0 - Sair\n");
        printf("Opcao: ");

        scanf("%d", &opcao);
        limparBuffer();

        switch (opcao) {
            case 1:
                cadastrarItem(inventario, &total);
                listarItens(inventario, total);
                break;

            case 2:
                removerItem(inventario, &total);
                listarItens(inventario, total);
                break;

            case 3:
                exibirItem(inventario, total);
                listarItens(inventario, total);
                break;

            case 4:
                listarItens(inventario, total);
                break;

            case 0:
                printf("Saindo...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 0);

    free(inventario);

    return 0;
}