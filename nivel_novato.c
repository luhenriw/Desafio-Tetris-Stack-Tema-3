#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 5

// ------------------------------
// Struct Pessoa
// ------------------------------
typedef struct {
    char nome[30];
    int idade;
} Pessoa;

// ------------------------------
// Struct da Fila Circular
// ------------------------------
typedef struct {
    Pessoa pessoas[MAX];
    int inicio;
    int fim;
    int quantidade;
} Fila;

// ------------------------------
// Inicializar fila
// ------------------------------
void inicializar(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->quantidade = 0;
}

// ------------------------------
// Inserir pessoa na fila
// ------------------------------
void inserir(Fila *f, Pessoa p) {
    if (f->quantidade == MAX) {
        printf("\nFila cheia! Nao e possivel inserir.\n");
        return;
    }

    f->pessoas[f->fim] = p;
    f->fim = (f->fim + 1) % MAX;
    f->quantidade++;

    printf("\nPessoa inserida com sucesso!\n");
}

// ------------------------------
// Remover pessoa da fila
// ------------------------------
void removerFila(Fila *f) {
    if (f->quantidade == 0) {
        printf("\nFila vazia! Nao ha o que remover.\n");
        return;
    }

    Pessoa removida = f->pessoas[f->inicio];
    printf("\nRemovendo: %s (%d anos)\n", removida.nome, removida.idade);

    f->inicio = (f->inicio + 1) % MAX;
    f->quantidade--;
}

// ------------------------------
// Mostrar fila
// ------------------------------
void mostrar(Fila *f) {
    if (f->quantidade == 0) {
        printf("\nFila vazia!\n");
        return;
    }

    printf("\n--- FILA ATUAL ---\n");
    int i = f->inicio;

    for (int cont = 0; cont < f->quantidade; cont++) {
        printf("%d - %s (%d anos)\n",
               cont + 1,
               f->pessoas[i].nome,
               f->pessoas[i].idade);

        i = (i + 1) % MAX;
    }
}

// ------------------------------
// Menu principal
// ------------------------------
int main() {
    Fila fila;
    inicializar(&fila);

    Pessoa p;
    int opc;

    do {
        printf("\n----- MENU -----\n");
        printf("1 - Inserir pessoa\n");
        printf("2 - Remover pessoa\n");
        printf("3 - Mostrar fila\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opc);
        getchar(); // limpar buffer

        switch (opc) {
            case 1:
                printf("\nNome: ");
                fgets(p.nome, 30, stdin);
                p.nome[strcspn(p.nome, "\n")] = '\0';

                printf("Idade: ");
                scanf("%d", &p.idade);
                getchar();

                inserir(&fila, p);
                break;

            case 2:
                removerFila(&fila);
                break;

            case 3:
                mostrar(&fila);
                break;

            case 0:
                printf("\nEncerrando o programa...\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
        }

    } while (opc != 0);

    return 0;
}