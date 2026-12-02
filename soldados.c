#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> // Necessario para o sorteio aleatorio

typedef struct No {
    char nome[50];
    struct No* prox;
} No;

void inserir(No** cabeca, char nome[]) {
    No* novo = (No*) malloc(sizeof(No));
    strcpy(novo->nome, nome);
    
    if (*cabeca == NULL) {
        *cabeca = novo;
        novo->prox = *cabeca;
    } else {
        No* atual = *cabeca;
        while (atual->prox != *cabeca) {
            atual = atual->prox;
        }
        atual->prox = novo;
        novo->prox = *cabeca;
    }
}

void mostrar(No* cabeca) {
    if (cabeca == NULL) {
        printf("\nA roda esta vazia!\n");
        return;
    }
    No* atual = cabeca;
    printf("\n--- Soldados na Roda ---\n");
    do {
        printf("-> %s\n", atual->nome);
        atual = atual->prox;
    } while (atual != cabeca);
}

void resolverJosephus(No** cabeca, int n) {
    if (*cabeca == NULL) return;

    // 1. Conta quantos soldados tem na lista
    int total = 0;
    No* temp = *cabeca;
    do {
        total++;
        temp = temp->prox;
    } while (temp != *cabeca);

    // 2. Sorteia aleatoriamente quem comeca
    int sorteio = rand() % total;
    No* atual = *cabeca;
    for (int i = 0; i < sorteio; i++) {
        atual = atual->prox;
    }
    
    printf("\nSoldado SORTEADO para comecar: %s\n", atual->nome);
    printf("--- Ordem de Eliminacao (n = %d) ---\n", n);

    // 3. Roda a eliminacao
    while (atual->prox != atual) {
        for (int i = 1; i < n; i++) {
            atual = atual->prox;
        }

        printf("Eliminado: %s\n", atual->nome);

        // Acha o anterior para remover o atual
        No* anterior = *cabeca;
        while (anterior->prox != atual) {
            anterior = anterior->prox;
        }

        if (atual == *cabeca) {
            *cabeca = atual->prox;
        }

        anterior->prox = atual->prox;
        No* lixeira = atual;
        atual = atual->prox;
        free(lixeira);
    }

    printf("\nVENCEDOR que pegou o cavalo: %s!\n", (*cabeca)->nome);
}

int main() {
    srand(time(NULL)); // Inicializa a funcao de sorteio
    No* cabeca = NULL;
    int opcao, n;
    char nome[50];

    do {
        printf("\n=== PROBLEMA DE JOSEPHUS ===\n");
        printf("[0] Sair\n");
        printf("[1] Inserir soldado\n");
        printf("[2] Mostrar soldados\n");
        printf("[3] Sortear inicio e simular\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("Nome do soldado: ");
                scanf("%s", nome);
                inserir(&cabeca, nome);
                break;
                
            case 2:
                mostrar(cabeca);
                break;
                
            case 3:
                if (cabeca == NULL) {
                    printf("\nCadastre os soldados primeiro!\n");
                    break;
                }
                printf("Digite o numero n do sorteio: ");
                scanf("%d", &n);
                resolverJosephus(&cabeca, n);
                break;
        }
    } while (opcao != 0);

    return 0;
}
```[cite: 2]