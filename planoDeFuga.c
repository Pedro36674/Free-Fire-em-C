#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPONENTES 20

// ================= STRUCT =================

struct Componente {
    char nome[30];
    char tipo[20];
    int prioridade;
};

// ================= PROTÓTIPOS =================

void limparBuffer(void);
void mostrarComponentes(const struct Componente componentes[], int total);
void cadastrarComponente(struct Componente componentes[], int *total);
void removerComponente(struct Componente componentes[], int *total);
int buscarSequencialPorNome(const struct Componente componentes[], int total, const char nome[]);
int buscaBinariaPorNome(const struct Componente componentes[], int total, const char nome[], int *comparacoes);
void bubbleSortNome(struct Componente componentes[], int total, int *comparacoes);
void insertionSortTipo(struct Componente componentes[], int total, int *comparacoes);
void selectionSortPrioridade(struct Componente componentes[], int total, int *comparacoes);
double medirTempo(void (*algoritmo)(struct Componente[], int, int *), struct Componente componentes[], int total, int *comparacoes);

// ================= FUNÇÕES =================

void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void mostrarComponentes(const struct Componente componentes[], int total) {
    printf("\n--- COMPONENTES (%d/%d) ---\n", total, MAX_COMPONENTES);

    if (total == 0) {
        printf("Inventario vazio.\n");
        return;
    }

    for (int i = 0; i < total; i++) {
        printf("Componente %d:\n", i + 1);
        printf("  Nome: %s\n", componentes[i].nome);
        printf("  Tipo: %s\n", componentes[i].tipo);
        printf("  Prioridade: %d\n", componentes[i].prioridade);
        printf("---------------------------\n");
    }
}

void cadastrarComponente(struct Componente componentes[], int *total) {
    if (*total >= MAX_COMPONENTES) {
        printf("Inventario cheio. Nao eh possivel cadastrar mais componentes.\n");
        return;
    }

    struct Componente novo;
    printf("\nDigite o nome do componente: ");
    fgets(novo.nome, sizeof(novo.nome), stdin);
    novo.nome[strcspn(novo.nome, "\n")] = '\0';

    printf("Digite o tipo do componente: ");
    fgets(novo.tipo, sizeof(novo.tipo), stdin);
    novo.tipo[strcspn(novo.tipo, "\n")] = '\0';

    printf("Digite a prioridade do componente: ");
    if (scanf("%d", &novo.prioridade) != 1) {
        printf("Entrada invalida. Cadastro cancelado.\n");
        limparBuffer();
        return;
    }
    limparBuffer();

    componentes[*total] = novo;
    (*total)++;
    printf("Componente cadastrado com sucesso.\n");
}

void removerComponente(struct Componente componentes[], int *total) {
    if (*total == 0) {
        printf("Inventario vazio. Nenhum componente para remover.\n");
        return;
    }

    char nome[30];
    printf("\nDigite o nome do componente a remover: ");
    fgets(nome, sizeof(nome), stdin);
    nome[strcspn(nome, "\n")] = '\0';

    int indice = buscarSequencialPorNome(componentes, *total, nome);
    if (indice == -1) {
        printf("Componente '%s' nao encontrado.\n", nome);
        return;
    }

    for (int i = indice; i < *total - 1; i++) {
        componentes[i] = componentes[i + 1];
    }
    (*total)--;
    printf("Componente removido com sucesso.\n");
}

int buscarSequencialPorNome(const struct Componente componentes[], int total, const char nome[]) {
    for (int i = 0; i < total; i++) {
        printf("Comparando '%s' com '%s'... (%d comparacoes)\n", nome, componentes[i].nome, i + 1);
        if (strcmp(componentes[i].nome, nome) == 0) {
            return i;
        }
    }
    return -1;
}

int buscaBinariaPorNome(const struct Componente componentes[], int total, const char nome[], int *comparacoes) {
    int inicio = 0;
    int fim = total - 1;
    *comparacoes = 0;

    while (inicio <= fim) {
        int meio = inicio + (fim - inicio) / 2;
        (*comparacoes)++;
        printf("Comparando '%s' com '%s'... (%d comparacoes)\n", nome, componentes[meio].nome, *comparacoes);
        int comparacao = strcmp(componentes[meio].nome, nome);
        if (comparacao == 0) {
            return meio;
        }
        if (comparacao < 0) {
            inicio = meio + 1;
        } else {
            fim = meio - 1;
        }
    }
    return -1;
}

void bubbleSortNome(struct Componente componentes[], int total, int *comparacoes) {
    *comparacoes = 0;
    for (int i = 0; i < total - 1; i++) {
        int trocou = 0;
        for (int j = 0; j < total - i - 1; j++) {
            (*comparacoes)++;
            if (strcmp(componentes[j].nome, componentes[j + 1].nome) > 0) {
                struct Componente temp = componentes[j];
                componentes[j] = componentes[j + 1];
                componentes[j + 1] = temp;
                trocou = 1;
            }
        }
        if (!trocou) {
            break;
        }
    }
}

