#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Guerreiro {
    char nome[50];
        struct Guerreiro *prox;
        } Guerreiro;

        void mostrar_guerreiros(Guerreiro *ini) {
            if (!ini) { printf("Lista vazia.\n"); return; }
                Guerreiro *aux = ini;
                    printf("\nGuerreiros:\n");
                        do {
                                printf("- %s\n", aux->nome);
                                        aux = aux->prox;
                                            } while (aux != ini);
                                            }

                                            void inserir_guerreiro(Guerreiro **ini) {
                                                Guerreiro *novo = (Guerreiro *)malloc(sizeof(Guerreiro));
                                                    if (!novo) return;

                                                        while (getchar() != '\n'); // limpa o buffer
                                                            printf("Nome do guerreiro: ");
                                                                int i = 0; char c;
                                                                    while (i < 49 && (c = getchar()) != '\n' && c != EOF) novo->nome[i++] = c;
                                                                        novo->nome[i] = '\0';

                                                                            if (!*ini) {
                                                                                    *ini = novo;
                                                                                            novo->prox = *ini;
                                                                                                } else {
                                                                                                        Guerreiro *aux = *ini;
                                                                                                                while (aux->prox != *ini) aux = aux->prox;
                                                                                                                        aux->prox = novo;
                                                                                                                                novo->prox = *ini;
                                                                                                                                    }
                                                                                                                                        printf("Inserido com sucesso!\n");
                                                                                                                                        }

                                                                                                                                        Guerreiro *sortear_guerreiro(Guerreiro *ini) {
                                                                                                                                            if (!ini) { printf("Lista vazia.\n"); return NULL; }
                                                                                                                                                int total = 0;
                                                                                                                                                    Guerreiro *aux = ini;
                                                                                                                                                        do { total++; aux = aux->prox; } while (aux != ini);

                                                                                                                                                            int qtd = rand() % total;
                                                                                                                                                                for (int i = 0; i < qtd; i++) aux = aux->prox;
                                                                                                                                                                    printf("Guerreiro inicial sorteado: %s\n", aux->nome);
                                                                                                                                                                        return aux;
                                                                                                                                                                        }

                                                                                                                                                                        void remover_guerreiro(Guerreiro **ini, Guerreiro *sorteado) {
                                                                                                                                                                            if (!*ini || !sorteado) {
                                                                                                                                                                                    printf("Sorteie um guerreiro inicial primeiro (Opcao 3).\n");
                                                                                                                                                                                            return;
                                                                                                                                                                                                }

                                                                                                                                                                                                    int total = 0;
                                                                                                                                                                                                        Guerreiro *aux = *ini;
                                                                                                                                                                                                            do { total++; aux = aux->prox; } while (aux != *ini);

                                                                                                                                                                                                                int n = (rand() % total) + 1;
                                                                                                                                                                                                                    printf("Número N sorteado: %d\n\n", n);

                                                                                                                                                                                                                        Guerreiro *atual = sorteado;
                                                                                                                                                                                                                            Guerreiro *anterior = atual;
                                                                                                                                                                                                                                while (anterior->prox != atual) anterior = anterior->prox;

                                                                                                                                                                                                                                    while (atual->prox != atual) {
                                                                                                                                                                                                                                            for (int i = 1; i < n; i++) {
                                                                                                                                                                                                                                                        anterior = atual;
                                                                                                                                                                                                                                                                    atual = atual->prox;
                                                                                                                                                                                                                                                                            }
                                                                                                                                                                                                                                                                                    anterior->prox = atual->prox;
                                                                                                                                                                                                                                                                                            if (atual == *ini) *ini = atual->prox;
                                                                                                                                                                                                                                                                                                    printf("Eliminado: %s\n", atual->nome);
                                                                                                                                                                                                                                                                                                            free(atual);
                                                                                                                                                                                                                                                                                                                    atual = anterior->prox;
                                                                                                                                                                                                                                                                                                                        }
                                                                                                                                                                                                                                                                                                                            printf("\nSobrevivente que escapa: **%s**\n", atual->nome);
                                                                                                                                                                                                                                                                                                                            }

                                                                                                                                                                                                                                                                                                                            int main() {
                                                                                                                                                                                                                                                                                                                                srand(time(NULL));
                                                                                                                                                                                                                                                                                                                                    Guerreiro *ini = NULL, *sorteado = NULL;
                                                                                                                                                                                                                                                                                                                                        int opc;

                                                                                                                                                                                                                                                                                                                                            do {
                                                                                                                                                                                                                                                                                                                                                    printf("\n[0] Sair\n[1] Inserir Guerreiro\n[2] Mostrar Guerreiros\n[3] Sortear Inicio\n[4] Resultado\nOpcao: ");
                                                                                                                                                                                                                                                                                                                                                            if (scanf("%d", &opc) != 1) { while(getchar() != '\n'); continue; }

                                                                                                                                                                                                                                                                                                                                                                    switch (opc) {
                                                                                                                                                                                                                                                                                                                                                                                case 0: break;
                                                                                                                                                                                                                                                                                                                                                                                            case 1: inserir_guerreiro(&ini); break;
                                                                                                                                                                                                                                                                                                                                                                                                        case 2: mostrar_guerreiros(ini); break;
                                                                                                                                                                                                                                                                                                                                                                                                                    case 3: sorteado = sortear_guerreiro(ini); break;
                                                                                                                                                                                                                                                                                                                                                                                                                                case 4: 
                                                                                                                                                                                                                                                                                                                                                                                                                                                remover_guerreiro(&ini, sorteado);
                                                                                                                                                                                                                                                                                                                                                                                                                                                                sorteado = null; // reseta para permitir novo teste
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                break;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            default: printf("Opcao invalida.\n");
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    }
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        } while (opc != 0);

                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            return 0;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            }