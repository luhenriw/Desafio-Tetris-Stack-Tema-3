#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM_FILA 5
#define TAM_PILHA 3

// -------------------------------
// Struct da peça
// -------------------------------
typedef struct {
    char nome;  // Tipo da peça ('I', 'O', 'T', 'L')
    int id;     // Identificador único
} Peca;

// -------------------------------
// Fila circular
// -------------------------------
typedef struct {
    Peca itens[TAM_FILA];
    int inicio;
    int fim;
    int quantidade;
} Fila;

// -------------------------------
// Pilha
// -------------------------------
typedef struct {
    Peca itens[TAM_PILHA];
    int topo;
} Pilha;

// -------------------------------
// Função para gerar peças aleatórias
// -------------------------------
Peca gerarPeca() {
    char tipos[4] = {'I', 'O', 'T', 'L'};
    static int contadorID = 0;

    Peca nova;
    nova.nome = tipos[rand() % 4];
    nova.id = contadorID++;
    return nova;
}

// -------------------------------
// Inicializar fila
// -------------------------------
void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->quantidade = 0;

    for (int i = 0; i < TAM_FILA; i++) {
        Peca nova = gerarPeca();
        f->itens[f->fim] = nova;
        f->fim = (f->fim + 1) % TAM_FILA;
        f->quantidade++;
    }
}

// -------------------------------
// Desenfileirar
// -------------------------------
Peca desenfileirar(Fila *f) {
    Peca removida = f->itens[f->inicio];
    f->inicio = (f->inicio + 1) % TAM_FILA;
    f->quantidade--;
    return removida;
}

// -------------------------------
// Enfileirar
// -------------------------------
void enfileirar(Fila *f, Peca p) {
    f->itens[f->fim] = p;
    f->fim = (f->fim + 1) % TAM_FILA;
    f->quantidade++;
}

// -------------------------------
// Inicializar pilha
// -------------------------------
void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

// -------------------------------
// Empilhar
// -------------------------------
int empilhar(Pilha *p, Peca x) {
    if (p->topo == TAM_PILHA - 1) return 0;
    p->topo++;
    p->itens[p->topo] = x;
    return 1;
}

// -------------------------------
// Desempilhar
// -------------------------------
int desempilhar(Pilha *p, Peca *removida) {
    if (p->topo == -1) return 0;
    *removida = p->itens[p->topo];
    p->topo--;
    return 1;
}

// -------------------------------
// Exibir estado atual
// -------------------------------
void exibirEstado(Fila *f, Pilha *p) {
    printf("\n==============================\n");
    printf("Estado atual:\n\n");

    printf("Fila de peças: ");
    int i = f->inicio;
    for (int c = 0; c < f->quantidade; c++) {
        printf("[%c %d] ", f->itens[i].nome, f->itens[i].id);
        i = (i + 1) % TAM_FILA;
    }

    printf("\nPilha de reserva (Topo -> Base): ");
    for (int j = p->topo; j >= 0; j--) {
        printf("[%c %d] ", p->itens[j].nome, p->itens[j].id);
    }

    printf("\n==============================\n");
}

// -------------------------------
// Programa Principal
// -------------------------------
int main() {
    srand(time(NULL));

    Fila fila;
    Pilha pilha;

    inicializarFila(&fila);
    inicializarPilha(&pilha);

    int opcao;

    do {
        exibirEstado(&fila, &pilha);

        printf("\nOpções de Ação:\n");
        printf("1 - Jogar peça (remover da fila)\n");
        printf("2 - Reservar peça (fila -> pilha)\n");
        printf("3 - Usar peça reservada (desempilhar)\n");
        printf("0 - Sair\n");
        printf("Opção: ");
        scanf("%d", &opcao);

        if (opcao == 1) {
            Peca jogada = desenfileirar(&fila);
            printf("\nPeça jogada: [%c %d]\n", jogada.nome, jogada.id);

            enfileirar(&fila, gerarPeca());
        }
        else if (opcao == 2) {
            if (pilha.topo == TAM_PILHA - 1) {
                printf("\nA pilha está cheia!\n");
            } else {
                Peca reservada = desenfileirar(&fila);
                empilhar(&pilha, reservada);
                printf("\nPeça reservada: [%c %d]\n", reservada.nome, reservada.id);

                enfileirar(&fila, gerarPeca());
            }
        }
        else if (opcao == 3) {
            Peca usada;
            if (desempilhar(&pilha, &usada)) {
                printf("\nPeça usada da reserva: [%c %d]\n", usada.nome, usada.id);
            } else {
                printf("\nA pilha está vazia!\n");
            }
        }

    } while (opcao != 0);

    printf("\nEncerrando...\n");

    return 0;
}