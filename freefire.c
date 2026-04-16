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

int estaOrdenado(struct Item *inventario, int total) {
    for (int i = 0; i < total - 1; i++) {
        if (strcmp(inventario[i].nome, inventario[i + 1].nome) > 0) {
            return 0; // não está ordenado
        }
    }
    return 1; // está ordenado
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
        // Exibir quantidade de itens comparados
        printf("Comparando '%s' com '%s'... (%d comparacoes)\n", nome, inventario[i].nome, i + 1);
        if (strcmp(inventario[i].nome, nome) == 0) {
            return i;
        }
    }
    return -1;
}

// busca binária (inventário ordenado por nome)
int buscarItemBinario(struct Item *inventario, int total, char nome[]) {
    int inicio = 0;
    int fim = total - 1;

    while (inicio <= fim) {
        // Exibir quantidade de itens comparados
        int comparacoes = (fim - inicio + 1) / 2;
        int meio = inicio + (fim - inicio) / 2;
        int comparacao = strcmp(inventario[meio].nome, nome);

        if (comparacao == 0) {
            return meio;
        } else if (comparacao < 0) {
            inicio = meio + 1;
        } else {
            fim = meio - 1;
        }
        printf("Comparando '%s' com '%s'... (%d comparacoes)\n", nome, inventario[meio].nome, comparacoes);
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

    int indice;

    // verifica se está ordenado
    if (estaOrdenado(inventario, total)) {
        printf("\nInventario ordenado -> usando BUSCA BINARIA\n");
        indice = buscarItemBinario(inventario, total, nome);
    } else {
        printf("\nInventario NAO ordenado -> usando BUSCA SEQUENCIAL\n");
        indice = buscarItem(inventario, total, nome);
    }

    if (indice == -1) {
        printf("Item nao encontrado!\n");
        return;
    }

    printf("\n--- Item Encontrado ---\n");
    printf("Nome: %s\n", inventario[indice].nome);
    printf("Tipo: %s\n", inventario[indice].tipo);
    printf("Quantidade: %d\n", inventario[indice].quantidade);

    // Exibir quantidade de itens comparados
    printf("Total de comparacoes: %d\n", indice + 1);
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
