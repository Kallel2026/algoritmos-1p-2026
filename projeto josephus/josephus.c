#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct No
{
    int id;
    struct No *prox;
} guerreiro;

void mostrar_guerreiro(guerreiro *ini)
{
    guerreiro *aux;
    if (ini == NULL)
    {
        printf("A lista está vazia.\n");
        return;
    }
    aux = ini;
    do
    {
        printf("guerreiro: %d\n", aux->id);
        aux = aux->prox;
    } while (aux != ini);
}
void inserir_guerreiro(guerreiro **ini)
{
    guerreiro *novo = (guerreiro *)malloc(sizeof(guerreiro));
    guerreiro *aux;
    if (novo == NULL)
    {
        return;
    }
    scanf("%d", &novo->id);

    if (*ini == NULL)
    {
        *ini = novo;
        novo->prox = *ini;
    }
    else
    {
        aux = *ini;

        while (aux->prox != *ini)
        {
            aux = aux->prox;
        }
        aux->prox = novo;
        novo->prox = *ini;
    }
}

guerreiro *sortear_guerreiro(guerreiro *ini)
{
    int total = 0;
    int qtd = 0;
    guerreiro *aux;

    if (ini == NULL)
    {
        printf("Falha ao sortear guerreiro.\n");
        return NULL;
    }
    aux = ini;
    do
    {
        total++;
        aux = aux->prox;
    } while (aux != ini);
    qtd = rand() % total;
    for (int i = 0; i < qtd; i++)
    {
        aux = aux->prox;
    }
    return aux;
}

void remover_guerreiro(guerreiro **ini, guerreiro *sorteado)
{
    if (*ini == NULL || sorteado == NULL)
    {
        printf("Falha ao remover guerreiro.\n");
        return;
    }

    guerreiro *aux = *ini;
    int total = 0, n;
    do
    {
        total++;
        aux = aux->prox;
    } while (aux != *ini);

    n = (rand() % total) + 1;
    printf("Número N sorteado: %d\n\n", n);

    guerreiro *atual = sorteado;
    guerreiro *anterior = atual;
    while(anterior->prox != atual){
        anterior = anterior->prox;
    }

    while (atual->prox != atual)
    {
        for (int i = 1; i < n; i++)
        {
            anterior = atual;
            atual = atual->prox;
        }
    anterior->prox = atual->prox;
    if (atual == *ini)
    {
        *ini = atual->prox;
    }
    printf("guerreiro %d eliminado.\n\n", atual->id);
    free(atual);
    atual = anterior->prox;
}
printf("guerreiro sobrevivente que escapa: %d\n", atual->id);
}

int menu()
{
    int opc;
    system("clear");
    printf("[0] - Sair.\n");
    printf("[1] - Inserir Guerreiros.\n");
    printf("[2] - Mostrar Guerreiros.\n");
    printf("[3] - Sortear Guerreiro.\n");
    printf("[4] - Resultado.\n");

    printf("\nEscolha uma opção: ");
    scanf("%i", &opc);
    return opc;
}

int main()
{
    guerreiro *sorteado = NULL;
    srand(time(NULL));
    guerreiro *ini = NULL;
    int opc;

    while (opc = menu())
    {
        switch (opc)
        {
        case 0:
            return 0;
        case 1:
            printf("Escreva o número do guerreiro a ser inserido: ");
            inserir_guerreiro(&ini);
            break;
        case 2:
            printf("Nenhum guerreiro foi inserido.\n");
            mostrar_guerreiro(ini);
            break;
        case 3:
            sorteado = sortear_guerreiro(ini);
            break;
        case 4:
            if(sorteado == NULL){
                printf("Sorteie o guerreiro primeiro e depois use essa opção.\n");
                break;
            }
            printf("\nguerreiro selecionado: %d\n\n", sorteado->id);
            remover_guerreiro(&ini, sorteado);
            sorteado = NULL;
            break;
        }
        getchar();
        getchar();
    }
}