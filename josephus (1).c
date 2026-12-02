#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct No
{
    int id;
    struct No *prox;
} soldado;

void mostrar_soldado(soldado *ini)
{
    soldado *aux;
    if (ini == NULL)
    {
        printf("A lista está vazia.\n");
        return;
    }
    aux = ini;
    do
    {
        printf("Soldado: %d\n", aux->id);
        aux = aux->prox;
    } while (aux != ini);
}
void inserir_soldado(soldado **ini)
{
    soldado *novo = (soldado *)malloc(sizeof(soldado));
    soldado *aux;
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

soldado *sortear_soldado(soldado *ini)
{
    int total = 0;
    int qtd = 0;
    soldado *aux;

    if (ini == NULL)
    {
        printf("Falha ao sortear soldado.\n");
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

void remover_soldado(soldado **ini, soldado *sorteado)
{
    if (*ini == NULL || sorteado == NULL)
    {
        printf("Falha ao remover soldado.\n");
        return;
    }

    soldado *aux = *ini;
    int total = 0, n;
    do
    {
        total++;
        aux = aux->prox;
    } while (aux != *ini);

    n = (rand() % total) + 1;
    printf("Número N sorteado: %d\n\n", n);

    soldado *atual = sorteado;
    soldado *anterior = atual;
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
    printf("Soldado %d eliminado.\n\n", atual->id);
    free(atual);
    atual = anterior->prox;
}
printf("Soldado sobrevivente que escapa: %d\n", atual->id);
}

int menu()
{
    int opc;
    system("clear");
    printf("[0] - Sair.\n");
    printf("[1] - Inserir Soldados.\n");
    printf("[2] - Mostrar Soldados.\n");
    printf("[3] - Sortear Soldado.\n");
    printf("[4] - Resultado.\n");

    printf("\nEscolha uma opção: \n");
    scanf("%i", &opc);
    return opc;
}

int main()
{
    soldado *sorteado = NULL;
    srand(time(NULL));
    soldado *ini = NULL;
    int opc;

    while (opc = menu())
    {
        switch (opc)
        {
        case 0:
            return 0;
        case 1:
            printf("Escreva o número do soldado a ser inserido: ");
            inserir_soldado(&ini);
            break;
        case 2:
            printf("Soldados inseridos.\n");
            mostrar_soldado(ini);
            break;
        case 3:
            sorteado = sortear_soldado(ini);
            break;
        case 4:
            if(sorteado == NULL){
                printf("Sorteie o soldado primeiro e depois use essa opção.\n");
                break;
            }
            printf("Soldado selecionado: %d\n\n", sorteado->id);
            remover_soldado(&ini, sorteado);
            sorteado = NULL;
            break;
        }
        getchar();
        getchar();
    }
}