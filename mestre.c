#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM_FILA 5
#define TAM_PILHA 3

// ===============================
// Struct da peça
// ===============================
typedef struct {
    char nome;
    int id;
} Peca;

// ===============================
// Fila circular
// ===============================
typedef struct {
    Peca itens[TAM_FILA];
    int inicio;
    int fim;
    int quantidade;
} Fila;

// ===============================
// Pilha
// ===============================
typedef struct {
    Peca itens[TAM_PILHA];
    int topo;
} Pilha;

// ===============================
// Gera peça aleatória
// ===============================
Peca gerarPeca() {
    char tipos[4] = {'I','O','T','L'};
    static int contadorID = 0;

    Peca p;
    p.nome = tipos[rand() % 4];
    p.id = contadorID++;
    return p;
}

// ===============================
// Inicialização
// ===============================
void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->quantidade = 0;
    for (int i = 0; i < TAM_FILA; i++) {
        f->itens[f->fim] = gerarPeca();
        f->fim = (f->fim + 1) % TAM_FILA;
        f->quantidade++;
    }
}

void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

// ===============================
// Fila
// ===============================
Peca desenfileirar(Fila *f) {
    Peca aux = f->itens[f->inicio];
    f->inicio = (f->inicio + 1) % TAM_FILA;
    f->quantidade--;
    return aux;
}

void enfileirar(Fila *f, Peca p) {
    if (f->quantidade == TAM_FILA) return;
    f->itens[f->fim] = p;
    f->fim = (f->fim + 1) % TAM_FILA;
    f->quantidade++;
}

// ===============================
// Pilha
// ===============================
int empilhar(Pilha *p, Peca x) {
    if (p->topo == TAM_PILHA - 1) return 0;
    p->itens[++p->topo] = x;
    return 1;
}

int desempilhar(Pilha *p, Peca *rem) {
    if (p->topo == -1) return 0;
    *rem = p->itens[p->topo--];
    return 1;
}

// ===============================
// Trocas
// ===============================
int trocarUma(Fila *f, Pilha *p) {
    if (p->topo == -1) return 0;

    int pos = f->inicio;
    Peca aux = f->itens[pos];
    f->itens[pos] = p->itens[p->topo];
    p->itens[p->topo] = aux;
    return 1;
}

int trocarTres(Fila *f, Pilha *p) {
    if (p->topo < 2 || f->quantidade < 3) return 0;

    int pos = f->inicio;
    for (int i = 0; i < 3; i++) {
        Peca aux = f->itens[pos];
        f->itens[pos] = p->itens[p->topo - i];
        p->itens[p->topo - i] = aux;
        pos = (pos + 1) % TAM_FILA;
    }
    return 1;
}

// ===============================
// Exibir estado
// ===============================
void exibir(Fila *f, Pilha *p) {
    printf("\n===== ESTADO ATUAL =====\n");

    printf("Fila: ");
    int i = f->inicio;
    for (int c = 0; c < f->quantidade; c++) {
        printf("[%c %d] ", f->itens[i].nome, f->itens[i].id);
        i = (i + 1) % TAM_FILA;
    }

    printf("\nPilha (Topo->Base): ");
    for (int j = p->topo; j >= 0; j--) {
        printf("[%c %d] ", p->itens[j].nome, p->itens[j].id);
    }

    printf("\n===========================\n");
}

// ===============================
// Principal
// ===============================
int main() {
    srand(time(NULL));

    Fila fila;
    Pilha pilha;
    inicializarFila(&fila);
    inicializarPilha(&pilha);

    int opcao;

    do {
        exibir(&fila, &pilha);
        printf("1 - Jogar (remover da fila)\n");
        printf("2 - Reservar (fila -> pilha)\n");
        printf("3 - Usar peça da pilha\n");
        printf("4 - Troca simples fila<->pilha\n");
        printf("5 - Troca múltipla (3 peças)\n");
        printf("0 - Sair\n> ");
        scanf("%d", &opcao);

        if (opcao == 1) {
            Peca jogada = desenfileirar(&fila);
            printf("Peça jogada: [%c %d]\n", jogada.nome, jogada.id);
            enfileirar(&fila, gerarPeca());
        }
        else if (opcao == 2) {
            if (pilha.topo == TAM_PILHA - 1) {
                printf("Pilha cheia!\n");
            } else {
                Peca enviada = desenfileirar(&fila);
                empilhar(&pilha, enviada);
                printf("Peça reservada: [%c %d]\n", enviada.nome, enviada.id);
                enfileirar(&fila, gerarPeca());
            }
        }
        else if (opcao == 3) {
            Peca usada;
            if (desempilhar(&pilha, &usada))
                printf("Peça usada: [%c %d]\n", usada.nome, usada.id);
            else
                printf("Pilha vazia!\n");
        }
        else if (opcao == 4) {
            if (trocarUma(&fila, &pilha))
                printf("Troca simples realizada!\n");
            else
                printf("Erro: sem peças para trocar!\n");
        }
        else if (opcao == 5) {
            if (trocarTres(&fila, &pilha))
                printf("Troca múltipla realizada!\n");
            else
                printf("Erro: troca múltipla indisponível!\n");
        }
    } while (opcao != 0);

    printf("Encerrado.\n");
    return 0;
}