void insertionSortTipo(struct Componente componentes[], int total, int *comparacoes) {
    *comparacoes = 0;
    for (int i = 1; i < total; i++) {
        struct Componente chave = componentes[i];
        int j = i - 1;
        while (j >= 0) {
            (*comparacoes)++;
            if (strcmp(componentes[j].tipo, chave.tipo) > 0) {
                componentes[j + 1] = componentes[j];
                j--;
            } else {
                break;
            }
        }
        componentes[j + 1] = chave;
    }
}

void selectionSortPrioridade(struct Componente componentes[], int total, int *comparacoes) {
    *comparacoes = 0;
    for (int i = 0; i < total - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < total; j++) {
            (*comparacoes)++;
            if (componentes[j].prioridade < componentes[min_idx].prioridade) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            struct Componente temp = componentes[i];
            componentes[i] = componentes[min_idx];
            componentes[min_idx] = temp;
        }
    }
}

double medirTempo(void (*algoritmo)(struct Componente[], int, int *), struct Componente componentes[], int total, int *comparacoes) {
    clock_t inicio = clock();
    algoritmo(componentes, total, comparacoes);
    clock_t fim = clock();
    return ((double)(fim - inicio)) / CLOCKS_PER_SEC;
}

// ================= MAIN =================

int main(void) {
    struct Componente *componentes = calloc(MAX_COMPONENTES, sizeof(struct Componente));
    if (componentes == NULL) {
        printf("Erro de memoria.\n");
        return 1;
    }

    int total = 0;
    int opcao;
    int comparacoes;
    double tempo;
    int ordenadoPorNome = 0;

    if (componentes == NULL) {
        printf("Erro de memoria.\n");
        return 1;
    }

    do {
        printf("\n===== MENU =====\n");
        printf("1 - Cadastrar Componente\n");
        printf("2 - Remover Componente\n");
        printf("3 - Ordenar por nome (Bubble Sort)\n");
        printf("4 - Ordenar por tipo (Insertion Sort)\n");
        printf("5 - Ordenar por prioridade (Selection Sort)\n");
        printf("6 - Buscar Componente por nome\n");
        printf("7 - Mostrar Componentes\n");
        printf("0 - Sair\n");
        printf("Opcao: ");

        scanf("%d", &opcao);
        limparBuffer();

        switch (opcao) {
            case 1:
                cadastrarComponente(componentes, &total);
                ordenadoPorNome = 0;
                break;

            case 2:
                removerComponente(componentes, &total);
                ordenadoPorNome = 0;
                break;

            case 3:
                tempo = medirTempo(bubbleSortNome, componentes, total, &comparacoes);
                printf("\nBubble Sort por nome concluido. Comparacoes: %d, Tempo: %.6f s\n", comparacoes, tempo);
                mostrarComponentes(componentes, total);
                ordenadoPorNome = 1;
                break;

            case 4:
                tempo = medirTempo(insertionSortTipo, componentes, total, &comparacoes);
                printf("\nInsertion Sort por tipo concluido. Comparacoes: %d, Tempo: %.6f s\n", comparacoes, tempo);
                mostrarComponentes(componentes, total);
                ordenadoPorNome = 0;
                break;

            case 5:
                tempo = medirTempo(selectionSortPrioridade, componentes, total, &comparacoes);
                printf("\nSelection Sort por prioridade concluido. Comparacoes: %d, Tempo: %.6f s\n", comparacoes, tempo);
                mostrarComponentes(componentes, total);
                ordenadoPorNome = 0;
                break;

            case 6: {
                if (total == 0) {
                    printf("Inventario vazio. Cadastre componentes primeiro.\n");
                    break;
                }

                char chave[30];
                printf("\nDigite o nome do componente-chave: ");
                fgets(chave, sizeof(chave), stdin);
                chave[strcspn(chave, "\n")] = '\0';

                if (!ordenadoPorNome) {
                    printf("\nA busca binaria exige ordenacao por nome. Ordenando automaticamente...\n");
                    tempo = medirTempo(bubbleSortNome, componentes, total, &comparacoes);
                    printf("Bubble Sort por nome concluido. Comparacoes: %d, Tempo: %.6f s\n", comparacoes, tempo);
                    ordenadoPorNome = 1;
                }

                int comparacoesBusca;
                int indice = buscaBinariaPorNome(componentes, total, chave, &comparacoesBusca);
                if (indice == -1) {
                    printf("Componente-chave '%s' nao encontrado.\n", chave);
                } else {
                    printf("\nComponente-chave encontrado: %s\n", componentes[indice].nome);
                    printf("Tipo: %s\n", componentes[indice].tipo);
                    printf("Prioridade: %d\n", componentes[indice].prioridade);
                    printf("Comparacoes na busca binaria: %d\n", comparacoesBusca);
                }
                break;
            }

            case 7:
                mostrarComponentes(componentes, total);
                break;

            case 0:
                printf("Saindo...\n");
                break;

            default:
                printf("Opcao invalida!\n");
                break;
        }

    } while (opcao != 0);

    free(componentes);

    return 0;
}