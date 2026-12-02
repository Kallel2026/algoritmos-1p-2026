#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Definindo a estrutura do nó da lista circular
typedef struct No {
    char nome[50];
    struct No* prox;
} No;

// Função para inserir um soldado no final da lista circular
void inserir(No** cabeca, char nome[]) {
    No* novo = (No*) malloc(sizeof(No));
    strcpy(novo->nome, nome);
    
    if (*cabeca == NULL) {
        *cabeca = novo;
        novo->prox = *cabeca; // Aponta para si mesmo formando o círculo
    } else {
        No* atual = *cabeca;
        while (atual->prox != *cabeca) {
            atual = atual->prox;
        }
        atual->prox = novo;
        novo->prox = *cabeca; // Fecha o círculo apontando para a cabeça
    }
    printf("Soldado %s inserido com sucesso!\n", nome);
}

// Função para exibir os soldados cadastrados
void mostrar(No* cabeca) {
    if (cabeca == NULL) {
        printf("\nA lista esta vazia!\n");
        return;
    }
    
    No* atual = cabeca;
    printf("\n--- Lista de Soldados no Circulo ---\n");
    do {
        printf("-> %s\n", atual->nome);
        atual = atual->prox;
    } while (atual != cabeca);
}

// Função para simular o Problema de Josephus
void resolverJosephus(No** cabeca, int n, char inicio[]) {
    if (*cabeca == NULL) {
        printf("\nNenhum soldado na roda para comecar!\n");
        return;
    }

    No* atual = *cabeca;
    
    // Procura o soldado que vai iniciar a contagem
    while (strcmp(atual->nome, inicio) != 0) {
        atual = atual->prox;
        if (atual == *cabeca) {
            printf("\nSoldado de inicio nao encontrado! Usando o primeiro da lista.\n");
            break;
        }
    }

    printf("\n--- Ordem de Eliminacao ---\n");
    
    // O processo continua até que sobre apenas um soldado
    while (atual->prox != atual) {
        No* anterior = NULL;
        
        // Conta 'n' passos a partir do atual
        for (int i = 1; i < n; i++) {
            anterior = atual;
            atual = atual->prox;
        }

        // O soldado 'atual' deve ser eliminado
        printf("Eliminado: %s\n", atual->nome);

        // Ajusta os ponteiros para remover o nó
        if (atual == *cabeca) {
            *cabeca = atual->prox;
        }
        
        // Encontra o penúltimo para fechar o círculo corretamente
        No* temp = *cabeca;
        while (temp->prox != atual) {
            temp = temp->prox;
        }
        temp->prox = atual->prox;
        
        No* lixeira = atual;
        atual = atual->prox;
        free(lixeira);
    }

    printf("\nO VENCEDOR que escapou com o cavalo e: %s!\n", (*cabeca)->nome);
}

int main() {
    No* cabeca = NULL;
    int opcao, n;
    char nome[50], inicio[50];

    do {
        printf("\n=== PROBLEMA DE JOSEPHUS ===\n");
        printf("[0] - Sair\n");
        printf("[1] - Inserir soldado\n");
        printf("[2] - Mostrar soldados\n");
        printf("[3] - Sortear/Definir inicio e simular eliminacao\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("Digite o nome do soldado: ");
                scanf("%s", nome);
                inserir(&cabeca, nome);
                break;
                
            case 2:
                mostrar(cabeca);
                break;
                
            case 3:
                if (cabeca == NULL) {
                    printf("\nCadastre os soldados antes de iniciar!\n");
                    break;
                }
                printf("Digite o numero (n) do sorteio: ");
                scanf("%d", &n);
                printf("Digite o nome do soldado que inicia a contagem: ");
                scanf("%s", inicio);
                
                resolverJosephus(&cabeca, n, inicio);
                break;
                
            case 0:
                printf("\nEncerrando o programa...\n");
                break;
                
            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }
    } while (opcao != 0);

    return 0;
}